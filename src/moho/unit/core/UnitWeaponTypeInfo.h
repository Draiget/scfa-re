// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  class UnitWeaponTypeInfo final : public gpg::RType
  {
  public:
    /**
     * Constructs and preregisters reflection metadata for `UnitWeapon`.
     */
    UnitWeaponTypeInfo();

    /**
     * Releases reflected field/base vectors for `UnitWeapon`.
     */
    ~UnitWeaponTypeInfo() override;

    /**
     * Returns the reflection type-name literal for `UnitWeapon`.
     */
    [[nodiscard]] const char* GetName() const override;

    /**
     * Writes size metadata, adds `CScriptEvent` base relationship, and finalizes
     * `UnitWeapon` reflection type.
     */
    void Init() override;

    /**
     * Adds `CScriptEvent` as a reflected base for `UnitWeapon`.
     */
    static void AddBase_CScriptEvent(gpg::RType* typeInfo);
  };

  SCFA_LAYOUT_ASSERT(sizeof(UnitWeaponTypeInfo) == 0x64, "UnitWeaponTypeInfo size must be 0x64");

  /**
   * Constructs the static `UnitWeaponTypeInfo` descriptor. Runs in the phase-1 initializer walk so consumers that call
   * `gpg::LookupRType(typeid(UnitWeapon))` cannot outrun it.
   */
  [[nodiscard]] gpg::RType* preregister_UnitWeaponTypeInfo();
} // namespace moho
