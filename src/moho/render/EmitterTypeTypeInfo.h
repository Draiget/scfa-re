// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "gpg/core/reflection/Reflection.h"
#include "moho/render/EmitterType.h"

namespace moho
{
  class EmitterTypeTypeInfo : public gpg::REnumType
  {
  public:
    ~EmitterTypeTypeInfo() override;

    /**
     * Returns the reflection type name literal for EmitterType.
     */
    [[nodiscard]]
    const char* GetName() const override;

    /**
     * Writes enum width and finalizes metadata.
     */
    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(EmitterTypeTypeInfo) == 0x78, "EmitterTypeTypeInfo size must be 0x78");

  /**
   * Constructs/preregisters startup RTTI metadata for `moho::EmitterType`.
   */
  gpg::RType* register_EmitterTypeTypeInfo_00();

  /**
   * Registers `EmitterType` RTTI bootstrap and installs process-exit cleanup.
   */
  void register_EmitterTypeTypeInfo();
} // namespace moho
