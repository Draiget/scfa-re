// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <algorithm>
#include <string_view>

namespace moho::water
{
  // This treatment belongs to the stern. In particular water_move_wake_front_l/r
  // must keep the size and lifetime chosen by the ship's blueprint.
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
