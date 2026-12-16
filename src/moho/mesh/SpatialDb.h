// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "scfa/core/containers/FastVector.h"
#include "scfa/core/containers/Rect2.h"
#include "legacy/containers/Set.h"
#include "legacy/containers/Vector.h"
#include "moho/math/AxisAlignedBox3.h"

namespace moho
{
  enum EEntityType : std::uint32_t;

  class UserEntity;
  class CGeomSolid3;
  struct GeomCamera3;
  struct Vector4f;
  struct SphereBoundsProbe;

  template <class T>
  struct SpatialShardData;

  /**
   * One object's record in a spatial map -- the value a map node carries at
   * +0x0C. The node is 0x38: three links, this 0x28 entry, then the colour and
   * nil bytes at +0x34/+0x35.
   *
   * - `mBox` is the world box the owner last published (`UpdateBounds`,
   *   copies six dwords into node+0x0C).
   * - `mEntityType` is the routing mask `Register` was given; it picks the
   *   leaf map (0x100 unit, 0x400 projectile, 0x200 prop, anything else the
   *   generic lane) in `Insert` and `RemoveNode`.
   * - `mShardData` is the leaf lane holding the entry, null while it sits in
   *   the database's overflow map. `Insert` stores it through the fresh
   *   iterator; `Unregister` branches on it.
   * - `mFadeOut` is the dissolve cutoff and the map's sort key (see
   *   `SpatialEntryLess`); `UpdateDissolveCutoff` re-inserts the entry with a
   *   new one.
   *   - `mOwner` is the object that registered; every collect pushes it.
   */
  template <class T>
  struct SpatialEntry
  {
    moho::math::AxisAlignedBox3f mBox; // +0x00
    std::uint32_t mEntityType;       // +0x18
    SpatialShardData<T>* mShardData; // +0x1C
    float mFadeOut;                  // +0x20
    T* mOwner;                       // +0x24
  };

  SCFA_LAYOUT_ASSERT(sizeof(SpatialEntry<UserEntity>) == 0x28, "SpatialEntry<T> size must be 0x28");
  SCFA_LAYOUT_ASSERT(
    offsetof(SpatialEntry<UserEntity>, mEntityType) == 0x18,
    "SpatialEntry<T>::mEntityType offset must be 0x18"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SpatialEntry<UserEntity>, mShardData) == 0x1C,
    "SpatialEntry<T>::mShardData offset must be 0x1C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SpatialEntry<UserEntity>, mFadeOut) == 0x20,
    "SpatialEntry<T>::mFadeOut offset must be 0x20"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SpatialEntry<UserEntity>, mOwner) == 0x24, "SpatialEntry<T>::mOwner offset must be 0x24");

  /**
   * The spatial map's ordering: entries that never fade (`mFadeOut <= 0`)
   * first, in ascending order, then the fading ones by descending cutoff.
   *
   * That order is what lets the view collect stop early.
   * `SpatialShardData<T>::FindInVolumeFromData` walks a map front to back and
   * breaks at the first fading entry whose cutoff the view already reaches --
   * every entry after it fades out sooner.
   *
   * Decoded from the compare MSVC inlined into the tree's insert and hinted
   * insert: `0 < lhs` selects the first arm, and in it `rhs <= 0` answers
   * false; otherwise `0 < rhs` answers true.
   */
  template <class T>
  struct SpatialEntryLess
  {
    [[nodiscard]] static bool operator()(
      const SpatialEntry<T>& lhs,
      const SpatialEntry<T>& rhs
    ) noexcept
    {
      if (lhs.mFadeOut > 0.0f) {
        return rhs.mFadeOut > 0.0f && lhs.mFadeOut > rhs.mFadeOut;
      }
      return rhs.mFadeOut > 0.0f || lhs.mFadeOut < rhs.mFadeOut;
    }
  };

  /**
   * The spatial database's map type: a VC8 multiset of entries in fade order.
   */
  template <class T>
  using SpatialMap = fa::multiset<SpatialEntry<T>, SpatialEntryLess<T>>;

  SCFA_LAYOUT_ASSERT(sizeof(SpatialMap<UserEntity>) == 0x0C, "SpatialMap<T> size must be 0x0C");

  template <class T>
  struct SpatialShard
  {
    SpatialShard<T>* mParent;               // +0x00
    scfa::Rect2i mAreaRect;                 // +0x04
    std::int32_t mLevel;                    // +0x14
    std::int32_t mUnitCount;                // +0x18
    std::int32_t mProjectileCount;          // +0x1C
    std::int32_t mPropCount;                // +0x20
    std::int32_t mEntityCount;              // +0x24
    moho::math::AxisAlignedBox3f mBounds;   // +0x28
    fa::vector<SpatialShard<T>*> mShards;   // +0x40, the 4x4 children while mLevel > 0
    fa::vector<SpatialShardData<T>*> mData; // +0x50, the 4x4 leaf lanes once mLevel <= 0

    /**
     * Builds one shard node (or one leaf-data lane set) for the recursive 4x4
     * spatial partition tree.
     */
    SpatialShard(std::int32_t level, SpatialShard<T>* parent, const scfa::Rect2i& areaRect);

    /**
     * Deletes the owned child shards or leaf-data lanes and clears whichever
     * vector held them; both vectors then release their storage as members.
     */
    ~SpatialShard();

    SpatialShard(const SpatialShard&) = delete;
    SpatialShard& operator=(const SpatialShard&) = delete;

    /**
     * Returns true when this shard has no entities for the requested type mask.
     */
    [[nodiscard]] bool CountType(EEntityType type) const;

    /**
     * Decrements one requested entity-lane counter on this shard and all
     * ancestors.
     */
    static void DecrementCount(SpatialShard<T>* shard, EEntityType type);

    /**
     * Rebuilds this shard bounds from the 16 child lanes and propagates
     * recalculation up the parent chain.
     */
    void RecalculateBounds();
  };

  SCFA_LAYOUT_ASSERT(sizeof(SpatialShard<UserEntity>) == 0x60, "SpatialShard<T> size must be 0x60");
  SCFA_LAYOUT_ASSERT(offsetof(SpatialShard<UserEntity>, mLevel) == 0x14, "SpatialShard<T>::mLevel offset must be 0x14");
  SCFA_LAYOUT_ASSERT(
    offsetof(SpatialShard<UserEntity>, mBounds) == 0x28,
    "SpatialShard<T>::mBounds offset must be 0x28"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SpatialShard<UserEntity>, mShards) == 0x40,
    "SpatialShard<T>::mShards offset must be 0x40"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SpatialShard<UserEntity>, mData) == 0x50, "SpatialShard<T>::mData offset must be 0x50");

  template <class T>
  struct SpatialShardData
  {
    using iterator = typename SpatialMap<T>::iterator;

    SpatialShard<T>* mShard; // +0x00

    /**
     * +0x04..+0x13. Four dwords the constructor stores zero into individually,
     * so a member was declared here -- this is not compiler padding. Nothing
     * else in the subsystem touches it: not the destructor, not HasType (which
     * answers per-type queries from the map sizes at +0x38/+0x44/+0x50/+0x5C),
     * not RecalculateBounds, and not any of the collect or find bodies. Both
     * constructors that build one of these leave it at zero -- the database for
     * its inline lane, and the shard for each of its 16 leaf lanes.
     *
     * The sibling SpatialShard carries a scfa::Rect2i at this exact offset and
     * width, followed by a dword at +0x14, so an identical header is the
     * natural reading. It stays unnamed because the shard *assigns* its rect
     * while this zeroes, and no reader exists to settle the difference.
     */
    std::uint8_t mUnknown_04_13[0x10];
    std::int32_t mTimeSinceRecalc; // +0x14
    moho::math::AxisAlignedBox3f mBounds; // +0x18
    SpatialMap<T> mMapUnits;       // +0x30
    SpatialMap<T> mMapProjectiles; // +0x3C
    SpatialMap<T> mMapProps;       // +0x48
    SpatialMap<T> mMapEntities;    // +0x54

    /**
     * Names the owning shard, zeroes the header and staleness counter and
     * seeds the bounds inverted; the four maps construct their own heads.
     */
    explicit SpatialShardData(SpatialShard<T>* ownerShard);

    /**
     * Member destruction only: the four maps' `~_Tree`, entities first,
     * inlined into this body.
     */
    ~SpatialShardData();

    SpatialShardData(const SpatialShardData&) = delete;
    SpatialShardData& operator=(const SpatialShardData&) = delete;

    /**
     * Inserts one entry into the map its routing mask selects, widens this lane's bounds, stores this lane into the
     * entry through the new iterator, and propagates the bounds and the type count up the shard chain.
     */
    iterator Insert(const SpatialEntry<T>& entry);

    /**
     * Appends all entity pointers from selected leaf maps to destination.
     */
    static void CollectFromData(EEntityType type, scfa::fastvector<T*>& destination, SpatialShardData<T>* data);

    /**
     * Returns true when this leaf-data lane has no entities for the requested
     * type mask.
     */
    [[nodiscard]] static bool HasType(const SpatialShardData<T>* data, EEntityType type);

    /**
     * Rebuilds leaf-map aggregate bounds and updates owner shard bounds.
     */
    void RecalculateBounds();

    /**
     * Added in our engine implementation: the leaf half of `RecalculateBounds` - the aggregate bounds and the refresh
     * counter - without the owner shard's update.
     */
    void RecalculateOwnBounds();

    /**
     * Recursively collects selected entities from every shard/data lane.
     */
    static void Collect(SpatialShard<T>* shard, EEntityType type, scfa::fastvector<T*>& destination);

    /**
     * Recursively collects selected entities that intersect one AABB query.
     */
    static void CollectInBox(
      SpatialShard<T>* shard,
      EEntityType type,
      const moho::math::AxisAlignedBox3f& bounds,
      scfa::fastvector<T*>& destination
    );

    /**
     * Collects selected leaf-map entities intersecting one AABB query.
     */
    void CollectInBoxFromData(
      const moho::math::AxisAlignedBox3f& bounds,
      EEntityType type,
      scfa::fastvector<T*>& destination
    );

    /**
     * Recursively collects selected entities that intersect one convex volume.
     */
    static void
    CollectInVolume(SpatialShard<T>* shard, EEntityType type, CGeomSolid3* volume, scfa::fastvector<T*>& destination);

    /**
     * Collects selected leaf-map entities intersecting one convex volume.
     */
    void CollectInVolumeFromData(scfa::fastvector<T*>& destination, EEntityType type, CGeomSolid3* volume);

    /** Recursively collects selected entities that intersect one bounding sphere — walks the 4x4 child shard array. */
    [[nodiscard]] static bool CollectInSphere(
      SpatialShard<T>* shard,
      EEntityType type,
      const SphereBoundsProbe& probe,
      scfa::fastvector<T*>& destination
    );

    /**
     * Collects entities from this leaf shard-data lane that intersect one bounding sphere. Skips the lane when the
     * shard reports no entities of the requested type or when the sphere does not touch the lane's AABB.
     */
    [[nodiscard]] bool
    CollectInSphereFromData(EEntityType type, const SphereBoundsProbe& probe, scfa::fastvector<T*>& destination);

    /**
     * Erases one entry from the map its routing mask selects and decrements
     * shard counters up the parent chain.
     */
    void RemoveNode(iterator node);

    /**
     * Collects leaf-lane entities intersecting one volume with fade-threshold
     * early-out driven by support selector and viewport plane lanes.
     */
    static void FindInVolumeFromData(
      const Vector4f& fadePlane,
      const moho::math::Vector3f& supportSelector,
      SpatialShardData<T>* data,
      EEntityType type,
      CGeomSolid3* volume,
      scfa::fastvector<T*>& destination
    );

    /**
     * Recursively collects entities intersecting one volume using view/fade
     * cull inputs for leaf-lane filtering.
     */
    static void FindInVolume(
      SpatialShard<T>* shard,
      EEntityType type,
      CGeomSolid3* volume,
      const moho::math::Vector3f& supportSelector,
      const Vector4f& fadePlane,
      scfa::fastvector<T*>& destination
    );
  };

  SCFA_LAYOUT_ASSERT(sizeof(SpatialShardData<UserEntity>) == 0x60, "SpatialShardData<T> size must be 0x60");
  SCFA_LAYOUT_ASSERT(
    offsetof(SpatialShardData<UserEntity>, mTimeSinceRecalc) == 0x14,
    "SpatialShardData<T>::mTimeSinceRecalc offset must be 0x14"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SpatialShardData<UserEntity>, mBounds) == 0x18,
    "SpatialShardData<T>::mBounds offset must be 0x18"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SpatialShardData<UserEntity>, mMapUnits) == 0x30,
    "SpatialShardData<T>::mMapUnits offset must be 0x30"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SpatialShardData<UserEntity>, mMapProjectiles) == 0x3C,
    "SpatialShardData<T>::mMapProjectiles offset must be 0x3C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SpatialShardData<UserEntity>, mMapProps) == 0x48,
    "SpatialShardData<T>::mMapProps offset must be 0x48"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SpatialShardData<UserEntity>, mMapEntities) == 0x54,
    "SpatialShardData<T>::mMapEntities offset must be 0x54"
  );

  /**
   * The spatial database: a recursive 4x4 shard partition over the playable
   * area plus a fade-ordered overflow map. 0x90 bytes.
   *
   * Two instantiations exist: `SpatialDB<MeshInstance>`, owned inline by
   * `MeshRenderer` at +0xAC, and `SpatialDB<UserEntity>`, owned inline by
   * `CWldSession` at +0x50. Their bodies differ only in pointer types -- which
   * is why the export names only one of them, and why this was previously as a
   * single flat `SpatialDB_MeshInstance` that had to serve as both the database
   * and the per-object handle.
   */
  template <class T>
  struct SpatialDB
  {
    fa::vector<SpatialShard<T>*> mShards; // +0x00, the 4x4 top-level shards
    SpatialShardData<T> mShardData;       // +0x10, entries outside the shard grid
    std::int32_t mMapWidth;               // +0x70
    std::int32_t mMapHeight;              // +0x74
    std::int32_t mShardWidth;             // +0x78
    std::int32_t mShardHeight;            // +0x7C
    std::int32_t mShardLevel;             // +0x80
    SpatialMap<T> mMapTree;               // +0x84, registered entries not yet bounded

    /**
     * shard vector.
     */
    SpatialDB();

    /**
     * members release the rest.
     */
    ~SpatialDB();

    SpatialDB(const SpatialDB&) = delete;
    SpatialDB& operator=(const SpatialDB&) = delete;

    void ResizeForMap(std::int32_t width, std::int32_t height);

    std::int32_t Collect(scfa::fastvector<T*>& dest, EEntityType type);
    std::int32_t CollectInBox(scfa::fastvector<T*>& dest, const moho::math::AxisAlignedBox3f& bounds);
    std::int32_t CollectInSphere(scfa::fastvector<T*>& dest, EEntityType type, const SphereBoundsProbe& probe);
    std::int32_t CollectInVolume(scfa::fastvector<T*>& dest, EEntityType type, CGeomSolid3* volume);
    std::int32_t CollectAllInVolume(
      scfa::fastvector<T*>& dest,
      CGeomSolid3* volume,
      const moho::math::Vector3f& supportSelector,
      const Vector4f& fadePlane
    );
    std::int32_t CollectInView(GeomCamera3* camera, scfa::fastvector<T*>& dest, EEntityType type);
  };

  /**
   * One object's registration in a `SpatialDB<T>` -- two words, embedded by
   * value in every participant (`MeshInstance` +0x0C, `UserEntity` +0x10,
   * `ShoreCell` +0x38, `CWldTerrainDecal` +0x0C, `WaveGenerator` +0x08).
   *
   * - `mDb` (+0x00) is the database registered into.
   * - `mNode` (+0x04) is the entry's iterator into whichever map holds it:
   *   the database's overflow map until the first `UpdateBounds`, a leaf
   *   lane's map after. Every member dereferences it immediately, because
   *   nothing calls one on an unregistered entry.
   *
   * Only the destructor and `Register` test `mDb`; `Unregister` zeroes it and
   * leaves `mNode` as it was.
   */
  template <class T>
  struct SpatialDBEntry
  {
    using iterator = typename SpatialMap<T>::iterator;

    SpatialDB<T>* mDb; // +0x00
    iterator mNode;    // +0x04

    SpatialDBEntry() noexcept
      : mDb(nullptr)
      , mNode()
    {}

    ~SpatialDBEntry()
    {
      if (mDb != nullptr) {
        Unregister();
      }
    }

    void Register(SpatialDB<T>* db, T* owner, std::int32_t routingMask);

    void Unregister();

    void UpdateDissolveCutoff(float cutoff);

    void UpdateBounds(const moho::math::AxisAlignedBox3f& bounds);
  };

  SCFA_LAYOUT_ASSERT(sizeof(SpatialDBEntry<UserEntity>) == 0x08, "SpatialDBEntry size must be 0x08");
  SCFA_LAYOUT_ASSERT(offsetof(SpatialDBEntry<UserEntity>, mNode) == 0x04, "SpatialDBEntry::mNode offset must be 0x04");
} // namespace moho
