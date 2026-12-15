// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  class IAiSiloBuildTypeInfo : public gpg::RType
  {
  public:
    ~IAiSiloBuildTypeInfo() override;

    [[nodiscard]]
    const char* GetName() const override;

    void Init() override;
  };

  /**
   * Constructs and preregisters `IAiSiloBuildTypeInfo`.
   */
  void register_IAiSiloBuildTypeInfo();

  SCFA_LAYOUT_ASSERT(sizeof(IAiSiloBuildTypeInfo) == 0x64, "IAiSiloBuildTypeInfo size must be 0x64");
} // namespace moho
