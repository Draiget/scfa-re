// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  class CAiTargetTypeInfo : public gpg::RType
  {
  public:
    /**
     * Preregisters `CAiTarget` RTTI so lookup resolves to this type helper.
     */
    CAiTargetTypeInfo();

    ~CAiTargetTypeInfo() override;

    /**
     * Returns the reflection type name literal for CAiTarget.
     */
    [[nodiscard]]
    const char* GetName() const override;

    /**
     * Writes `size_` for CAiTarget, then performs base-init/finalization.
     */
    void Init() override;
  };

  /**
   * Registers `CAiTarget` type-info object and installs process-exit cleanup.
   */
  void register_CAiTargetTypeInfo();

  SCFA_LAYOUT_ASSERT(sizeof(CAiTargetTypeInfo) == 0x64, "CAiTargetTypeInfo size must be 0x64");
} // namespace moho
