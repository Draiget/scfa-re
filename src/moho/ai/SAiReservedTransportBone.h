// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "legacy/containers/Vector.h"
#include "moho/misc/WeakPtr.h"

namespace scfa
{
  class RType;
  class ReadArchive;
  class WriteArchive;
} // namespace scfa

namespace moho
{
  class Unit;

  /**
   * Transport attach-slot reservation payload.
   */
  struct SAiReservedTransportBone
  {
    static scfa::RType* sType;

    SAiReservedTransportBone() = default;

    /**
     * The copy constructor: copies both bone indices, links `reservedUnit` into the owner chain `other.reservedUnit`
     * sits in, and copy-constructs `reservedBones`.
     */
    SAiReservedTransportBone(const SAiReservedTransportBone& other);

    /**
     * Loads transport/attach indices, reserved unit weak link, and reserved
     * attach-bone list from one archive payload.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Saves transport/attach indices, reserved unit weak link, and reserved
     * attach-bone list into one archive payload.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    /**
     * Copies the transport/attach bone indices directly, relinks the `reservedUnit` weak-pointer node onto the source's
     * owner-chain slot (unlinking it from its previous owner chain first when the slot differs).
     */
    SAiReservedTransportBone& operator=(const SAiReservedTransportBone& other);

    std::uint32_t transportBoneIndex; // +0x00
    std::uint32_t attachBoneIndex;    // +0x04
    WeakPtr<Unit> reservedUnit;       // +0x08
    fa::vector<int> reservedBones;    // +0x10
  };

  SCFA_LAYOUT_ASSERT(sizeof(SAiReservedTransportBone) == 0x20, "SAiReservedTransportBone size must be 0x20");
  SCFA_LAYOUT_ASSERT(
    offsetof(SAiReservedTransportBone, transportBoneIndex) == 0x00,
    "SAiReservedTransportBone::transportBoneIndex offset must be 0x00"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SAiReservedTransportBone, attachBoneIndex) == 0x04,
    "SAiReservedTransportBone::attachBoneIndex offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SAiReservedTransportBone, reservedUnit) == 0x08,
    "SAiReservedTransportBone::reservedUnit offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SAiReservedTransportBone, reservedBones) == 0x10,
    "SAiReservedTransportBone::reservedBones offset must be 0x10"
  );

  /**
   * The implicit destructor: `reservedBones`' `_Tidy` frees the block and nulls
   * its lanes, then `~WeakPtr<Unit>` walks the owner chain to this node and
   * unlinks it. Eleven callers -- every erase, tidy and range destroy of the
   * vector that holds one.
   */
} // namespace moho
