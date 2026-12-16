// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "scfa/core/reflection/Reflection.h"

namespace moho
{
  class CDiscoveryServiceTypeInfo final : public scfa::RType
  {
  public:
    CDiscoveryServiceTypeInfo();

    ~CDiscoveryServiceTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(CDiscoveryServiceTypeInfo) == 0x64, "CDiscoveryServiceTypeInfo size must be 0x64");

  void register_CDiscoveryServiceTypeInfoStartup();
} // namespace moho
