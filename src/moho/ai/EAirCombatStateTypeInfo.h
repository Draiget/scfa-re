// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "scfa/core/reflection/Reflection.h"
#include "moho/ai/EAirCombatState.h"

namespace moho
{
  class EAirCombatStateTypeInfo : public scfa::REnumType
  {
  public:
    ~EAirCombatStateTypeInfo() override;

    /**
     * Returns the reflection type name literal for EAirCombatState.
     */
    [[nodiscard]]
    const char* GetName() const override;

    /**
     * Writes enum width and finalizes metadata.
     */
    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(EAirCombatStateTypeInfo) == 0x78, "EAirCombatStateTypeInfo size must be 0x78");

} // namespace moho
