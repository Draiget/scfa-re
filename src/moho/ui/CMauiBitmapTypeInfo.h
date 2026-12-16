// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "scfa/core/reflection/Reflection.h"

namespace moho
{
  class CMauiBitmapTypeInfo final : public scfa::RType
  {
  public:
    /**
     * Pre-registers the reflected `CMauiBitmap` descriptor.
     */
    CMauiBitmapTypeInfo();

    ~CMauiBitmapTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(CMauiBitmapTypeInfo) == 0x64, "CMauiBitmapTypeInfo size must be 0x64");

  /**
   * Constructs the `CMauiBitmap` type-info object.
   */
  void register_CMauiBitmapTypeInfoStartup();
} // namespace moho
