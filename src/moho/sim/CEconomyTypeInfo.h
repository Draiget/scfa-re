// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "scfa/core/reflection/Reflection.h"

namespace moho
{
  class CEconomyTypeInfo final : public scfa::RType
  {
  public:
    CEconomyTypeInfo();

    ~CEconomyTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(CEconomyTypeInfo) == 0x64, "CEconomyTypeInfo size must be 0x64");

  void register_CEconomyTypeInfoStartup();
} // namespace moho
