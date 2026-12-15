// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  /**
   * Reflected descriptor for `moho::CUIWorldView`.
   *
   * Without it `gpg::LookupRType` cannot name the class, so every
   * `SCR_FromLua_CUIWorldView` in the world-view binder family fails to resolve
   * the control Lua hands it and raises out of the binding - the same failure
   * that kept `CMauiLuaDragger` from ever running a button's `OnClick`.
   */
  class CUIWorldViewTypeInfo final : public gpg::RType
  {
  public:
    /**
     * Pre-registers the reflected `CUIWorldView` descriptor.
     */
    CUIWorldViewTypeInfo();

    ~CUIWorldViewTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  void register_CUIWorldViewTypeInfoStartup();
} // namespace moho
