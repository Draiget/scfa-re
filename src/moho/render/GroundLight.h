// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include <algorithm>
#include <array>

#include "moho/sim/CWldMap.h"

namespace moho
{
  // Added in our engine implementation: what the sun's shadow leaves of open level ground's light (0..1 per colour), as
  // the terrain shaders light it: the map's ambience and shadow fill against those with its sun.
  [[nodiscard]] inline std::array<float, 3> GroundLightInShadow(
    const IWldTerrainRes& terrain
  )
  {
    moho::math::Vector3f direction = terrain.GetSunDirection();
    direction.Normalize();
    const float height = std::max(direction.Y(), 0.0f);
    const moho::math::Vector3f sun = terrain.GetSunColor();
    const moho::math::Vector3f sky = terrain.GetSunAmbience();
    const moho::math::Vector3f fill = terrain.GetShadowFillColor();
    const float strength = terrain.GetLightingMultiplier();
    const auto share = [&](const float sunPart, const float skyPart, const float fillPart) {
      const auto lit = [&](const float light) {
        return strength * light + fillPart * (1.0f - light);
      };
      const float open = lit(sunPart * height + skyPart);
      return open > 1.0e-3f ? std::clamp(lit(skyPart) / open, 0.05f, 1.0f) : 1.0f;
    };
    return {share(sun.X(), sky.X(), fill.X()), share(sun.Y(), sky.Y(), fill.Y()), share(sun.Z(), sky.Z(), fill.Z())};
  }
} // namespace moho
