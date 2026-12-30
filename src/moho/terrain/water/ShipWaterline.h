// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>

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
