// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  class CAiTransportImplTypeInfo : public gpg::RType
  {
  public:
    /**
     * Preregisters `CAiTransportImpl` RTTI so lookup resolves to this type
     * helper.
     */
    CAiTransportImplTypeInfo();

    ~CAiTransportImplTypeInfo() override;

    [[nodiscard]]
    const char* GetName() const override;

    void Init() override;
  };

  /**
   * Registers `CAiTransportImpl` type-info object and installs process-exit
   * cleanup.
   */
  void register_CAiTransportImplTypeInfo();

  SCFA_LAYOUT_ASSERT(sizeof(CAiTransportImplTypeInfo) == 0x64, "CAiTransportImplTypeInfo size must be 0x64");
} // namespace moho
