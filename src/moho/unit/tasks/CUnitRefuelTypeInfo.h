// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  class CUnitRefuel;

  class CUnitRefuelTypeInfo final : public gpg::RType
  {
  public:
    /**
     * Preregisters `CUnitRefuel` RTTI into the reflection lookup table.
     */
    CUnitRefuelTypeInfo();

    ~CUnitRefuelTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;

    static void __stdcall AddBase_CCommandTask(gpg::RType* typeInfo);

    static gpg::RRef NewRef();

    static gpg::RRef CtrRef(void* objectStorage);

    static void Delete(void* objectStorage);

    static void Destruct(void* objectStorage);
  };

  /**
   * Constructs startup-owned `CUnitRefuelTypeInfo`.
   */
  void register_CUnitRefuelTypeInfo();

  SCFA_LAYOUT_ASSERT(sizeof(CUnitRefuelTypeInfo) == 0x64, "CUnitRefuelTypeInfo size must be 0x64");
} // namespace moho
