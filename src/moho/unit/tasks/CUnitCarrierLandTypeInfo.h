// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  class CUnitCarrierLand;

  class CUnitCarrierLandTypeInfo final : public gpg::RType
  {
  public:
    CUnitCarrierLandTypeInfo();

    ~CUnitCarrierLandTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;

    static void __stdcall AddBase_CCommandTask(gpg::RType* typeInfo);

    static gpg::RRef NewRef();

    /**
     * Placement-constructs one carrier-land task runtime lane in caller
     * storage and returns typed reflection reference.
     */
    static gpg::RRef CtrRef(void* objectStorage);

    static void Delete(void* objectStorage);

    static void Destruct(void* objectStorage);
  };

  void register_CUnitCarrierLandTypeInfo();

  SCFA_LAYOUT_ASSERT(sizeof(CUnitCarrierLandTypeInfo) == 0x64, "CUnitCarrierLandTypeInfo size must be 0x64");
} // namespace moho
