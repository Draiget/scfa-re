// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
// Added in our engine implementation: which units keep their bars with `ui_LifebarOnlyDamaged` (moho/ui/UnitBars.h).

#include <gtest/gtest.h>

#include "moho/ui/UnitBars.h"

namespace
{
  using moho::UnitBarsTellSomething;

  constexpr float kNoShield = 0.0f;
  constexpr float kNoFuelTank = -1.0f;
  constexpr float kIdle = 0.0f;

  TEST(
    UnitBars,
    AnUnharmedUnitHasNothingToTell
  )
  {
    EXPECT_FALSE(UnitBarsTellSomething(1.0f, kNoShield, kNoFuelTank, kIdle));
    EXPECT_FALSE(UnitBarsTellSomething(1.0f, 1.0f, kNoFuelTank, kIdle));
    // Aircraft: a full tank, and one in use.
    EXPECT_FALSE(UnitBarsTellSomething(1.0f, kNoShield, 1.0f, kIdle));
    EXPECT_FALSE(UnitBarsTellSomething(1.0f, kNoShield, 0.2f, kIdle));
  }

  TEST(
    UnitBars,
    DamageToTheUnitOrItsShieldShows
  )
  {
    EXPECT_TRUE(UnitBarsTellSomething(0.999f, kNoShield, kNoFuelTank, kIdle));
    EXPECT_TRUE(UnitBarsTellSomething(0.0f, kNoShield, kNoFuelTank, kIdle));
    EXPECT_TRUE(UnitBarsTellSomething(1.0f, 0.999f, kNoFuelTank, kIdle));
  }

  TEST(
    UnitBars,
    WorkAndLowFuelShowOnAnUnharmedUnit
  )
  {
    EXPECT_TRUE(UnitBarsTellSomething(1.0f, kNoShield, kNoFuelTank, 0.01f));
    EXPECT_TRUE(UnitBarsTellSomething(1.0f, 1.0f, kNoFuelTank, 0.01f));
    EXPECT_TRUE(UnitBarsTellSomething(1.0f, kNoShield, 0.19f, kIdle));
    EXPECT_TRUE(UnitBarsTellSomething(1.0f, kNoShield, 0.0f, kIdle));
  }
} // namespace
