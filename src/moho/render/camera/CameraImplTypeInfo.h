// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  class CameraImplTypeInfo final : public gpg::RType
  {
  public:
    CameraImplTypeInfo();

    ~CameraImplTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(CameraImplTypeInfo) == 0x64, "CameraImplTypeInfo size must be 0x64");

  void register_CameraImplTypeInfoStartup();
} // namespace moho
