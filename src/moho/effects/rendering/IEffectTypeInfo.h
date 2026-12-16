// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "scfa/core/reflection/Reflection.h"

namespace moho
{
  class IEffectTypeInfo : public scfa::RType
  {
  public:
    ~IEffectTypeInfo() override;

    [[nodiscard]]
    const char* GetName() const override;

    /**
     * Sets `IEffect` object size metadata, registers `CScriptObject` as
     * reflection base at offset `0`, then finalizes type registration.
     */
    void Init() override;

  private:
    static void AddBase_CScriptObject(scfa::RType* typeInfo);
  };

  SCFA_LAYOUT_ASSERT(sizeof(IEffectTypeInfo) == 0x64, "IEffectTypeInfo size must be 0x64");
} // namespace moho
