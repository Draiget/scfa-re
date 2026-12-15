// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  class REmitterBlueprintTypeInfo final : public gpg::RType
  {
  public:
    REmitterBlueprintTypeInfo();

    ~REmitterBlueprintTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;

    /**
     * Registers `REffectBlueprint` as this type's reflected base at offset 0.
     */
    static void AddBase_REffectBlueprint(gpg::RType* typeInfo);

    static void AddFields(gpg::RType* typeInfo);

    /**
     * Placement-constructs one `REmitterBlueprint` in caller storage and
     * returns a typed reflection ref.
     */
    static gpg::RRef CtrRef(void* objectMemory);
  };

  void register_REmitterBlueprintTypeInfo();

  SCFA_LAYOUT_ASSERT(sizeof(REmitterBlueprintTypeInfo) == 0x64, "REmitterBlueprintTypeInfo size must be 0x64");
} // namespace moho
