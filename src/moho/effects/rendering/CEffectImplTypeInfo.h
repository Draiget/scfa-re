// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "scfa/core/reflection/Reflection.h"

namespace moho
{
  class CEffectImplTypeInfo : public scfa::RType
  {
  public:
    ~CEffectImplTypeInfo() override;

    [[nodiscard]]
    const char* GetName() const override;

    void Init() override;

  private:
    static void AddBase_IEffect(scfa::RType* typeInfo);
  };

  SCFA_LAYOUT_ASSERT(sizeof(CEffectImplTypeInfo) == 0x64, "CEffectImplTypeInfo size must be 0x64");

  /**
   * Constructs/preregisters startup RTTI metadata for `moho::CEffectImpl`.
   */
  scfa::RType* register_CEffectImplTypeInfo_00();

  /**
   * Registers `CEffectImpl` RTTI bootstrap and installs process-exit cleanup.
   */
  void register_CEffectImplTypeInfo();
} // namespace moho
