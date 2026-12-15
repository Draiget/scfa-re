// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  class CUnitCallLandTransport;

  class CUnitCallLandTransportTypeInfo final : public gpg::RType
  {
  public:
    /**
     * Preregisters RTTI metadata for `CUnitCallLandTransport`.
     */
    CUnitCallLandTransportTypeInfo();

    ~CUnitCallLandTransportTypeInfo() override;

    /**
     * Returns the reflected type name literal for `CUnitCallLandTransport`.
     */
    [[nodiscard]] const char* GetName() const override;

    /**
     * Sets reflected size/callbacks and binds `CCommandTask` as base type.
     */
    void Init() override;

    static void __stdcall AddBase_CCommandTask(gpg::RType* typeInfo);

    static gpg::RRef NewRef();

    static gpg::RRef CtrRef(void* objectStorage);

    static void Delete(void* objectStorage);

    static void Destruct(void* objectStorage);
  };

  /**
   * Constructs the global type-info owner.
   */
  void register_CUnitCallLandTransportTypeInfo();

  SCFA_LAYOUT_ASSERT(
    sizeof(CUnitCallLandTransportTypeInfo) == 0x64,
    "CUnitCallLandTransportTypeInfo size must be 0x64"
  );
} // namespace moho
