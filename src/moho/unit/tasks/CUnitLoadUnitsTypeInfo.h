// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  class CUnitLoadUnits;

  class CUnitLoadUnitsTypeInfo final : public gpg::RType
  {
  public:
    /**
     * Chains the `gpg::RType` base constructor and preregisters
     * `CUnitLoadUnits` into the reflection lookup table.
     */
    CUnitLoadUnitsTypeInfo();

    ~CUnitLoadUnitsTypeInfo() override;

    /**
     * Returns the reflected type name literal for `CUnitLoadUnits`.
     */
    [[nodiscard]] const char* GetName() const override;

    /**
     * Sets reflected size/callback lanes, registers `CCommandTask` as the base
     * slice, and finalizes initialization.
     */
    void Init() override;

    static void __stdcall AddBase_CCommandTask(gpg::RType* typeInfo);

    static gpg::RRef NewRef();

    static gpg::RRef CtrRef(void* objectStorage);

    static void Delete(void* objectStorage);

    static void Destruct(void* objectStorage);
  };

  SCFA_LAYOUT_ASSERT(sizeof(CUnitLoadUnitsTypeInfo) == 0x64, "CUnitLoadUnitsTypeInfo size must be 0x64");

  /**
   * Constructs the static `CUnitLoadUnitsTypeInfo` descriptor in place and
   * returns it.
   */
  [[nodiscard]] gpg::RType* preregister_CUnitLoadUnitsTypeInfo();
} // namespace moho

namespace gpg
{
  /**
   * Builds one typed reflection reference for `moho::CUnitLoadUnits*`,
   * preserving dynamic-derived ownership and base-offset adjustment.
   */
  gpg::RRef* RRef_CUnitLoadUnits(gpg::RRef* outRef, moho::CUnitLoadUnits* value);
} // namespace gpg
