// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "legacy/containers/String.h"
#include "moho/math/Vector3.h"

namespace moho
{
  /**
   * Carries one oriented world-space text draw command for debug rendering.
   */
  struct SDebugScreenText
  {
    moho::math::Vector3f origin; // +0x00
    moho::math::Vector3f xAxis;  // +0x0C
    moho::math::Vector3f yAxis;  // +0x18
    fa::string text;        // +0x24
    std::int32_t pointSize; // +0x40
    std::uint32_t color;    // +0x44
  };

  SCFA_LAYOUT_ASSERT(offsetof(SDebugScreenText, origin) == 0x00, "SDebugScreenText::origin offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(SDebugScreenText, xAxis) == 0x0C, "SDebugScreenText::xAxis offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(offsetof(SDebugScreenText, yAxis) == 0x18, "SDebugScreenText::yAxis offset must be 0x18");
  SCFA_LAYOUT_ASSERT(offsetof(SDebugScreenText, text) == 0x24, "SDebugScreenText::text offset must be 0x24");
  SCFA_LAYOUT_ASSERT(offsetof(SDebugScreenText, pointSize) == 0x40, "SDebugScreenText::pointSize offset must be 0x40");
  SCFA_LAYOUT_ASSERT(offsetof(SDebugScreenText, color) == 0x44, "SDebugScreenText::color offset must be 0x44");
  SCFA_LAYOUT_ASSERT(sizeof(SDebugScreenText) == 0x48, "SDebugScreenText size must be 0x48");
} // namespace moho
