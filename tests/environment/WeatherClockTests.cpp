// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// The weather's time (src/moho/render/WeatherClock.h): it stands in a pause, goes on from there without a jump, and
// weather chosen during a pause still comes in.

#include <algorithm>

#include <gtest/gtest.h>

#include "moho/render/WeatherClock.h"

namespace
{
  using moho::WeatherClock;

  /** A clock with a wall time of its own, moved on in frames of a sixtieth of a second. */
  struct Player
  {
    WeatherClock clock;
    double now = 1000.0;
    int kind = WeatherClock::kSnow;
    float ramp = 60.0f;
    bool paused = false;
    float brightest = 0.0f; // the strongest flash seen in the last Play

    void Play(
      const double seconds,
      const double frame = 1.0 / 60.0
    )
    {
      brightest = 0.0f;
      for (double left = seconds; left > 1.0e-9; left -= frame) {
        now += frame;
        clock.Advance(now, paused, kind, ramp);
        brightest = std::max(brightest, clock.Flash());
      }
    }
  };

  TEST(
    WeatherClock,
    HoldsEverythingInAPause
  )
  {
    Player player;
    player.Play(20.0);
    const WeatherClock before = player.clock;
    EXPECT_GT(before.Snow(), 0.3f);
    player.paused = true;
    player.Play(100.0);
    EXPECT_EQ(player.clock.Seconds(), before.Seconds());
    EXPECT_EQ(player.clock.Snow(), before.Snow());
    EXPECT_EQ(player.clock.Falling(), before.Falling());
  }

  TEST(
    WeatherClock,
    GroundNeitherDriesNorThawsInAPause
  )
  {
    Player player;
    player.kind = WeatherClock::kRain;
    player.Play(30.0);
    player.kind = WeatherClock::kNone;
    player.Play(10.0);
    const float wet = player.clock.Wetness();
    EXPECT_GT(wet, 0.2f);
    player.paused = true;
    player.Play(200.0);
    EXPECT_EQ(player.clock.Wetness(), wet);
  }

  TEST(
    WeatherClock,
    GoesOnWithoutAJump
  )
  {
    Player player;
    player.Play(5.0);
    const double held = player.clock.Seconds();
    const float snow = player.clock.Snow();
    player.paused = true;
    player.Play(300.0);
    player.paused = false;
    player.Play(1.0 / 60.0);
    EXPECT_NEAR(player.clock.Seconds() - held, 1.0 / 60.0, 1.0e-6);
    EXPECT_LT(player.clock.Snow() - snow, 0.001f);
    player.Play(2.0);
    EXPECT_NEAR(player.clock.Seconds() - held, 2.0 + 1.0 / 60.0, 0.02);
  }

  TEST(
    WeatherClock,
    NoFrameInAPauseIsNoJumpEither
  )
  {
    // A window that drew nothing during the pause: at most one long frame.
    Player player;
    player.Play(5.0);
    const double held = player.clock.Seconds();
    player.now += 500.0;
    player.Play(1.0 / 60.0);
    EXPECT_LE(player.clock.Seconds() - held, 0.25);
  }

  TEST(
    WeatherClock,
    FlashFadesInAPauseAndNoNewOneComes
  )
  {
    Player player;
    player.kind = WeatherClock::kStorm;
    while (player.clock.Flash() < 1.0f) {
      ASSERT_LT(player.now, 1010.0);
      player.Play(1.0 / 60.0);
    }
    player.paused = true;
    player.Play(0.5);
    EXPECT_EQ(player.clock.Flash(), 0.0f);
    player.Play(60.0);
    EXPECT_EQ(player.brightest, 0.0f);
    // The wait for the next one stood too: 5 to 14 seconds of the running game.
    player.paused = false;
    player.Play(4.9);
    EXPECT_EQ(player.brightest, 0.0f);
    player.Play(9.2);
    EXPECT_EQ(player.brightest, 1.0f);
  }

  TEST(
    WeatherClock,
    WeatherChosenInAPauseComesInWithoutFalling
  )
  {
    Player player;
    player.ramp = 2.0f;
    player.Play(30.0);
    EXPECT_EQ(player.clock.Snow(), 1.0f);
    player.paused = true;
    player.Play(5.0);
    const double held = player.clock.Seconds();
    player.kind = WeatherClock::kRain;
    player.Play(30.0);
    EXPECT_EQ(player.clock.Wetness(), 1.0f);
    EXPECT_EQ(player.clock.Snow(), 0.0f);
    EXPECT_GT(player.clock.Falling(), 0.99f);
    EXPECT_EQ(player.clock.Seconds(), held);
  }

  TEST(
    WeatherClock,
    WeatherChosenAndTakenBackInAPauseSettlesToo
  )
  {
    Player player;
    player.ramp = 10.0f;
    player.Play(60.0);
    player.paused = true;
    player.kind = WeatherClock::kRain;
    player.Play(5.0);
    EXPECT_LT(player.clock.Snow(), 0.8f);
    player.kind = WeatherClock::kSnow;
    player.Play(60.0);
    EXPECT_EQ(player.clock.Snow(), 1.0f);
    EXPECT_EQ(player.clock.Wetness(), 0.0f);
  }

  TEST(
    WeatherClock,
    WeatherTurnedOnInAPauseComesInAndThenStands
  )
  {
    Player player;
    player.paused = true;
    player.ramp = 1.0f;
    player.Play(30.0);
    EXPECT_EQ(player.clock.Snow(), 1.0f);
    EXPECT_GT(player.clock.Falling(), 0.98f);
    EXPECT_EQ(player.clock.Seconds(), 0.0);
    const float settled = player.clock.Falling();
    player.Play(30.0);
    EXPECT_EQ(player.clock.Falling(), settled);
  }

  TEST(
    WeatherClock,
    RunsInRealSecondsAtAnyFrameRate
  )
  {
    // Nothing but the wall clock moves it, so a fast game's rain falls no faster.
    Player slow;
    Player fast;
    slow.Play(10.0, 0.1);
    fast.Play(10.0, 0.001);
    EXPECT_NEAR(slow.clock.Seconds(), 10.0, 0.11);
    EXPECT_NEAR(fast.clock.Seconds(), 10.0, 0.11);
    EXPECT_NEAR(slow.clock.Snow(), fast.clock.Snow(), 0.01f);
  }

  TEST(
    WeatherClock,
    SecondViewOfAFrameMovesNothing
  )
  {
    Player player;
    player.Play(5.0);
    const double seconds = player.clock.Seconds();
    player.clock.Advance(player.now, false, player.kind, player.ramp);
    EXPECT_EQ(player.clock.Seconds(), seconds);
  }
} // namespace
