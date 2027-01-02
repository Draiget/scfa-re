// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <algorithm>
#include <array>
#include <vector>
#include <cmath>
#include <cstdint>
#include <cctype>
#include <string_view>

namespace moho::water
{
  /**
   * The SCM index buffer uses unsigned 16 bit vertex indices. Large experimental ships
   * can use the last few thousand indices too.
   */
  inline bool WaterlineMesh(
    std::uint32_t vertices,
    std::uint32_t indices
  )
  {
    return vertices >= 4U && vertices <= 65536U && indices >= 6U;
  }

  /**
   * A transverse cut through the two sides of the mesh. A single hull has only
   * one intersection on either side of the centre. A fork has a second pair
   * facing the channel. Shared triangle edges must not count as another side.
   */
  struct WaterlineCut
  {
    float inner[2]{1.e25f, 1.e25f};
    float outer[2]{};

    void Cross(
      float x
    )
    {
      const unsigned i = x > 0.f ? 1 : 0;
      inner[i] = std::min(inner[i], std::fabs(x));
      outer[i] = std::max(outer[i], std::fabs(x));
    }

    float Opening() const
    {
      const float channel = std::min(inner[0], inner[1]);
      const float span = std::max(outer[0], outer[1]);
      if (!(channel > 0.f && inner[0] < outer[0] - 0.012f * span && inner[1] < outer[1] - 0.012f * span)) {
        return 0.f;
      }
      return channel;
    }
  };

  /**
   * Transverse widths can bridge separate floats on a circular waterline.
   * Keep the outermost crossing on each of 32 rays while slicing the mesh.
   * The two words exchange places when the direction of travel reverses.
   */
  using RimProfile = std::array<std::uint32_t, 2>;
  struct RimCuts
  {
    float reach[32]{};

    void Cross(
      float a,
      float p,
      float b,
      float q
    )
    {
      struct Axis
      {
        float u, v;
      };
      static const auto axes = [] {
        std::array<Axis, 16> dirs{};
        for (unsigned i = 0; i < dirs.size(); ++i) {
          const float angle = static_cast<float>(i) * (3.14159265f / 16.f);
          dirs[i] = {std::cos(angle), std::sin(angle)};
        }
        return dirs;
      }();
      for (unsigned i = 0; i < axes.size(); ++i) {
        const auto [u, v] = axes[i];
        const float d = p * u - a * v, e = q * u - b * v;
        if ((d < 0.f) == (e < 0.f))
          continue;
        const float t = d / (d - e);
        const float r = (a + (b - a) * t) * u + (p + (q - p) * t) * v;
        auto& hit = reach[i + (r < 0.f ? 16 : 0)];
        hit = std::max(hit, std::fabs(r));
      }
    }

    RimProfile Profile(
      float radius
    ) const
    {
      // Require several separate groups of outer crossings. A solid
      // disc, a single notch or two stems keep the regular sections.
      unsigned spans = 0, occupied = 0;
      RimProfile words{};
      bool previous = reach[31] >= 0.88f * radius;
      for (unsigned i = 0; i < 32; ++i) {
        const bool hit = reach[i] >= 0.88f * radius;
        if (hit) {
          spans += !previous;
          ++occupied;
          // Zero is an opening. Codes 1..3 approximate 0.90, 0.94, 0.98 of the radius.
          const unsigned code = 1u + (reach[i] >= 0.92f * radius) + (reach[i] >= 0.96f * radius);
          words[i / 16] |= code << (2 * (i % 16));
        }
        previous = hit;
      }
      return spans >= 3 && occupied >= 16 ? words : RimProfile{};
    }
  };

  /**
   * Mesh rendering has no Lua MovementEffects table. Leave the conventional
   * FA front attachments to their own emitters, including asymmetric mounts.
   */
  inline bool FrontWakeBone(
    std::string_view name
  )
  {
    const auto has = [name](std::string_view word) {
      return std::search(name.begin(), name.end(), word.begin(), word.end(), [](unsigned char a, char b) {
        return std::tolower(a) == b;
      }) != name.end();
    };
    return has("wake") &&
      (has("front") || has("bow") ||
       (!has("back") && !has("rear") && !has("stern") && (has("wake_left") || has("wake_right"))));
  }

  struct WetStrip
  {
    float inner = 0.f, outer = 0.f;
    float flare = 0.f, closing = 0.f;
    float Width() const
    {
      return outer - inner;
    }
    /**
     * Both roots begin in the solid part of the section, even on a thin stem.
     */
    float Root(
      bool channel,
      float size
    ) const
    {
      const float inset = std::min(0.38f * Width(), 0.24f * size);
      return channel ? inner + inset : outer - inset;
    }
  };

  struct BowSection
  {
    WetStrip side[2]{};
    unsigned station = 0;
  };

  /**
   * Very broad bows can have separate blades or rails crossing the same
   * section. Pair actual intersections before picking a strip on each side.
   * Only run while building the mesh cache. A broken cut is skipped.
   */
  inline WetStrip BowStrip(
    const std::vector<float>& hits,
    float sign,
    float step,
    const WetStrip* previous = nullptr
  )
  {
    WetStrip best;
    if (hits.size() % 2 != 0)
      return best;
    float score = 0.f;
    for (std::size_t j = 0; j < hits.size(); j += 2) {
      const float a = sign * hits[j], b = sign * hits[j + 1];
      WetStrip strip{std::max(0.f, std::min(a, b)), std::max(a, b)};
      if (strip.Width() <= 0.f)
        continue;
      const float merit =
        previous ? std::min(step, strip.Width()) - 0.4f * std::abs(strip.outer - previous->outer) : strip.Width();
      if (merit > score) {
        score = merit;
        best = strip;
      }
    }
    return best;
  }

  using BowCuts = std::array<std::vector<float>, 5>;
  inline BowSection BowContact(
    const BowCuts& cuts,
    float step
  )
  {
    BowSection result;
    float width = 0.f;
    if (!(step > 0.f))
      return result;
    for (unsigned i = 0; i < 4; ++i) {
      BowSection pair{{BowStrip(cuts[i], -1.f, step), BowStrip(cuts[i], 1.f, step)}, i + 1};
      const float both = std::min(pair.side[0].Width(), pair.side[1].Width());
      if (both <= width)
        continue;
      width = both;
      result = pair;
      if (width >= step * 0.8f)
        break;
    }
    if (!result.station)
      return result;
    for (unsigned i = 0; i < 2; ++i) {
      auto& strip = result.side[i];
      const auto next = BowStrip(cuts[result.station], i ? 1.f : -1.f, step, &strip);
      if (next.Width() > 0.f) {
        strip.flare = (next.outer - strip.outer) / step;
        strip.closing = (strip.inner - next.inner) / step;
      }
    }
    return result;
  }

  /**
   * Only fill in missing mounts on broad or split bows.
   */
  inline bool NeedsFrontWake(
    bool mounted,
    bool fork,
    float beam,
    float length
  )
  {
    return !mounted && (fork || 2.f * beam >= 0.70f * length);
  }

  inline float FrontWakeScale(
    float length,
    float outer,
    float inner,
    bool inside
  )
  {
    const float width = std::min(3.2f, 0.17f + 0.072f * length + 0.32f * std::max(0.f, outer - inner));
    // The inner pair opens into a channel of finite width.
    return inside ? std::min(width * 0.56f, 0.48f * inner) : width;
  }

  /**
   * The effect clock is in game seconds. Never replay missed births after
   * a pause or when a hull comes back into view.
   */
  inline bool ReleaseBow(
    float& phase,
    float dt,
    float drive,
    float perTick
  )
  {
    if (!(dt > 0.f && drive > 0.015f && perTick > 0.f))
      return false;
    phase += dt * 10.f * std::min(perTick, 1.f) * std::min(1.f, 2.3f * drive);
    if (phase < 1.f)
      return false;
    phase -= std::floor(phase);
    return true;
  }

  /**
   * On a segmented rim it is the ends of the floats which sweep
   * through the water. A solid disc gets no such contribution.
   */
  inline float FloatSweep(
    float turn,
    float lead
  )
  {
    const float speed = turn * lead;
    return 0.82f * speed * speed / (speed * speed + 5.f);
  }

  /**
   * A float can cross a whole ripple between two ordinary releases.
   * Estimate the arc length from angular speed and the distance to the
   * bow. Limit the clock to one release per tick, fading at low speed.
   */
  inline float SweepRate(
    float perTick,
    float turn,
    float lead
  )
  {
    if (!(perTick > 0.f))
      return 0.f;
    const float travel = std::abs(turn * lead) * 0.1f;
    return std::min(1.f, std::max(perTick, travel / 0.53f));
  }

  /**
   * Leave successive ripples at the positions passed by the bow in
   * a turn. Fade out the extra straight-line drift as the bow swings.
   */
  inline float BowCarry(
    float yaw
  )
  {
    const float t = std::clamp(std::fabs(yaw), 0.f, 1.f);
    return 1.f - t * t * (3.f - 2.f * t);
  }

  /**
   * A long bow sweeps water sideways during a turn even if its centre
   * briefly stops. A spinning disc only moves tangentially at the rim.
   */
  inline float BowDrive(
    float axial,
    float speed2,
    float turn,
    float lead,
    float halfBeam,
    float length
  )
  {
    const float scale = 0.76f * std::min(length, 9.f);
    const float run = (axial * axial) / (speed2 + scale);
    const float sweep = turn * std::max(0.f, lead - halfBeam);
    const float sweep2 = sweep * sweep;
    return run + (1.f - run) * 0.62f * sweep2 / (sweep2 + scale);
  }

  /**
   * A walker or a tank stands on its model's origin, a ship reaches below it. Without this the feet of a unit that
   * wades ashore count as a broad or split bow.
   */
  inline bool HullFloats(
    bool mounted,
    float draught
  )
  {
    return mounted || draught > 0.07f;
  }

  /**
   * The lift at the bow follows a local waterline. Do not discard a circular
   * hull simply because its beam is close to its length.
   */
  inline bool WaterlineFits(
    float length,
    float halfBeam
  )
  {
    return length > 0.9f && length < 80.f && halfBeam > 0.09f && halfBeam < 0.66f * length;
  }
} // namespace moho::water
