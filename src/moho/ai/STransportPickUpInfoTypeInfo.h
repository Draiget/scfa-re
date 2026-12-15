// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  class STransportPickUpInfoTypeInfo : public gpg::RType
  {
  public:
    /**
     * Preregisters `STransportPickUpInfo` RTTI so lookup resolves to this
     * type helper.
     */
    STransportPickUpInfoTypeInfo();

    ~STransportPickUpInfoTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  /**
   * Registers `STransportPickUpInfo` type-info and installs process-exit
   * cleanup.
   */
  void register_STransportPickUpInfoTypeInfo();

  SCFA_LAYOUT_ASSERT(sizeof(STransportPickUpInfoTypeInfo) == 0x64, "STransportPickUpInfoTypeInfo size must be 0x64");
} // namespace moho
