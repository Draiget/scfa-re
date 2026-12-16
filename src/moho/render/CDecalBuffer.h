// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "legacy/containers/Map.h"
#include "legacy/containers/Set.h"
#include <cstddef>
#include <cstdint>

#include "legacy/containers/Vector.h"
#include "moho/render/CDecalTypes.h"
#include "moho/sim/IdPool.h"
#include "moho/math/Vector2.h"

namespace scfa
{
  class RType;
  class ReadArchive;
} // namespace scfa

namespace moho
{
  class Sim;
  class CArmyImpl;
  class CDecalHandle;

  class CDecalHandle;

  /**
   * The start-tick bucket table is
   * `std::map<unsigned, std::set<CDecalHandle*>>`. The outer node is 0x20:
   * links 0x0C, the tick key at +0x0C, the inner set's own 0x0C
   * `{proxy, head, size}` header at +0x10 as the mapped value, colour and nil
   * at +0x1C/+0x1D. The inner node is 0x14: links 0x0C, the handle pointer at
   * +0x0C, colour and nil at +0x10/+0x11.
   */
  using CDecalBucketSet = fa::set<CDecalHandle*>;
  using CDecalStartTickMapStorage = fa::map<std::uint32_t, CDecalBucketSet>;
  SCFA_LAYOUT_ASSERT(sizeof(CDecalStartTickMapStorage) == 0x0C, "CDecalStartTickMapStorage size must be 0x0C");

  class CDecalBuffer
  {
  public:
    /**
     * Saves this object's members.
     */
    void MemberSerialize(scfa::WriteArchive* ar) const;

    /**
     * Loads this object's members.
     */
    void MemberDeserialize(scfa::ReadArchive* ar);

    static scfa::RType* sType;

    /**
     * Returns cached reflection descriptor for `CDecalBuffer`.
     */
    [[nodiscard]]
    static scfa::RType* StaticGetClass();

  public:
    /**
     * Initializes decal runtime storage (id pool, handle list, start-tick buckets).
     */
    CDecalBuffer();

    /**
     * Initializes decal runtime storage bound to a Sim owner.
     */
    explicit CDecalBuffer(Sim* sim);

    /**
     * Destroys live decal handles and releases container backing storage.
     */
    ~CDecalBuffer();

    /**
     * Advances decal lifetime queues and performs per-tick decal cleanup.
     */
    void CleanupTick();

    /**
     * Creates one script-visible decal handle, links it into active tracking,
     * and initializes per-army visibility flags for the new decal.
     */
    [[nodiscard]]
    CDecalHandle* CreateHandle(const SDecalInfo& info);

    /**
     * Load counterpart of `WriteDecalHandles`: reads owned `CDecalHandle` pointers until the null sentinel, tail-links
     * each one into the intrusive handle list, and - gated on a non-zero start tick.
     */
    void ReadDecalHandles(scfa::ReadArchive* ar);

    /**
     * Removes one handle from active tracking, queues object-id retirement, and deletes the handle.
     */
    void DestroyHandle(CDecalHandle* handle);

    /**
     * Swaps runtime storage pointers for both decal publish vectors:
     * visible decals and pending hide object-id lanes.
     */
    void SwapVectors(fa::vector<SDecalInfo>* addDecals, fa::vector<std::uint32_t>* removeDecals);

  private:
    /**
     * Delegates one recycle-window tick to `IdPool::Update`.
     */
    void AdvanceIdPoolWindow();

    /**
     * Tests whether an observer army may currently detect a decal owned by `sourceArmy`.
     */
    [[nodiscard]]
    bool IsDecalVisibleForArmy(const CArmyImpl* sourceArmy, const SDecalInfo& info, CArmyImpl* observerArmy) const;

    /**
     * Computes world-space XZ AABB bounds for a rotated decal quad.
     */
    static void
    ProjectDecalToBoundsXZ(const SDecalInfo& info, moho::math::Vector2f& outMax, moho::math::Vector2f& outMin);

  public:
    Sim* mSim;                                       // +0x0000
    std::uint32_t mReserved04;                       // +0x0004
    IdPool mPool;                                    // +0x0008
    CDecalHandleList mHandleListHead;                // +0x0CB8
    CDecalStartTickMapStorage mStartTickBuckets;     // +0x0CC0
    fa::vector<SDecalInfo> mVisibleDecals;           // +0x0CCC
    fa::vector<std::uint32_t> mPendingHideObjectIds; // +0x0CDC
    std::uint32_t mPendingHideObjectIdsAux;          // +0x0CEC
#if SCFA_ARCH_64BIT
    /// Added in our engine implementation (sim_DecalSettledSkip): the decals `CleanupTick` still visits, in
    /// handle-list order. A decal leaves it once its flags hold every bit a visit could set (`mSettledMask`) and its
    /// focus state is what a visit would leave; then a visit changes nothing until the alliances, the army list or
    /// the focus army change, which puts every decal back (`mActiveValid`).
    CDecalActiveList mActiveHead;
    std::uint32_t mSettledMask = 0;
    std::int32_t mSettledFocus = -2;
    std::size_t mSettledArmies = 0;
    bool mActiveValid = false;
#endif
  };

  /// Added in our engine implementation: see `CDecalBuffer::mActiveHead`
  /// (64-bit).
  extern bool sim_DecalSettledSkip;

  SCFA_LAYOUT_ASSERT(offsetof(CDecalBuffer, mSim) == 0x0000, "CDecalBuffer::mSim offset must be 0x0000");
  SCFA_LAYOUT_ASSERT(offsetof(CDecalBuffer, mPool) == 0x0008, "CDecalBuffer::mPool offset must be 0x0008");
  SCFA_LAYOUT_ASSERT(
    offsetof(CDecalBuffer, mHandleListHead) == 0x0CB8,
    "CDecalBuffer::mHandleListHead offset must be 0x0CB8"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CDecalBuffer, mStartTickBuckets) == 0x0CC0,
    "CDecalBuffer::mStartTickBuckets offset must be 0x0CC0"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CDecalBuffer, mVisibleDecals) == 0x0CCC,
    "CDecalBuffer::mVisibleDecals offset must be 0x0CCC"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CDecalBuffer, mPendingHideObjectIds) == 0x0CDC,
    "CDecalBuffer::mPendingHideObjectIds offset must be 0x0CDC"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CDecalBuffer, mPendingHideObjectIdsAux) == 0x0CEC,
    "CDecalBuffer::mPendingHideObjectIdsAux offset must be 0x0CEC"
  );
  SCFA_LAYOUT_ASSERT(sizeof(CDecalBuffer) == 0xCF0, "CDecalBuffer size must be 0xCF0");
} // namespace moho
