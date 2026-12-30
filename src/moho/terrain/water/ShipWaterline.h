// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cctype>
#include <string_view>

namespace moho::water
{
  // The SCM index buffer uses unsigned 16 bit vertex indices. Large experimental ships
  // can use the last few thousand indices too.
  inline bool WaterlineMesh(
    std::uint32_t vertices,
    std::uint32_t indices
  )
  {
    return vertices >= 4U && vertices <= 65536U && indices >= 6U;
  }

  // A transverse cut through the two sides of the mesh. A single hull has only
  // one intersection on either side of the centre. A fork has a second pair
  // facing the channel. Shared triangle edges must not count as another side.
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

  // Mesh rendering has no Lua MovementEffects table. Leave the conventional
  // FA front attachments to their own emitters, including asymmetric mounts.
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

  // Only fill in missing mounts on broad or split bows. The attachment is
  // the second measured section, just behind the tip, fixed in hull space.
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

  // The effect clock is in game seconds. Never replay missed births after
  // a pause or when a hull comes back into view.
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

  // A long bow sweeps water sideways during a turn even if its centre
  // briefly stops. A spinning disc only moves tangentially at the rim.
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

  // The lift at the bow follows a local waterline. Do not discard a circular
  // hull simply because its beam is close to its length.
  inline bool WaterlineFits(
    float length,
    float halfBeam
  )
  {
    return length > 0.9f && length < 80.f && halfBeam > 0.09f && halfBeam < 0.66f * length;
  }
} // namespace moho::water
