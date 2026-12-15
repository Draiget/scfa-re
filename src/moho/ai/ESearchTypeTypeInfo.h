// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  class ESearchTypeTypeInfo : public gpg::REnumType
  {
  public:
    /**
     * Preregisters `ESearchType` enum metadata with the reflection runtime.
     */
    ESearchTypeTypeInfo();

    ~ESearchTypeTypeInfo() override;

    /**
     * Returns the reflection type name literal for `ESearchType`.
     */
    [[nodiscard]]
    const char* GetName() const override;

    /**
     * Writes enum width and finalizes metadata.
     */
    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(ESearchTypeTypeInfo) == 0x78, "ESearchTypeTypeInfo size must be 0x78");

  /**
   * Constructs/preregisters startup RTTI descriptor for `ESearchType`.
   */
  void register_ESearchTypeTypeInfo();
} // namespace moho
