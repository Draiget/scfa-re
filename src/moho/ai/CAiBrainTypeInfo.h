// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "scfa/core/reflection/Reflection.h"

namespace moho
{
  class CAiBrainTypeInfo : public scfa::RType
  {
  public:
    /**
     * Preregisters `CAiBrain` RTTI for this type-info helper.
     */
    CAiBrainTypeInfo();

    ~CAiBrainTypeInfo() override;

    [[nodiscard]]
    const char* GetName() const override;

    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(CAiBrainTypeInfo) == 0x64, "CAiBrainTypeInfo size must be 0x64");

  /**
   * Ensures startup construction of `CAiBrainTypeInfo`.
   */
  void register_CAiBrainTypeInfoStartup();
} // namespace moho
