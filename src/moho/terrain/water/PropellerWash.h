// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <algorithm>
#include <cmath>
#include <string_view>

namespace moho::water
{
  // Both FA and FAF use this pair for the moving left and right wakes.
  // Some packs give them a trail_back id, so also check the material.
  inline bool MovingFront(
    std::string_view texture,
    std::string_view ramp
  )
  {
    return (texture.ends_with("water_splash_alpha_05.dds") || texture.ends_with("water_splash_alpha_06.dds")) &&
      ramp.ends_with("ramp_water_04.dds");
  }

  // The projections have the same scale, so the response is independent
  // of ship size and speed. Ignore rear mounts and turns past the beam.
  inline float BowShoulder(
    float side,
    float forward
  )
  {
    if (!(forward > 0.f))
      return 0.f;
    const float lateral = std::abs(side);
    if (lateral <= 0.26f * forward)
      return 0.f;
    const float t = std::clamp((lateral - 0.26f * forward) / (0.40f * forward), 0.f, 1.f);
    return t * t * (3.f - 2.f * t) * std::min(1.f, 2.f * forward / lateral);
  }

  // Spread a little of the original ripple across the water. A particle
  // leaves with a lateral velocity that dies away over its own lifetime.
  struct FrontSpread
  {
    float begin = 1.f, end = 1.f, drift = 0.f, decay = 0.f;
  };

  inline FrontSpread SpreadFront(
    float strength,
    float diameter,
    float life
  )
  {
    if (!(strength > 0.f && diameter > 0.f && life > 1.f))
      return {};
    const float a = std::min(strength, 1.f);
    const float speed = 0.78f * a * diameter / life;
    return {1.f + 0.38f * a, 1.f + 0.16f * a, speed, 1.f / life};
  }

  // Resolve the incident velocity onto the local waterline normal.
  // Seen from the moving hull the remainder runs down its side. A
  // small outward drift then separates the ripple from the shoulder.
  // This is a launch velocity only. Never steer an old ripple with a turn.
  struct BowVelocity
  {
    float forward, across;
  };

  inline BowVelocity ShedBow(
    float speed,
    float slope,
    float gain,
    float drift
  )
  {
    const float k = std::clamp(slope, 0.f, 2.6f);
    const float normal = speed * std::clamp(gain, 0.f, 1.f) * k / (1.f + k * k);
    return {normal * k, normal + 0.65f * drift};
  }

  // The near wash and spacing adjustments belong to the stern.
  inline bool SternTrail(
    std::string_view id
  )
  {
    const auto slash = id.rfind('/');
    if (slash != std::string_view::npos)
      id.remove_prefix(slash + 1);
    return id.starts_with("water_move_trail_back_");
  }

  // A slow hull or a broad emitter puts consecutive puffs on top of one
  // another. Reserve the wide, early spray for well spaced puffs.
  inline float WashSpacing(
    float travel,
    float scale
  )
  {
    const float t = std::clamp((travel / std::max(0.5f, scale) - 0.12f) / 0.60f, 0.f, 1.f);
    return t * t * (3.f - 2.f * t);
  }
} // namespace moho::water
