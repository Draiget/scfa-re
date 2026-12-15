// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include "gpg/core/reflection/Reflection.h"

namespace gpg
{
  class RObjectTypeInfo final : public gpg::RType
  {
  public:
    RObjectTypeInfo();
    ~RObjectTypeInfo() override;
    [[nodiscard]] const char* GetName() const override;
    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(RObjectTypeInfo) == 0x64, "RObjectTypeInfo size must be 0x64");

  void register_RObjectTypeInfoStartup();
} // namespace gpg
