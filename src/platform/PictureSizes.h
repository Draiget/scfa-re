// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include <algorithm>
#include <cmath>
#include <functional>
#include <utility>
#include <vector>

#include "platform/Window.h"

namespace platform::window
{
  /**
   * @brief The rate in the key of a picture size (`1920,1080,60`), which the display's own does not have to match.
   *
   * A key is saved with the profile, so it stays the same when the display gets another rate. 60 is what the game's own
   * default has.
   */
  inline constexpr int kPictureSizeRate = 60;

  /**
   * @brief The sizes to choose the 3D picture from where the game leaves the display's mode alone (ChangesDisplayMode).
   * @param modes The display's modes.
   * @param chosen The size the profile holds, with its rate, or none (0, 0). It is listed under its own key, also when
   * the display has no such mode: the options show a choice only when its key is in the list.
   * @return Each size once, in pixels, widest first, then highest, the others at kPictureSizeRate.
   */
  [[nodiscard]] inline std::vector<DisplayMode> PictureSizes(
    const std::vector<DisplayMode>& modes,
    const DisplayMode& chosen
  )
  {
    std::vector<DisplayMode> sizes;
    if (chosen.width > 0 && chosen.height > 0) {
      sizes.push_back(DisplayMode{chosen.width, chosen.height, chosen.refreshHz});
    }
    for (const DisplayMode& mode : modes) {
      const int width = static_cast<int>(std::lround(static_cast<float>(mode.width) * mode.pixelsPerUnit));
      const int height = static_cast<int>(std::lround(static_cast<float>(mode.height) * mode.pixelsPerUnit));
      const bool listed = std::any_of(sizes.begin(), sizes.end(), [&](const DisplayMode& size) {
        return size.width == width && size.height == height;
      });
      if (!listed) {
        sizes.push_back(DisplayMode{width, height, kPictureSizeRate});
      }
    }
    std::ranges::stable_sort(sizes, std::ranges::greater{}, [](const DisplayMode& size) {
      return std::pair(size.width, size.height);
    });
    return sizes;
  }
} // namespace platform::window
