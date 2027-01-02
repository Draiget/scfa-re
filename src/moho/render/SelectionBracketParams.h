// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include <cstdint>

#include "scfa/core/utils/SharedSetting.h"

namespace moho
{
  extern scfa::TSharedSetting<float> ren_SelectionSizeFudge;

  extern scfa::TSharedSetting<float> ren_SelectionHeightFudge;

  extern scfa::TSharedSetting<float> ren_UnitSelectionScale;

  extern scfa::TSharedSetting<std::uint32_t> ren_SelectColor;

  extern scfa::TSharedSetting<float> ren_SelectBracketMinPixelSize;

  extern scfa::TSharedSetting<float> ren_SelectBracketSize;

  /**
   * Imports `/lua/renderselectparams.lua`, applies selection render tuning fields when present, and returns the
   * caller-owned sentinel pointer unchanged.
   */
  [[nodiscard]] void* LoadLuaSelectionParams(void* selectionParamsSentinel);

  /**
   * Cross-TU accessor for the one-shot "the Lua tuning table has already been imported" latch.
   * `func_DrawSelectionBrackets` both tests it and republishes it.
   */
  [[nodiscard]] void*& SelectionParamsSentinel() noexcept;
} // namespace moho
