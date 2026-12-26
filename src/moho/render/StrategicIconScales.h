// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Added in our engine implementation: the size that a UI mod gives single strategic icons, by the icons' paths, so that
// no texture is held and an icon that loads later gets its size too.
#ifndef MOHO_RENDER_STRATEGICICONSCALES_H
#define MOHO_RENDER_STRATEGICICONSCALES_H

#include <cstdint>
#include <functional>
#include <map>
#include <span>
#include <string>
#include <string_view>
#include <utility>

namespace moho
{
  class StrategicIconScales
  {
  public:
    /**
     * Replaces all sizes. Each icon is "/mods/<folder>/custom-strategic-icons/<icon>", without the state ("_rest.dds"
     * and the like), with its size in percent, 25 to 400. False, and nothing changes, when one is something else.
     */
    bool Set(std::span<const std::pair<std::string, float>> percents);

    /** The factor for the texture of that file: 1 for all but the icons that were given a size. */
    [[nodiscard]] float Of(std::string_view textureFile) const;

    [[nodiscard]] bool Empty() const
    {
      return mFactors.empty();
    }

    /** Another number after each Set that was taken. */
    [[nodiscard]] std::uint64_t Revision() const
    {
      return mRevision;
    }

  private:
    std::map<std::string, float, std::less<>> mFactors; ///< By path in lower case, without the state.
    std::uint64_t mRevision = 0;
  };
} // namespace moho

#endif // MOHO_RENDER_STRATEGICICONSCALES_H
