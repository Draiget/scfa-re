// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  class RUnitBlueprintTypeInfo : public gpg::RType
  {
  public:
    /**
     * Constructs and preregisters the reflection descriptor for
     * `RUnitBlueprint`.
     */
    RUnitBlueprintTypeInfo();

    ~RUnitBlueprintTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    /**
     * Sets `RUnitBlueprint` size, registers `REntityBlueprint` base metadata,
     * and publishes unit-blueprint section fields.
     */
    void Init() override;

  private:
    /**
     * Adds `REntityBlueprint` as the reflected base class lane.
     */
    static void AddBaseREntityBlueprint(gpg::RType* typeInfo);

    /**
     * Registers unit-blueprint section field descriptors and descriptions.
     */
    static void AddFields(gpg::RType* typeInfo);
  };

  /**
   * Materializes and startup-registers `RUnitBlueprintTypeInfo`.
   */
  void register_RUnitBlueprintTypeInfo();

  SCFA_LAYOUT_ASSERT(sizeof(RUnitBlueprintTypeInfo) == 0x64, "RUnitBlueprintTypeInfo size must be 0x64");
} // namespace moho
