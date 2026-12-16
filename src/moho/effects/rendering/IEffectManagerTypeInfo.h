// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "scfa/core/reflection/Reflection.h"

namespace moho
{
  class IEffectManagerTypeInfo : public scfa::RType
  {
  public:
    ~IEffectManagerTypeInfo() override;

    [[nodiscard]]
    const char* GetName() const override;

    /**
     * Sets interface object size metadata and finalizes RTTI registration.
     */
    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(IEffectManagerTypeInfo) == 0x64, "IEffectManagerTypeInfo size must be 0x64");
} // namespace moho
