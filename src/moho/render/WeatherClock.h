// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

// Added in our engine implementation.
//
// The weather's time (Weather.h): how far what falls has fallen, how wet the ground is and how much snow lies, how
// much is in the air, and the lightning. It runs in real seconds, whatever the speed of the game, and stands while the
// game is paused. Pure arithmetic, so tests/environment/WeatherClockTests.cpp can run it without a game.

#include <algorithm>
#include <cmath>
#include <random>

namespace moho
{
  class WeatherClock
  {
  public:
    static constexpr int kNone = 0;
    static constexpr int kRain = 1;
    static constexpr int kSnow = 2;
    static constexpr int kStorm = 3;

    /** The weather is gone: what comes next starts with a frame of no time and nothing in the air. */
    void Reset() noexcept
    {
      mLast = -1.0;
      mUntilFlash = kFirstFlash;
      mFalling = 0.0f;
      mKind = kNone;
      mChanging = false;
    }

    /**
     * Moves to the wall clock's `now`, once per frame, with weather `kind` that builds up over `ramp` seconds. In a
     * pause a flash still fades, and weather chosen meanwhile still comes in; the rest stands.
     */
    void Advance(
      const double now,
      const bool paused,
      const int kind,
      const float ramp
    )
    {
      if (mLast < 0.0) {
        mLast = now;
      }
      const double elapsed = std::clamp(now - mLast, 0.0, kLongestFrame);
      if (elapsed <= 0.0) {
        return; // the first frame, or the second view of one
      }
      mLast = now;
      const auto step = static_cast<float>(elapsed);

      mFlash = std::max(0.0f, mFlash - step * 5.0f);
      if (!paused) {
        mSeconds += elapsed;
        Lightning(elapsed, kind);
      }
      mChanging = paused && (mChanging || kind != mKind);
      mKind = kind;
      if (!paused || mChanging) {
        Build(step, kind, ramp);
        mChanging = mChanging && !Settled(kind);
      }
    }

    /** Seconds of falling so far: everything that moves in the weather goes by it. */
    [[nodiscard]] double Seconds() const noexcept
    {
      return mSeconds;
    }

    [[nodiscard]] float Wetness() const noexcept
    {
      return mWetness;
    }

    [[nodiscard]] float Snow() const noexcept
    {
      return mSnow;
    }

    /** How much is in the air, 0 to 1. */
    [[nodiscard]] float Falling() const noexcept
    {
      return mFalling;
    }

    [[nodiscard]] float Flash() const noexcept
    {
      return mFlash;
    }

  private:
    static constexpr double kLongestFrame = 0.25;
    static constexpr double kFirstFlash = 3.0;

    [[nodiscard]] static float WetGoal(
      const int kind
    ) noexcept
    {
      return kind == kRain || kind == kStorm ? 1.0f : 0.0f;
    }

    [[nodiscard]] static float SnowGoal(
      const int kind
    ) noexcept
    {
      return kind == kSnow ? 1.0f : 0.0f;
    }

    [[nodiscard]] static float FallingGoal(
      const int kind
    ) noexcept
    {
      return kind != kNone ? 1.0f : 0.0f;
    }

    /** Lightning: a flash every 5 to 14 seconds in a storm. */
    void Lightning(
      const double elapsed,
      const int kind
    )
    {
      mUntilFlash = std::max(0.0, mUntilFlash - elapsed);
      if (kind == kStorm && mUntilFlash <= 0.0) {
        mFlash = 1.0f;
        std::uniform_real_distribution<double> gap(5.0, 14.0);
        mUntilFlash = gap(mRandom);
      }
    }

    /** What lies builds up over `ramp` seconds and goes over twice that; what is in the air takes a few seconds. */
    void Build(
      const float step,
      const int kind,
      const float ramp
    ) noexcept
    {
      const float rise = ramp <= 0.0f ? 1.0f : step / ramp;
      const float fall = ramp <= 0.0f ? 1.0f : step / (2.0f * ramp);
      mWetness = std::clamp(mWetness + (WetGoal(kind) > 0.0f ? rise : -fall), 0.0f, 1.0f);
      mSnow = std::clamp(mSnow + (SnowGoal(kind) > 0.0f ? rise : -fall), 0.0f, 1.0f);
      mFalling += (FallingGoal(kind) - mFalling) * std::min(step / 4.0f, 1.0f);
    }

    /** The picture shows `kind` in full: a change made in a pause is over. */
    [[nodiscard]] bool Settled(
      const int kind
    ) const noexcept
    {
      return mWetness == WetGoal(kind) && mSnow == SnowGoal(kind) && std::fabs(mFalling - FallingGoal(kind)) < 0.01f;
    }

    double mLast = -1.0; // the wall clock at the last frame, or -1 before the first
    double mSeconds = 0.0;
    double mUntilFlash = kFirstFlash;
    float mWetness = 0.0f;
    float mSnow = 0.0f;
    float mFalling = 0.0f;
    float mFlash = 0.0f;
    int mKind = kNone;
    bool mChanging = false; // the weather was changed in this pause and is still coming in
    std::mt19937 mRandom{20261130U};
  };
} // namespace moho
