// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// The draw order of strategic icons (moho/render/camera/StrategicIconOrder.h): a lower key is drawn first, under the
// icons after it.

#include "moho/render/camera/StrategicIconOrder.h"

#include <gtest/gtest.h>

#include <algorithm>
#include <cstdint>
#include <vector>

namespace
{
  struct SIcon
  {
    std::uint8_t priority = 0;
    bool isIdentified = true;
    std::int32_t entityId = 0;
  };

  /** Entity ids from the first icon drawn (bottom) to the last (top). */
  std::vector<std::int32_t> DrawOrder(
    std::vector<SIcon> icons
  )
  {
    std::ranges::sort(icons, {}, [](const SIcon& icon) {
      return moho::StrategicIconOrderKey(icon.priority, icon.isIdentified, icon.entityId);
    });
    std::vector<std::int32_t> ids;
    for (const SIcon& icon : icons) {
      ids.push_back(icon.entityId);
    }
    return ids;
  }

  TEST(
    StrategicIconOrder,
    PriorityZeroIsOnTop
  )
  {
    const std::vector<std::int32_t> expected{4, 1, 3, 2};
    EXPECT_EQ(
      DrawOrder({
        {.priority = 135, .entityId = 1},
        {.priority = 0, .entityId = 2},
        {.priority = 45, .entityId = 3},
        {.priority = 255, .entityId = 4},
      }),
      expected
    );
  }

  TEST(
    StrategicIconOrder,
    PriorityWinsOverEntityId
  )
  {
    EXPECT_LT(moho::StrategicIconOrderKey(136, true, 0x7FFFFFFF), moho::StrategicIconOrderKey(135, true, 0));
  }

  TEST(
    StrategicIconOrder,
    EqualPrioritiesGoByEntityIdWhateverTheInputOrder
  )
  {
    const std::vector<std::int32_t> expected{10, 11, 12, 0x00100001};
    std::vector<SIcon> icons;
    for (const std::int32_t id : expected) {
      icons.push_back({.priority = 135, .entityId = id});
    }
    do {
      EXPECT_EQ(DrawOrder(icons), expected);
    } while (std::ranges::next_permutation(icons, {}, &SIcon::entityId).found);
  }

  TEST(
    StrategicIconOrder,
    UnidentifiedContactsDoNotShowTheirPriority
  )
  {
    const std::vector<std::uint8_t> priorities{0, 45, 64, 65, 135, 254, 255};
    for (const std::uint8_t priority : priorities) {
      EXPECT_EQ(moho::StrategicIconOrderKey(priority, false, 7), moho::StrategicIconOrderKey(255, true, 7));
    }
  }
} // namespace
