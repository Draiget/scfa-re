// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// ShieldRippleMath (src/moho/render/ShieldRippleMath.h): where a wave on a shield dome enters a dome that overlaps it
// (ren_ShieldRipples), and how far it has run by then.

#include <cmath>
#include <gtest/gtest.h>

#include "moho/render/ShieldRippleMath.h"

namespace
{
  using moho::shieldripple::Arc;
  using moho::shieldripple::Ball;
  using moho::shieldripple::Entry;
  using moho::shieldripple::Overlap;

  constexpr float kPi = 3.14159265f;

  // How far the point `direction` * radius from `ball`'s middle is from `other`'s surface.
  float OffSurface(
    const Ball& ball,
    const float (&direction)[3],
    const Ball& other
  )
  {
    float apart = 0.0f;
    for (int i = 0; i < 3; ++i) {
      const float d = ball.center[i] + direction[i] * ball.radius - other.center[i];
      apart += d * d;
    }
    return std::fabs(std::sqrt(apart) - other.radius);
  }

  TEST(
    ShieldRippleMath,
    OverlapIsTheGamesTest
  )
  {
    const Ball a{{0.0f, 0.0f, 0.0f}, 10.0f};
    EXPECT_TRUE(Overlap(a, Ball{{15.0f, 0.0f, 0.0f}, 6.0f}));
    EXPECT_FALSE(Overlap(a, Ball{{16.0f, 0.0f, 0.0f}, 6.0f})); // touching is not overlapping
    EXPECT_TRUE(Overlap(a, Ball{{1.0f, 0.0f, 0.0f}, 2.0f}));   // one inside the other
  }

  TEST(
    ShieldRippleMath,
    ArcIsTheWayAlongTheSurface
  )
  {
    const float up[3] = {0.0f, 1.0f, 0.0f};
    const float east[3] = {1.0f, 0.0f, 0.0f};
    const float down[3] = {0.0f, -1.0f, 0.0f};
    EXPECT_NEAR(Arc(up, east, 10.0f), 5.0f * kPi, 1.0e-3f);
    EXPECT_NEAR(Arc(up, down, 10.0f), 10.0f * kPi, 1.0e-3f);
    EXPECT_NEAR(Arc(up, up, 10.0f), 0.0f, 1.0e-3f);
  }

  // The wave enters the other dome on the circle both surfaces share, on the hit's side, and the delay is the way
  // the wave runs on the dome that was hit.
  TEST(
    ShieldRippleMath,
    EntryLiesOnBothDomesNearestTheHit
  )
  {
    const Ball source{{0.0f, 0.0f, 0.0f}, 10.0f};
    const Ball other{{12.0f, 0.0f, 0.0f}, 8.0f};
    const float hit[3] = {0.0f, 1.0f, 0.0f};
    float entry[3] = {};
    float run = 0.0f;
    ASSERT_TRUE(Entry(source, hit, other, entry, run));
    // the same point seen from the source's middle
    float onSource[3];
    for (int i = 0; i < 3; ++i) {
      onSource[i] = (other.center[i] + entry[i] * other.radius - source.center[i]) / source.radius;
    }
    EXPECT_NEAR(OffSurface(other, entry, source), 0.0f, 1.0e-3f);
    EXPECT_NEAR(std::sqrt(moho::shieldripple::Dot(onSource, onSource)), 1.0f, 1.0e-4f);
    // the circle lies 7.5 from the source's middle and is 6.614 across; a hit on top enters at the circle's top
    EXPECT_NEAR(onSource[0] * source.radius, 7.5f, 1.0e-3f);
    EXPECT_NEAR(onSource[1] * source.radius, std::sqrt(100.0f - 56.25f), 1.0e-3f);
    EXPECT_NEAR(onSource[2], 0.0f, 1.0e-4f);
    EXPECT_NEAR(run, Arc(hit, onSource, source.radius), 1.0e-3f);
    EXPECT_GT(run, 0.0f);
    EXPECT_LT(run, source.radius * kPi);

    // a hit on the far side still enters on its own side of the circle, after a longer run
    const float far[3] = {-0.8f, 0.0f, 0.6f};
    float farEntry[3] = {};
    float farRun = 0.0f;
    ASSERT_TRUE(Entry(source, far, other, farEntry, farRun));
    EXPECT_GT(farEntry[2] * other.radius, 0.0f);
    EXPECT_GT(farRun, run);
  }

  TEST(
    ShieldRippleMath,
    AHitOnTheLineThroughBothMiddlesEntersAtTheTop
  )
  {
    const Ball source{{0.0f, 0.0f, 0.0f}, 10.0f};
    const Ball other{{12.0f, 0.0f, 0.0f}, 8.0f};
    const float hit[3] = {-1.0f, 0.0f, 0.0f};
    float entry[3] = {};
    float run = 0.0f;
    ASSERT_TRUE(Entry(source, hit, other, entry, run));
    EXPECT_GT(entry[1], 0.0f);
    EXPECT_NEAR(entry[2], 0.0f, 1.0e-4f);
    EXPECT_NEAR(OffSurface(other, entry, source), 0.0f, 1.0e-3f);
  }

  TEST(
    ShieldRippleMath,
    ADomeInsideAnotherTakesTheWaveAtItsNearestPoint
  )
  {
    const Ball source{{0.0f, 0.0f, 0.0f}, 10.0f};
    const Ball inner{{0.0f, 0.0f, 0.0f}, 4.0f};
    const float hit[3] = {0.0f, 0.0f, 1.0f};
    float entry[3] = {};
    float run = 0.0f;
    ASSERT_TRUE(Entry(source, hit, inner, entry, run));
    EXPECT_NEAR(entry[2], 1.0f, 1.0e-4f);
    EXPECT_NEAR(run, 6.0f, 1.0e-3f);
  }

  TEST(
    ShieldRippleMath,
    DomesApartShareNoWave
  )
  {
    const Ball source{{0.0f, 0.0f, 0.0f}, 10.0f};
    const Ball other{{30.0f, 0.0f, 0.0f}, 8.0f};
    const float hit[3] = {1.0f, 0.0f, 0.0f};
    float entry[3] = {};
    float run = 0.0f;
    EXPECT_FALSE(Entry(source, hit, other, entry, run));
  }
} // namespace
