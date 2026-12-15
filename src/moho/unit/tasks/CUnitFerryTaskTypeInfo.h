// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  class CUnitFerryTask;

  class CUnitFerryTaskTypeInfo final : public gpg::RType
  {
  public:
    /**
     * Preregisters `CUnitFerryTask` RTTI into the reflection lookup table.
     */
    CUnitFerryTaskTypeInfo();

    ~CUnitFerryTaskTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;

    static void __stdcall AddBase_CCommandTask(gpg::RType* typeInfo);

    static gpg::RRef NewRef();

    static gpg::RRef CtrRef(void* objectStorage);

    static void Delete(void* objectStorage);

    static void Destruct(void* objectStorage);
  };

  void register_CUnitFerryTaskTypeInfo();

  SCFA_LAYOUT_ASSERT(sizeof(CUnitFerryTaskTypeInfo) == 0x64, "CUnitFerryTaskTypeInfo size must be 0x64");
} // namespace moho
