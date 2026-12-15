// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  class RDebugOverlayClassTypeInfo : public gpg::RType
  {
  public:
    ~RDebugOverlayClassTypeInfo() override;

    /**
     * Returns the reflection type-name literal for `RDebugOverlayClass`.
     */
    [[nodiscard]]
    const char* GetName() const override;

    /**
     * Initializes reflection metadata for `RDebugOverlayClass`
     * (`sizeof = 0xA8`) and registers the `gpg::RType` base.
     */
    void Init() override;

  private:
    /**
     * Registers `gpg::RType` as reflection base for `RDebugOverlayClass`.
     */
    static void AddBase_RType(gpg::RType* typeInfo);
  };

  SCFA_LAYOUT_ASSERT(sizeof(RDebugOverlayClassTypeInfo) == 0x64, "RDebugOverlayClassTypeInfo size must be 0x64");
} // namespace moho
