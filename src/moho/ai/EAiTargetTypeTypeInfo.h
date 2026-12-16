// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "scfa/core/reflection/Reflection.h"

namespace moho
{
  class EAiTargetTypeTypeInfo : public scfa::REnumType
  {
  public:
    ~EAiTargetTypeTypeInfo() override;

    /**
     * Returns the reflection type name literal for EAiTargetType.
     */
    [[nodiscard]]
    const char* GetName() const override;

    /**
     * Writes enum width, registers enum values, then finalizes metadata.
     */
    void Init() override;

  private:
    /**
     * Registers `EAiTargetType` enum option names/values.
     */
    void AddEnums();
  };

  /**
   * Registers `EAiTargetType` enum type-info.
   */
  void register_EAiTargetTypeTypeInfo();

  SCFA_LAYOUT_ASSERT(sizeof(EAiTargetTypeTypeInfo) == 0x78, "EAiTargetTypeTypeInfo size must be 0x78");
} // namespace moho
