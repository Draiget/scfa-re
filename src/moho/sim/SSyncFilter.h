// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "scfa/core/containers/FastVector.h"
#include "legacy/containers/Vector.h"
#include "moho/containers/BVIntSet.h"
#include "moho/render/camera/GeomCamera3.h"
#include "platform/Platform.h"

namespace moho
{
  /**
   * Compact sync mask payload used in CSimDriver::SetSyncFilterMaskA/SetSyncFilterMaskB.
   *
   * `Sim::AdvanceBeat` proves it by calling `BVIntSet::GetNext` directly on
   * `mSyncFilter.maskA` (with `this` = Sim+0x0AA8), and `CWldSession` builds the payload
   * as a `BVIntSet` before storing it.
   */
  using SSyncFilterMaskBlock = BVIntSet;

  /**
   * `BVIntSet::operator=` would additionally copy the per-instance metadata
   * word.
   */
  void CopySyncFilterMaskPayload(SSyncFilterMaskBlock& target, const SSyncFilterMaskBlock& source);

  /**
   * Sim sync filter state.
   *
   * Full size: 0x70 bytes.
   */
  struct SSyncFilter
  {
    int32_t focusArmy = -1;          // +0x00
    fa::vector<GeomCamera3> geoCams; // +0x04
    uint32_t geoCamVectorAuxWords[3]{}; // +0x14
    SSyncFilterMaskBlock maskA;         // +0x20
    bool optionFlag = false;            // +0x40
    uint8_t optionFlagAuxBytes[0x0F]{}; // +0x41
    SSyncFilterMaskBlock maskB;         // +0x50

    /**
     * Rebinds both fast mask vectors back to inline storage before the
     * compiler-generated member teardown continues with `geoCams`.
     */
    ~SSyncFilter();

    void CopyFrom(const SSyncFilter& source);
  };

  SCFA_LAYOUT_ASSERT(sizeof(SSyncFilter) == 0x70, "SSyncFilter size must be 0x70");
  SCFA_LAYOUT_ASSERT(offsetof(SSyncFilter, focusArmy) == 0x00, "focusArmy offset mismatch");
  SCFA_LAYOUT_ASSERT(offsetof(SSyncFilter, geoCams) == 0x04, "geoCams offset mismatch");
  SCFA_LAYOUT_ASSERT(offsetof(SSyncFilter, geoCamVectorAuxWords) == 0x14, "geoCamVectorAuxWords offset mismatch");
  SCFA_LAYOUT_ASSERT(offsetof(SSyncFilter, maskA) == 0x20, "maskA offset mismatch");
  SCFA_LAYOUT_ASSERT(offsetof(SSyncFilter, optionFlag) == 0x40, "optionFlag offset mismatch");
  SCFA_LAYOUT_ASSERT(offsetof(SSyncFilter, optionFlagAuxBytes) == 0x41, "optionFlagAuxBytes offset mismatch");
  SCFA_LAYOUT_ASSERT(offsetof(SSyncFilter, maskB) == 0x50, "maskB offset mismatch");
} // namespace moho
