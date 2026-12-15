// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/reflection/Reflection.h"
#include "moho/serialization/SBuildReserveInfo.h"

namespace moho
{
  class SBuildReserveInfoTypeInfo final : public gpg::RType
  {
  public:
    ~SBuildReserveInfoTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(SBuildReserveInfoTypeInfo) == 0x64, "SBuildReserveInfoTypeInfo size must be 0x64");

  /**
   * Constructs startup-owned `SBuildReserveInfoTypeInfo` storage and preregisters RTTI.
   */
  [[nodiscard]] gpg::RType* preregister_SBuildReserveInfoTypeInfo();

  /**
   * Runs preregistration for `SBuildReserveInfoTypeInfo`.
   */
  void register_SBuildReserveInfoTypeInfoStartup();
} // namespace moho
