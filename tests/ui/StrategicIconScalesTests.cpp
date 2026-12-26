// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// The sizes that a UI mod gives single strategic icons (moho/render/StrategicIconScales.h).

#include <limits>
#include <string>
#include <utility>
#include <vector>

#include <gtest/gtest.h>

#include "moho/render/StrategicIconScales.h"

namespace
{
  using Percents = std::vector<std::pair<std::string, float>>;
} // namespace

TEST(
  StrategicIconScales,
  AnyModsIconKeepsItsSizeInEveryStateAndUnderBothPaths
)
{
  moho::StrategicIconScales scales;
  ASSERT_TRUE(scales.Set(
    Percents{
      {"/mods/Some-Icons/custom-strategic-icons/icon_Fighter1_directfire", 150.0f},
      {"/mods/other/custom-strategic-icons/large/icon_land", 50.0f},
    }
  ));
  for (const char* const state : {"_rest.dds", "_over.dds", "_selected.dds", "_selectedover.dds"}) {
    SCOPED_TRACE(state);
    const std::string mounted = "/textures/ui/common/game/strategicicons/";
    EXPECT_EQ(scales.Of("/mods/Some-Icons/custom-strategic-icons/icon_fighter1_directfire" + std::string(state)), 1.5f);
    EXPECT_EQ(scales.Of(mounted + "some-icons/icon_fighter1_directfire" + state), 1.5f);
    EXPECT_EQ(scales.Of(mounted + "other/large/icon_land" + state), 0.5f);
    EXPECT_EQ(scales.Of(mounted + "icon_fighter1_directfire" + state), 1.0f) << "the game's own icon";
    EXPECT_EQ(scales.Of(mounted + "other/icon_fighter1_directfire" + state), 1.0f) << "another mod's icon";
  }
  EXPECT_EQ(scales.Of("/textures/ui/common/game/strategicicons/other/large/icon_land.dds"), 1.0f) << "no state";
}

TEST(
  StrategicIconScales,
  OneWrongEntryChangesNothing
)
{
  moho::StrategicIconScales scales;
  const std::string icon = "/mods/a/custom-strategic-icons/icon_land";
  ASSERT_TRUE(scales.Set(Percents{{icon, 200.0f}}));
  const std::uint64_t revision = scales.Revision();
  const Percents wrong = {
    {icon, 24.0f},
    {icon, 401.0f},
    {icon, std::numeric_limits<float>::quiet_NaN()},
    {"", 100.0f},
    {"/mods/", 100.0f},
    {"/mods/a", 100.0f},
    {"/mods//custom-strategic-icons/icon_land", 100.0f},
    {"/mods/a/custom-strategic-icons/", 100.0f},
    {"/mods/a/textures/icon_land", 100.0f},
    {"/mods/a/custom-strategic-icons/../../b/icon_land", 100.0f},
    {"/textures/ui/common/game/strategicicons/icon_land", 100.0f},
  };
  for (const auto& entry : wrong) {
    EXPECT_FALSE(scales.Set(Percents{{icon, 100.0f}, entry})) << entry.first << " " << entry.second;
  }
  EXPECT_EQ(scales.Revision(), revision);
  EXPECT_EQ(scales.Of(icon + "_rest.dds"), 2.0f);
}

TEST(
  StrategicIconScales,
  ANewSetTakesThePlaceOfTheOldOne
)
{
  moho::StrategicIconScales scales;
  const std::string icon = "/mods/a/custom-strategic-icons/icon_land";
  ASSERT_TRUE(scales.Set(Percents{{icon, 200.0f}}));
  const std::uint64_t revision = scales.Revision();
  ASSERT_TRUE(scales.Set(Percents{}));
  EXPECT_NE(scales.Revision(), revision);
  EXPECT_TRUE(scales.Empty());
  EXPECT_EQ(scales.Of(icon + "_rest.dds"), 1.0f);
}
