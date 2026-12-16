// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

#include "legacy/containers/Vector.h"
#include "scfa/core/containers/FastVector.h"
#include "moho/containers/TDatList.h"
#include "moho/math/Box2.h"
#include "moho/math/Circle2.h"
#include "moho/math/Vector2.h"

namespace moho
{
  /**
   * The user-side vision database: a loose tree of circles over the map.
   * `Init` lays down the structural quadtree nodes, every vision-granting user
   * entity owns one emitter entry through a `Handle`, and the fog-of-war
   * renderer walks the tree each frame (`TryAdd`).
   */
  class VisionDB
  {
  public:
    class Handle;

    /**
     * One 0x28-byte node of the vision tree (also `struct1`). The tree is
     * intrusive: a node points at its parent, at the first node of the chain it
     * contains, and at the next node of its own chain. A node sits under the
     * deepest node whose circles contain both of its own.
     *
     * Each node carries two circles, the previous and current samples of the
     * same moving circle; `TryAdd` interpolates between them.
     */
    struct Entry
    {
      /**
       * Zeroes the links, both flags and both circles. `Pool::NewEntry` hands
       * it to the vector constructor iterator for every block it allocates.
       */
      Entry() noexcept;

      /** Empty. */
      ~Entry() {}

      /**
       * Whether both of this node's circles enclose `other`'s. Inlined at every
       * use (`PutInChain`, `Handle::Update`).
       */
      [[nodiscard]] bool Contains(const Entry& other) const noexcept;

      /**
       * Appends `entry` after the last node of the chain this node is in;
       * `entry` joins that chain's parent.
       */
      void AddToChain(Entry* entry) noexcept;

      /**
       * Makes `entry` the first node this one contains, or appends it to the chain it already contains. Every caller
       * inlines it (`PutInChain`, `RemoveFromChain`, `GenerateQuadTree`).
       */
      void AddContained(Entry* entry) noexcept;

      /**
       * Unlinks `entry` from the chain this node contains. The nodes `entry` contained move up into this node's chain,
       * and `entry` is left with no links.
       */
      void RemoveFromChain(Entry* entry) noexcept;

      /**
       * Takes this node out of its parent's chain. `Handle::~Handle` and `Handle::Update` inline it (both reload
       * `mParent` from the node right before the `RemoveFromChain` call).
       */
      void Remove() noexcept;

      /**
       * Links this node under the deepest node, starting at `root`, whose circles contain both of its own, or under
       * `root` itself when nothing below it does.
       */
      void PutInChain(Entry* root) noexcept;

      Entry* mParent;            // +0x00
      Entry* mContained;         // +0x04 first node of the chain this one contains
      Entry* mNext;              // +0x08 next node in this node's own chain
      bool mIsReal;              // +0x0C an emitter held by a Handle, not a quadtree node
      bool mVisible;             // +0x0D the emitter currently grants vision
      moho::math::Circle2f mPrevCircle; // +0x10
      moho::math::Circle2f mCurCircle;  // +0x1C
    };
    SCFA_LAYOUT_ASSERT(sizeof(Entry) == 0x28, "VisionDB::Entry size must be 0x28");
    SCFA_LAYOUT_ASSERT(offsetof(Entry, mParent) == 0x00, "VisionDB::Entry::mParent offset must be 0x00");
    SCFA_LAYOUT_ASSERT(offsetof(Entry, mContained) == 0x04, "VisionDB::Entry::mContained offset must be 0x04");
    SCFA_LAYOUT_ASSERT(offsetof(Entry, mNext) == 0x08, "VisionDB::Entry::mNext offset must be 0x08");
    SCFA_LAYOUT_ASSERT(offsetof(Entry, mIsReal) == 0x0C, "VisionDB::Entry::mIsReal offset must be 0x0C");
    SCFA_LAYOUT_ASSERT(offsetof(Entry, mVisible) == 0x0D, "VisionDB::Entry::mVisible offset must be 0x0D");
    SCFA_LAYOUT_ASSERT(offsetof(Entry, mPrevCircle) == 0x10, "VisionDB::Entry::mPrevCircle offset must be 0x10");
    SCFA_LAYOUT_ASSERT(offsetof(Entry, mCurCircle) == 0x1C, "VisionDB::Entry::mCurCircle offset must be 0x1C");

    /**
     * Block allocator for entries: 500 at a time, recycled through a free list,
     * and released only when the pool dies. Both lists hold one `Entry*` per
     * node - the `{next, prev, value}` 0x0C node and `{proxy, head, size}` 0x0C
     * head of `fa::list`.
     */
    class Pool
    {
    public:
      /// `new Entry[500]` (`push 0x4E24` = 4 + 500 * 0x28).
      static constexpr std::size_t kEntriesPerBlock = 500u;

      /**
       * Constructs both lists; each buys and self-links its header sentinel.
       */
      Pool();

      /**
       * `delete[]`s every entry block, then the two lists are destroyed.
       */
      virtual ~Pool();

      /**
       * Takes the first free entry - allocating a block of 500 and queueing all of them first when the free list is
       * empty - and initialises it with the two circles, the emitter flag, no links and not visible.
       */
      [[nodiscard]] Entry*
      NewEntry(const moho::math::Circle2f& previous, const moho::math::Circle2f& current, bool isReal);

      /**
       * Clears the entry's links and both flags (the circles are left as they
       * were) and appends it to the free list.
       */
      void FreeEntry(Entry* entry);

      /// One node per block allocated; the value is the block's first entry.
      fa::list<Entry*> mEntryBlocks; // +0x04
      /// The entries `NewEntry` hands out next.
      fa::list<Entry*> mFreeEntries; // +0x10
    };
    SCFA_LAYOUT_ASSERT(sizeof(Pool) == 0x1C, "VisionDB::Pool size must be 0x1C");
    SCFA_LAYOUT_ASSERT(offsetof(Pool, mEntryBlocks) == 0x04, "VisionDB::Pool::mEntryBlocks offset must be 0x04");
    SCFA_LAYOUT_ASSERT(offsetof(Pool, mFreeEntries) == 0x10, "VisionDB::Pool::mFreeEntries offset must be 0x10");

    /**
     * One user entity's emitter entry in the tree (`UserEntity::mVisionHandle`).
     */
    class Handle
    {
    public:
      /**
       * Stores the owning database and the entry.
       */
      Handle(VisionDB* db, Entry* entry) noexcept;

      /**
       * Takes the entry out of the tree and returns it to the database's pool.
       */
      virtual ~Handle();

      /**
       * Stores the visibility bit and both circles, then moves the entry back
       * down from the root when its parent no longer contains it.
       */
      void Update(const moho::math::Vector2f& next, const moho::math::Vector2f& previous, float radius, bool visible);

      VisionDB* mDB; // +0x04
      Entry* mEntry; // +0x08
    };
    SCFA_LAYOUT_ASSERT(sizeof(Handle) == 0x0C, "VisionDB::Handle size must be 0x0C");
    SCFA_LAYOUT_ASSERT(offsetof(Handle, mDB) == 0x04, "VisionDB::Handle::mDB offset must be 0x04");
    SCFA_LAYOUT_ASSERT(offsetof(Handle, mEntry) == 0x08, "VisionDB::Handle::mEntry offset must be 0x08");

    /**
     * Constructs the pool and clears the root.
     */
    VisionDB();

    /**
     * Allocates the root entry covering a circle whose center is `(width/2, height/2)` and radius is
     * `2 * sqrt((width/2)^2 + (height/2)^2)`, stores it as the vision tree root.
     */
    void Init(float width, float height);

    /** Recursively subdivides `parent` into four quadrant child nodes (NW, SW, NE, SE) when `level < maxLevel`. */
    void GenerateQuadTree(Entry* parent, const moho::math::Vector2f& size, int level, int maxLevel);

    /**
     * Takes an emitter entry from the pool for the previous/current positions (radius 0 until the first
     * `Handle::Update`), puts it in the tree from the root and wraps it in a new `Handle`.
     */
    [[nodiscard]] Handle* NewHandle(const moho::math::Vector2f& current, const moho::math::Vector2f& previous);

    static constexpr std::size_t kVisibleCircleInlineCapacity = 250u;

    /**
     * Interpolates `entry`'s vision circle between its previous and current samples by `interpolant` and tests it
     * against `box`.
     */
    void TryAdd(
      scfa::fastvector_n<moho::math::Circle2f, kVisibleCircleInlineCapacity>& accumulator,
      Entry* entry,
      const moho::math::Box2f& box,
      float interpolant
    ) const;

    /**
     * Added in our engine implementation: `TryAdd(accumulator, rootNode_, box, interpolant)` with the walk spread over
     * CUserWorkerPool when `ren_ParallelCull` is on.
     */
    void CollectVisibleCircles(
      scfa::fastvector_n<moho::math::Circle2f, kVisibleCircleInlineCapacity>& accumulator,
      const moho::math::Box2f& box,
      float interpolant
    ) const;

    /** Added in our engine implementation: one emitter as `CollectEmitters` reports it. */
    struct EmitterCircles
    {
      moho::math::Circle2f mPrevious;
      moho::math::Circle2f mCurrent;
    };

    /**
     * Added in our engine implementation (`ren_GpuFog`): every entry `TryAdd` could emit for some query box - real,
     * visible, and with no real visible entry above it (`TryAdd` stops at the first one on a path).
     */
    void CollectEmitters(std::vector<EmitterCircles>& emitters) const;

    /**
     * Added in our engine implementation (`ren_GpuFog`): a count that changes whenever anything `CollectEmitters`
     * reports may have changed (tree links, an entry's circles or visibility), over every VisionDB.
     */
    [[nodiscard]] static std::uint64_t EmitterStateVersion() noexcept;

    /**
     * Clears the root pointer then tears down `Pool`.
     */
    virtual ~VisionDB();

  public:
    friend struct VisionDBLayoutAsserts;

    Pool pool_;                // +0x04
    Entry* rootNode_{nullptr}; // +0x20
  };

  struct VisionDBLayoutAsserts
  {
    SCFA_LAYOUT_ASSERT(offsetof(VisionDB, pool_) == 0x04, "VisionDB::pool_ offset must be 0x04");
    SCFA_LAYOUT_ASSERT(offsetof(VisionDB, rootNode_) == 0x20, "VisionDB::rootNode_ offset must be 0x20");
  };

  SCFA_LAYOUT_ASSERT(sizeof(VisionDB) == 0x24, "VisionDB size must be 0x24");
} // namespace moho
