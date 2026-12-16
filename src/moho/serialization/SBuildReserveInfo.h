// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "scfa/core/reflection/Reflection.h"
#include "moho/misc/WeakPtr.h"

namespace moho
{
  class CUnitCommand;
  class Unit;

  /**
   * One reserved-build entry containing a weak unit lane and a weak command lane.
   */
  struct SBuildReserveInfo
  {
    static scfa::RType* sType;
    [[nodiscard]] static scfa::RType* StaticGetClass();

    /**
     * Loads weak `Unit` and weak `CUnitCommand` payload lanes from archive storage.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Saves weak `Unit` and weak `CUnitCommand` payload lanes to archive storage.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    WeakPtr<Unit> mUnit;        // +0x00
    WeakPtr<CUnitCommand> mCom; // +0x08
  };

  SCFA_LAYOUT_ASSERT(sizeof(SBuildReserveInfo) == 0x10, "SBuildReserveInfo size must be 0x10");
  SCFA_LAYOUT_ASSERT(offsetof(SBuildReserveInfo, mUnit) == 0x00, "SBuildReserveInfo::mUnit offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(SBuildReserveInfo, mCom) == 0x08, "SBuildReserveInfo::mCom offset must be 0x08");
} // namespace moho
