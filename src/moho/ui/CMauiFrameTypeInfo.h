// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "scfa/core/reflection/Reflection.h"

namespace moho
{
  class CMauiFrameTypeInfo final : public scfa::RType
  {
  public:
    CMauiFrameTypeInfo();

    ~CMauiFrameTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(CMauiFrameTypeInfo) == 0x64, "CMauiFrameTypeInfo size must be 0x64");

  void register_CMauiFrameTypeInfoStartup();
} // namespace moho
