// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "scfa/core/reflection/Reflection.h"

namespace moho
{
  class CEconStorageTypeInfo final : public scfa::RType
  {
  public:
    CEconStorageTypeInfo();

    ~CEconStorageTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(CEconStorageTypeInfo) == 0x64, "CEconStorageTypeInfo size must be 0x64");

  void register_CEconStorageTypeInfoStartup();
} // namespace moho
