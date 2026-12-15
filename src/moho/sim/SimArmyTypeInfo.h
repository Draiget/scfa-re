// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  class SimArmyTypeInfo : public gpg::RType
  {
  public:
    /**
     * Initializes RTTI preregistration state for SimArmy metadata.
     */
    SimArmyTypeInfo();

    /**
     * Scalar deleting destructor thunk for SimArmyTypeInfo.
     */
    ~SimArmyTypeInfo() override;

    /**
     * Returns the reflection type label for SimArmy.
     */
    [[nodiscard]]
    const char* GetName() const override;

    /**
     * Sets SimArmy size metadata, registers IArmy base subobject mapping,
     * and finalizes reflection type setup.
     */
    void Init() override;

  private:
    /**
     * Registers IArmy as a reflected base at subobject offset +0x08.
     */
    static void AddBase_IArmy(gpg::RType* typeInfo);
  };

  SCFA_LAYOUT_ASSERT(sizeof(SimArmyTypeInfo) == 0x64, "SimArmyTypeInfo size must be 0x64");
} // namespace moho
