// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/reflection/Reflection.h"

namespace LuaPlus
{
  class LuaStateTypeInfo : public gpg::RType
  {
  public:
    /**
     * Constructs the LuaState runtime type descriptor and preregisters it
     * with reflection registry using `typeid(LuaState)`.
     */
    LuaStateTypeInfo();

    ~LuaStateTypeInfo() override;

    [[nodiscard]]
    const char* GetName() const override;

    void Init() override;
  };
  SCFA_LAYOUT_ASSERT(sizeof(LuaStateTypeInfo) == 0x64, "LuaStateTypeInfo must be 0x64");

  /**
   * Constructs the static `LuaStateTypeInfo` descriptor in place, which
   * preregisters `LuaState`, and hands its destructor to `atexit`.
   */
  gpg::RType* register_LuaStateTypeInfo();
} // namespace LuaPlus
