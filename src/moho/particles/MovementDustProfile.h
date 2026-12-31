// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <algorithm>
#include <array>
#include <cstdint>
#include <iterator>
#include <span>
#include <string>
#include <string_view>

namespace moho::movementdust
{
  /**
   * Both the merged run and the skipped indices are in original beat order.
   * Walk just this run, even when more than one resource path resolved to its bucket.
   */
  inline void KeepPackedParticles(
    std::span<const std::uint32_t> order,
    std::span<const std::uint32_t> skip,
    auto&& keep
  )
  {
    auto next = skip.begin();
    for (std::size_t i = 0; i < order.size(); ++i) {
      if (next != skip.end() && order[i] == *next)
        ++next;
      else
        keep(i);
    }
  }

  /**
   * A frame may need all ordinary buffers for guns and impacts. Beyond
   * the reserve taper the intake, nearest units first, before running dry.
   * Each material / icon-distance bin can leave one partially filled tail.
   */
  constexpr std::size_t kLanes = 32;
  constexpr std::size_t kSlots = 200;
  constexpr int Budget(
    std::size_t freeBuffers,
    std::size_t capacity,
    std::size_t held
  )
  {
    const auto reserve = capacity / 16;
    const auto cap = std::min<std::size_t>(2048, capacity / 4);
    if (freeBuffers <= reserve + kLanes || held + kLanes >= cap)
      return 0;
    const auto room = std::min(freeBuffers - reserve - kLanes, cap - held - kLanes);
    // Packed feet can all lift on the same beat. With the full dust allowance and half the world pool free,
    // let a beat use a third of the remaining dust room. Keep the same reserve and world limit.
    const std::size_t beats = cap == 2048 && freeBuffers >= capacity / 2 ? 3 : 6;
    return static_cast<int>(
      std::min({64 * kSlots, room * kSlots / beats, (freeBuffers - reserve - kLanes) * kSlots / 32})
    );
  }

  constexpr bool StartOver(
    int elapsed,
    float travelledSquared,
    float cruise
  )
  {
    if (elapsed < 1 || elapsed > 10)
      return true;
    const float reach = .16f + .18f * cruise * elapsed;
    return travelledSquared > reach * reach;
  }

  /**
   * On a slow frame keep the fraction owed to low-rate contacts but
   * neither draw a line across the missed poses nor pay back the gap.
   */
  constexpr int ContactTicks(
    int elapsed
  )
  {
    return elapsed > 3 ? 1 : elapsed;
  }

  constexpr bool ContinuesTravel(
    float x,
    float z,
    float lastX,
    float lastZ
  )
  {
    return x * x + z * z > .000001f && lastX * lastX + lastZ * lastZ > .000001f && x * lastX + z * lastZ > 0.f;
  }

  /**
   * A named footfall is already at the ground. On a plain articulated
   * leg take its last link, without adding the knee, hip or toes as feet.
   */
  constexpr int ContactRank(
    std::string_view name
  )
  {
    const auto has = [&](std::string_view s) {
      return name.find(s) != name.npos;
    };
    if (has("toe") || has("turret") || has("weapon"))
      return 0;
    if (has("footfall") || has("footcontact"))
      return 6;
    if (has("foot") && !has("footprint"))
      return 5;
    if (has("ankle"))
      return 4;
    if (has("leg_") || has("leg0") || has("walk0") || has("shin"))
      return 3;
    return has("kickup") ? 2 : has("exhaust") ? 1 : 0;
  }

  /**
   * Visit each link at most once per descendant when caching a new rig.
   * A bad parent index or a loop must not take the renderer with it.
   */
  inline void DropUpperLinks(
    std::span<int> ranks,
    auto&& parentOf
  )
  {
    for (std::size_t i = 1; i < ranks.size(); ++i) {
      if (ranks[i] < 3)
        continue;
      auto p = parentOf(i);
      for (std::size_t n = 0; n < ranks.size() && p > 0 && static_cast<std::size_t>(p) < ranks.size(); ++n) {
        if (ranks[p] > ranks[i])
          break;
        if (ranks[p] >= 3)
          ranks[p] = 0;
        p = parentOf(static_cast<std::size_t>(p));
      }
    }
  }

  constexpr bool FinishingStep(
    float motion
  )
  {
    return motion >= .012f;
  }

  constexpr int StrideTicks(
    int remaining,
    int elapsed,
    bool walking,
    float stepSquared
  )
  {
    if (!walking)
      return 0;
    return stepSquared > .000001f ? 9 : std::max(0, remaining - elapsed);
  }

  /**
   * Whether a unit travels: by its own state, or for another army's, which may not show one, by the steps drawn. A
   * walker's hull holds still in part of each stride, so a stride that has begun counts too.
   */
  constexpr bool Travels(
    bool stateSaysSo,
    bool otherArmy,
    bool observed,
    int stride
  )
  {
    return stateSaysSo || (otherArmy && (observed || stride > 0));
  }

  constexpr bool AtIcons(
    float zoom,
    float meshFade,
    float maximumFade
  )
  {
    return zoom >= std::min(meshFade, maximumFade);
  }

  enum Kind
  {
    Cloud,
    Core,
    Fine,
    Front
  };
  struct Outlet
  {
    const char* bone;
    float radius;
    float x = 0, y = 0, z = 0;
    Kind kind = Cloud;
  };
  struct Timing
  {
    float ticks = 0, mix = 0, frequency = 0, floor = 0, limit = 0, stride = 0, overlap = 0;
  };
  struct Layout
  {
    std::string_view mesh;
    float scale, speed, width, length, height;
    unsigned first, count;
    Timing timing;
    bool walking = false;
  };

#include "moho/particles/MovementDustLayouts.inl"

  struct Soil
  {
    int code, row;
    float duration, spread, frequency, material, rise;
    float begin, beginSpread, end, endSpread, velocity, velocitySpread, resistance, spin;
    bool soft;
  };

#include "moho/particles/MovementDustColours.inl"

  constexpr int kMaxContacts = 12;
  inline const Layout* Tune(
    std::string_view name
  )
  {
    name.remove_prefix(name.find_last_of('/') + 1U);
    std::string normalized(name);
    for (char& ch : normalized)
      if (ch >= 'A' && ch <= 'Z')
        ch = static_cast<char>(ch - 'A' + 'a');
    name = normalized;
    if (name.ends_with(".bp"))
      name.remove_suffix(3);
    if (name.ends_with("_mesh"))
      name.remove_suffix(5);
    const auto* hit =
      std::lower_bound(std::begin(kLayouts), std::end(kLayouts), name, [](const Layout& a, std::string_view b) {
      return a.mesh < b;
    });
    return hit != std::end(kLayouts) && hit->mesh == name ? hit : nullptr;
  }

  struct Parameters
  {
    float rate, life, spread;
  };

  inline Parameters Adjust(
    const Soil& soil,
    const Timing& t,
    Kind kind
  )
  {
    const float rate = soil.frequency * (kind == Fine ? .75f : 1.f);
    if (t.ticks <= 0.f)
      return {rate, soil.duration, soil.duration * soil.spread};
    const float target = std::min(t.ticks * soil.material, soil.duration * 1.48f);
    float life = soil.duration + (target - soil.duration) * t.mix;
    const float wanted = std::clamp(
      rate * t.frequency,
      std::min(t.floor, rate * 3.8f),
      std::max(std::min(t.floor, rate * 3.8f), std::max(rate, t.limit))
    );
    float adjusted =
      std::min(rate + (std::min(wanted, std::max(rate, t.limit)) - rate) * t.mix, rate * soil.duration / life);
    if (t.stride > 0) {
      life *= t.stride;
      adjusted /= t.stride;
    } else if (t.overlap > 0) {
      adjusted *= t.overlap;
    }
    return {adjusted, life, life * (soil.spread + (std::min(.44f, soil.spread) - soil.spread) * t.mix)};
  }

  inline const Soil& ForTerrain(
    int code
  )
  {
    switch (code) {
    case 6:
    case 154:
      code = 5;
      break;
    case 158:
    case 159:
      code = 81;
      break;
    default:
      break;
    }
    static const auto lookup = [] {
      std::array<const Soil*, 407> soils{};
      soils.fill(kSoil);
      for (const auto& soil : kSoil)
        if (soil.code >= 0 && soil.code < 407)
          soils[soil.code] = &soil;
      return soils;
    }();
    return code >= 0 && code < static_cast<int>(lookup.size()) ? *lookup[code] : kSoil[0];
  }
} // namespace moho::movementdust
