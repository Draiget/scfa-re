// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  class SAiReservedTransportBoneTypeInfo : public gpg::RType
  {
  public:
    ~SAiReservedTransportBoneTypeInfo() override;

    [[nodiscard]]
    const char* GetName() const override;

    void Init() override;
  };

  /**
   * Registers `SAiReservedTransportBone` type-info.
   */
  void register_SAiReservedTransportBoneTypeInfo();

  SCFA_LAYOUT_ASSERT(
    sizeof(SAiReservedTransportBoneTypeInfo) == 0x64,
    "SAiReservedTransportBoneTypeInfo size must be 0x64"
  );
} // namespace moho
