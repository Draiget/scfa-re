// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
// Issue #795: the route a server-mode client guesses for its own unit when the player orders it (src/remote/client/
// PredictRoute.h): straight when nothing stands in the way, round a wall, to the nearest cell when the point is shut
// in, nothing when the unit is, and a footprint too wide for a gap goes round.

#include <array>
#include <cmath>
#include <cstdint>
#include <vector>

#include <gtest/gtest.h>

#include "remote/client/PredictRoute.h"

namespace
{
  using scfa::remote::client::CellPassable;
  using scfa::remote::client::ERouteResult;
  using scfa::remote::client::PlanRoute;
  using scfa::remote::client::SRouteRequest;

  /** A wall of blocked cells at x = 5 for z in [-10, 10]; every other cell is free. */
  [[nodiscard]] bool OpenButWall(
    const std::int32_t x,
    const std::int32_t z
  )
  {
    return !(x == 5 && z >= -10 && z <= 10);
  }

  /** Whether the straight line from a to b keeps off the wall, sampled finely (a unit's centre, half a cell wide). */
  [[nodiscard]] bool MissesWall(
    const std::array<float, 2>& a,
    const std::array<float, 2>& b
  )
  {
    for (int step = 0; step <= 400; ++step) {
      const float t = static_cast<float>(step) / 400.0f;
      const float x = a[0] + (b[0] - a[0]) * t;
      const float z = a[1] + (b[1] - a[1]) * t;
      if (x > 5.0f && x < 6.0f && z > -10.0f && z < 11.0f) {
        return false;
      }
    }
    return true;
  }

  [[nodiscard]] SRouteRequest From(
    const float fromX,
    const float fromZ,
    const float toX,
    const float toZ
  )
  {
    SRouteRequest request;
    request.fromX = fromX;
    request.fromZ = fromZ;
    request.toX = toX;
    request.toZ = toZ;
    return request;
  }
} // namespace

TEST(
  PredictRoute,
  NothingInTheWayIsStraight
)
{
  std::vector<std::array<float, 2>> corners{{1.0f, 1.0f}};
  EXPECT_EQ(PlanRoute(From(0.5f, 0.5f, 3.5f, 20.5f), OpenButWall, corners), ERouteResult::Straight);
  EXPECT_TRUE(corners.empty());
}

TEST(
  PredictRoute,
  GoesRoundAWall
)
{
  std::vector<std::array<float, 2>> corners;
  ASSERT_EQ(PlanRoute(From(0.5f, 0.5f, 10.5f, 0.5f), OpenButWall, corners), ERouteResult::Found);
  ASSERT_GE(corners.size(), 2u);
  EXPECT_LE(corners.size(), scfa::remote::client::kMostGuessedCorners);
  EXPECT_FLOAT_EQ(corners.back()[0], 10.5f); // the order's own point last
  EXPECT_FLOAT_EQ(corners.back()[1], 0.5f);
  std::array<float, 2> from{0.5f, 0.5f};
  for (const std::array<float, 2>& corner : corners) {
    EXPECT_TRUE(MissesWall(from, corner))
      << "(" << from[0] << ", " << from[1] << ") to (" << corner[0] << ", " << corner[1] << ")";
    from = corner;
  }
  // Round one end of the wall, not a long way about.
  float length = 0.0f;
  from = {0.5f, 0.5f};
  for (const std::array<float, 2>& corner : corners) {
    length += std::hypot(corner[0] - from[0], corner[1] - from[1]);
    from = corner;
  }
  EXPECT_LT(length, 30.0f);
}

TEST(
  PredictRoute,
  APointShutInGetsTheNearestCell
)
{
  // The point stands inside a closed ring of blocked cells, on ground 51 cells across (the search covers it all before
  // its budget runs out): the route ends at the ring's outside.
  const CellPassable ring = [](const std::int32_t x, const std::int32_t z) {
    const bool onRing = std::max(std::abs(x - 20), std::abs(z)) == 3;
    return !onRing && std::abs(x - 10) <= 25 && std::abs(z) <= 25;
  };
  std::vector<std::array<float, 2>> corners;
  ASSERT_EQ(PlanRoute(From(0.5f, 0.5f, 20.5f, 0.5f), ring, corners), ERouteResult::Nearest);
  ASSERT_FALSE(corners.empty());
  EXPECT_LT(std::abs(corners.back()[0] - 20.5f), 5.0f);
}

TEST(
  PredictRoute,
  AUnitShutInGetsNothing
)
{
  const CellPassable shut = [](const std::int32_t x, const std::int32_t z) {
    return x == 0 && z == 0; // only its own cell
  };
  std::vector<std::array<float, 2>> corners;
  EXPECT_EQ(PlanRoute(From(0.5f, 0.5f, 10.5f, 0.5f), shut, corners), ERouteResult::None);
  EXPECT_TRUE(corners.empty());
}

TEST(
  PredictRoute,
  AWideFootprintGoesRoundAGapANarrowOneTakes
)
{
  // A wall at x = 5 from z = -20 to 20 with a one-cell gap at z = 0. A footprint's cells are its origin's and the next
  // ones along, so a 2x2 one fits the gap only if both of its rows do: it can't, and goes round the wall's end.
  const auto wallFor = [](const std::int32_t size) {
    return CellPassable([size](const std::int32_t x, const std::int32_t z) {
      for (std::int32_t cz = z; cz < z + size; ++cz) {
        for (std::int32_t cx = x; cx < x + size; ++cx) {
          if (cx == 5 && cz >= -20 && cz <= 20 && cz != 0) {
            return false;
          }
        }
      }
      return true;
    });
  };
  std::vector<std::array<float, 2>> narrow;
  SRouteRequest one = From(0.5f, 0.5f, 10.5f, 0.5f);
  EXPECT_EQ(PlanRoute(one, wallFor(1), narrow), ERouteResult::Straight); // through the gap in a line

  std::vector<std::array<float, 2>> wide;
  SRouteRequest two = From(1.0f, 1.0f, 11.0f, 1.0f);
  two.sizeX = 2;
  two.sizeZ = 2;
  ASSERT_EQ(PlanRoute(two, wallFor(2), wide), ERouteResult::Found);
  bool roundTheEnd = false;
  for (const std::array<float, 2>& corner : wide) {
    roundTheEnd = roundTheEnd || std::abs(corner[1]) > 19.0f;
  }
  EXPECT_TRUE(roundTheEnd);
}

TEST(
  PredictRoute,
  ASearchThatRunsOutGoesOnForThePoint
)
{
  // A wall 600 cells long between the unit and a point 300 cells off: the search runs out before it gets round, and
  // the route ends at the order's point instead of stopping at the nearest cell it reached.
  const CellPassable longWall = [](const std::int32_t x, const std::int32_t z) {
    return !(x == 5 && z >= -300 && z <= 300);
  };
  std::vector<std::array<float, 2>> corners;
  ASSERT_EQ(PlanRoute(From(0.5f, 0.5f, 300.5f, 0.5f), longWall, corners), ERouteResult::Partial);
  ASSERT_FALSE(corners.empty());
  EXPECT_FLOAT_EQ(corners.back()[0], 300.5f);
  EXPECT_FLOAT_EQ(corners.back()[1], 0.5f);
}
