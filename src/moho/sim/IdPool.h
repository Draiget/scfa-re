// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once
#include <cstddef>
#include <cstdint>

#include "scfa/core/containers/FastVector.h"
#include "moho/containers/BVIntSet.h"

namespace scfa
{
  class RType;
  class ReadArchive;
  class WriteArchive;
} // namespace scfa

namespace moho
{
  struct SimSubRes2
  {
    BVIntSet mData[100];   // +0x0000..+0x0C7F
    int32_t mStart;        // +0x0C80
    int32_t mEnd;          // +0x0C84

    /**
     * Copies one BVIntSet snapshot into the tail slot and advances `mEnd` modulo 100.
     */
    void PushSnapshot(const BVIntSet& snapshot);

    /**
     * Releases heap storage from the oldest slot (if any) and advances `mStart` modulo 100.
     */
    void PopOldest();

    /**
     * Drains all active history slots and resets the ring indices to empty state.
     */
    void Reset();

    /**
     * Copy assignment of the 100-slot history ring: unless `other` is this ring, drains every live slot (`Reset`), then
     * pushes a copy of each of `other`'s live snapshots from `mStart` to `mEnd` in ring order (`PushSnapshot`).
     */
    SimSubRes2& operator=(const SimSubRes2& other);

    // Spelled out because operator= above is user-provided; both stay what the
    // compiler generated (`IdPool`'s implicit copy relies on this one).
    SimSubRes2() = default;
    SimSubRes2(const SimSubRes2&) = default;
  };
  SCFA_LAYOUT_ASSERT(offsetof(SimSubRes2, mData) == 0x0000, "SimSubRes2::mData offset must be 0x0000");
  SCFA_LAYOUT_ASSERT(offsetof(SimSubRes2, mStart) == 0x0C80, "SimSubRes2::mStart offset must be 0x0C80");
  SCFA_LAYOUT_ASSERT(offsetof(SimSubRes2, mEnd) == 0x0C84, "SimSubRes2::mEnd offset must be 0x0C84");
  SCFA_LAYOUT_ASSERT(sizeof(SimSubRes2) == 0xC88, "SimSubRes2 size must be 0xC88");

  /**
   * Evidence, converging from four independent sites:
   * - `EntityDB::mIdPoolTree`'s node (`fa::map<std::uint32_t, IdPool>`,
   *   `EntityDb.h`) places `IdPool` at node+0x18, one 4-byte word after the
   *   node's `key`+0x10..0x14 -- i.e. a forced pad word between key and
   *   payload that only 8-byte alignment on the payload explains (writes the
   *   key at `node+0x10` and copy-constructs the pool at `node+0x18`).
   * - `moho::CDecalBuffer` (`CDecalBuffer.h`) carries a hand-inserted
   *   `mReserved04` pad dword between its 4-byte `Sim*` and `IdPool mPool` --
   *   without an alignment requirement on `IdPool` the compiler would place
   *   `mPool` at +0x04 with no pad needed, so that manual pad is itself
   *   evidence of the same requirement, worked around instead of modelled.
   *   - `sizeof(IdPool) == 0xCB0` is already a multiple of 8, and every existing
   *     embedding (`CommandManager::mIdPool`@0x00, `CDecalBuffer::mPool`@0x08,
   *     `CCommandDb::pool`@0x10) sits at an offset that is *also* a
   *     multiple of 8, so this alignment is free everywhere `IdPool` is already
   *     embedded -- it changes no existing `offsetof`/`sizeof` assertion.
   */
  class IdPool
  {
  public:
    static scfa::RType* sType;

    /**
     * Initializes the released-id bitset and the 100-slot recycle history ring.
     */
    IdPool();

    /**
     * Queues one released low-id bit into the current recycle-history tail bucket.
     */
    BVIntSetAddResult QueueReleasedLowId(unsigned int lowId);

    /**
     * Advances the 100-slot recycle ring, merges the oldest slot into released ids,
     * and backtracks the next-low-id cursor when necessary.
     */
    void Update();

    int32_t mNextLowId; // +0x00
    int32_t mReserved04;
    /**
     * Both zero-caller and unreachable, and both equally consistent with
     * `BVSet<T,U>`'s identical `{lane, gap, BVIntSet@+0x08}` shape -- the
     * bodies never touch the lanes ahead of the set, so the owner is not
     * decidable from them. Formerly transcribed as free functions over a
     * reach-in view in moho/containers/BVIntSet.cpp.
     */
    BVIntSet mReleasedLows; // +0x08
    SimSubRes2 mSubRes2;    // +0x28

    /**
     * Reads the next low-id cursor and released-id set from archive.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Compacts the released-id set with the recycle ring and writes it to archive.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;
  };
  SCFA_LAYOUT_ASSERT(offsetof(IdPool, mNextLowId) == 0x00, "IdPool::mNextLowId offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(IdPool, mReserved04) == 0x04, "IdPool::mReserved04 offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(IdPool, mReleasedLows) == 0x08, "IdPool::mReleasedLows offset must be 0x08");
  SCFA_LAYOUT_ASSERT(offsetof(IdPool, mSubRes2) == 0x28, "IdPool::mSubRes2 offset must be 0x28");
  SCFA_LAYOUT_ASSERT(sizeof(IdPool) == 0xCB0, "IdPool size must be 0xCB0");
  static_assert(alignof(IdPool) == 8, "IdPool alignment must be 8");
} // namespace moho
