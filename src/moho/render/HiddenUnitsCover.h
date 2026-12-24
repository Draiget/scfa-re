// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

// Added in our engine implementation (`ren_HiddenUnits`, HiddenUnits.h): whether the ground can hide any part of a
// unit from the eye. The pass draws every unit on screen once more and a triangle over the whole view, and most views
// have no unit behind a hill; this asks the height field first, on the processor, with a box in place of the unit.

#include <algorithm>
#include <cmath>

namespace moho
{
  /** A unit's box in the world. */
  struct HiddenUnitsBox
  {
    float lowX, lowY, lowZ;
    float highX, highY, highZ;
  };

  /**
   * False only when no pixel of the unit in `box`, seen from (`eyeX`, `eyeY`, `eyeZ`), can pass the shader's test: the
   * ground would have to cover a point of the unit that stands on or above its own ground, at least `bias` nearer to
   * the eye than that point.
   *
   * `ground` gives the lowest and the highest height of a rectangle of the map: Lowest(x0, z0, x1, z1), Highest(...).
   * Every line of sight from the box is in the box shrinking towards the eye, so the highest ground under a stretch of
   * that way is compared with the lowest line of sight there, and a stretch that fails is looked at in halves.
   */
  template <typename Ground>
  [[nodiscard]] bool MayBeBehindGround(
    const HiddenUnitsBox& box,
    const float eyeX,
    const float eyeY,
    const float eyeZ,
    const float bias,
    const Ground& ground
  )
  {
    constexpr int kHalvings = 4;

    const float reachX = std::max(std::abs(eyeX - box.lowX), std::abs(eyeX - box.highX));
    const float reachY = std::max(std::abs(eyeY - box.lowY), std::abs(eyeY - box.highY));
    const float reachZ = std::max(std::abs(eyeZ - box.lowZ), std::abs(eyeZ - box.highZ));
    const float farthest = std::sqrt(reachX * reachX + reachY * reachY + reachZ * reachZ);

    // The lowest point that counts: the shader leaves out what is under its own ground by more than this.
    const float buried = 0.05f + farthest * 0.001f;
    const float low = std::max(box.lowY, ground.Lowest(box.lowX, box.lowZ, box.highX, box.highZ) - buried);
    if (!(eyeY > low) || !(farthest > 0.0f)) {
      return true; // an eye below the unit, or numbers that are none
    }
    const auto sight = [&](const float way) {
      return low + way * (eyeY - low);
    };
    const auto highest = [&](const float from, const float to) {
      const auto towards = [](const float point, const float eye, const float way) {
        return point + way * (eye - point);
      };
      return ground.Highest(
        std::min(towards(box.lowX, eyeX, from), towards(box.lowX, eyeX, to)),
        std::min(towards(box.lowZ, eyeZ, from), towards(box.lowZ, eyeZ, to)),
        std::max(towards(box.highX, eyeX, from), towards(box.highX, eyeX, to)),
        std::max(towards(box.highZ, eyeZ, from), towards(box.highZ, eyeZ, to))
      );
    };
    // From the first place that is `bias` nearer to the eye, to where the line of sight is above the whole map.
    const float first = std::max(bias, 0.0f) / farthest;
    const float last = std::min((ground.Top() - low) / (eyeY - low), 1.0f);
    const auto clear = [&](const auto& self, const float from, const float to, const int halvings) -> bool {
      if (highest(from, to) <= sight(from)) {
        return true;
      }
      const float middle = 0.5f * (from + to);
      return halvings > 0 && self(self, from, middle, halvings - 1) && self(self, middle, to, halvings - 1);
    };
    return last > first && !clear(clear, first, last, kHalvings);
  }
} // namespace moho
