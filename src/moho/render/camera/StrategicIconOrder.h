// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include <cstdint>
#include <limits>

namespace moho
{
  /**
   * Added in our engine implementation: where a unit's strategic icon goes in the draw order, lowest key first, so the
   * highest key ends up on top. Blueprint priority 0 is on top and 255 at the bottom; units with the same priority
   * go by entity id, so their icons never swap places.
   *
   * A contact the player hasn't identified counts as 255: its place among other blips must not give away what it is.
   */
  [[nodiscard]] constexpr std::uint64_t StrategicIconOrderKey(
    const std::uint8_t sortPriority,
    const bool isIdentified,
    const std::int32_t entityId
  ) noexcept
  {
    constexpr std::uint8_t kBottom = std::numeric_limits<std::uint8_t>::max();
    const std::uint8_t shownPriority = isIdentified ? sortPriority : kBottom;
    return (static_cast<std::uint64_t>(kBottom - shownPriority) << 32u) | static_cast<std::uint32_t>(entityId);
  }
} // namespace moho
