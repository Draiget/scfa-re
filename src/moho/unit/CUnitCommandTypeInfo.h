// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  class CUnitCommandTypeInfo final : public gpg::RType
  {
  public:
    /**
     * Constructs and preregisters reflection metadata for `CUnitCommand`.
     */
    CUnitCommandTypeInfo();

    ~CUnitCommandTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;

  private:
    static void AddBase_CScriptObject(gpg::RType* typeInfo);

    static void AddBase_Broadcaster_ECommandEvent(gpg::RType* typeInfo);

    /**
     * Applies the base registration pair and version lane.
     */
    static void ApplyLegacyBaseVersionLane(gpg::RType* typeInfo);
  };

  SCFA_LAYOUT_ASSERT(sizeof(CUnitCommandTypeInfo) == 0x64, "CUnitCommandTypeInfo size must be 0x64");

  /**
   * Ensures `CUnitCommandTypeInfo` is constructed and registers teardown.
   */
  void register_CUnitCommandTypeInfo();
} // namespace moho
