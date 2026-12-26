// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Added in our engine implementation (see StrategicIconScales.h).

#include "moho/render/StrategicIconScales.h"

#include <algorithm>
#include <cmath>

namespace moho
{
  namespace
  {
    std::string LowerCase(
      const std::string_view text
    )
    {
      std::string lower(text);
      std::ranges::transform(lower, lower.begin(), [](const char c) {
        return c >= 'A' && c <= 'Z' ? static_cast<char>(c - 'A' + 'a') : c;
      });
      return lower;
    }
  } // namespace

  bool StrategicIconScales::Set(
    const std::span<const std::pair<std::string, float>> percents
  )
  {
    constexpr std::string_view kMods = "/mods/";
    constexpr std::string_view kIcons = "/custom-strategic-icons/";

    decltype(mFactors) factors;
    for (const auto& [icon, percent] : percents) {
      const std::string path = LowerCase(icon);
      const std::size_t folderEnd = path.find('/', kMods.size());
      if (
        !(percent >= 25.0f && percent <= 400.0f) || !path.starts_with(kMods) || folderEnd == std::string::npos ||
        folderEnd == kMods.size() || !std::string_view(path).substr(folderEnd).starts_with(kIcons) ||
        path.size() == folderEnd + kIcons.size() || path.find("..") != std::string::npos
      ) {
        return false;
      }
      // FAF mounts each mod's icons under the second path, which the units' blueprints name; previews use the first.
      factors
        ["/textures/ui/common/game/strategicicons/" + path.substr(kMods.size(), folderEnd - kMods.size() + 1) +
         path.substr(folderEnd + kIcons.size())] = percent / 100.0f;
      factors[path] = percent / 100.0f;
    }
    mFactors = std::move(factors);
    ++mRevision;
    return true;
  }

  float StrategicIconScales::Of(
    const std::string_view textureFile
  ) const
  {
    if (mFactors.empty()) {
      return 1.0f;
    }
    std::string path = LowerCase(textureFile);
    for (const std::string_view state : {"_selectedover.dds", "_selected.dds", "_over.dds", "_rest.dds"}) {
      if (path.ends_with(state)) {
        path.resize(path.size() - state.size());
        const auto found = mFactors.find(path);
        return found == mFactors.end() ? 1.0f : found->second;
      }
    }
    return 1.0f;
  }
} // namespace moho
