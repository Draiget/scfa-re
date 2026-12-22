// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Engine addition (#262): the routines with a logarithm or a power, on the fast kernels.
// Decide.h says what they return.
#pragma once

#include "legacy/math/x87/fast/Decide.h"
#include "legacy/math/x87/fast/ErrorBound.h"
#include "legacy/math/x87/fast/ExpKernel.h"
#include "legacy/math/x87/fast/LogKernel.h"

#pragma clang fp contract(off)

namespace fa::x87::fast
{
  /// Whether v is positive and finite for a v converted from a float.
  [[nodiscard, gnu::always_inline]] inline bool IsPositiveFloat(
    const double v
  ) noexcept
  {
    return v > 0.0 && v < 0x1p128;
  }

  template <int kMarginScale = 1>
  [[nodiscard, gnu::always_inline]] inline bool Pow(
    const double x,
    const double y,
    double& out
  ) noexcept
  {
    if (!(x >= 0x1p-1022 && x < 0x1p1023 && IsFiniteNonzero(y) && Abs(y) >= 0x1p-1000)) {
      return false;
    }
    const double t = y * Log2(x);
    if (!(Abs(t) < 1000.0)) {
      return false;
    }
    const double margin = Abs(t) * kPowArgumentRelative * kMarginScale;
    const double n = RoundToInteger(t);
    const double f = t - n; // exact
    const double j = RoundToInteger(t * 64.0) - n * 64.0;
    double fraction;
    double power;
    if (!(Abs(f) + margin < 0.5 && Decide24Within(f, margin, fraction) &&
          Decide24(Exp2(fraction, j), kPowerMargin * kMarginScale, power))) {
      return false;
    }
    out = power * PowerOfTwo(static_cast<i64>(n));
    return true;
  }

  /**
   * @brief Pow() of one, or of a power of two with an exponent of whole halves, which Pow() declines.
   *
   * Every step up to the exponential is exact there: the logarithm is a whole number and the exponent
   * leaves a fraction of 0 or a half. 2^(1/2) at _PC_24 is 0x1.6a09e6p+0.
   */
  [[nodiscard, gnu::cold, gnu::noinline]] inline bool PowOfPowerOfTwo(
    const double x,
    const double y,
    double& out
  ) noexcept
  {
    if (x == 1.0 && Abs(y) < __builtin_inf()) {
      out = 1.0;
      return true;
    }
    constexpr u64 kFraction = (u64{1} << 52) - 1;
    const double halves = y * 2.0;
    if (!(x >= 0x1p-1022 && x < 0x1p1023 && (Bits(x) & kFraction) == 0 && Abs(halves) < 0x1p20 &&
          halves == RoundToInteger(halves))) {
      return false;
    }
    const i64 exponentHalves = (static_cast<i64>(Bits(x) >> 52) - 1023) * static_cast<i64>(halves);
    if (exponentHalves <= -2000 || exponentHalves >= 2000) {
      return false;
    }
    out = PowerOfTwo(exponentHalves >> 1) * ((exponentHalves & 1) != 0 ? 0x1.6a09e6p+0 : 1.0);
    return true;
  }

  template <int kMarginScale = 1>
  [[nodiscard, gnu::always_inline]] inline bool IntrinsicExp(
    const float x,
    float& out
  ) noexcept
  {
    const double v = x;
    if (!(Abs(v) <= 100.0)) {
      return false;
    }
    if (v == 0.0) {
      out = 1.0f;
      return true;
    }
    double t;
    if (!Decide24(v * kL2e, kExpArgumentMargin * kMarginScale, t)) {
      return false;
    }
    const double n = RoundToInteger(t);
    double power;
    if (!Decide24(Exp2(t - n, RoundToInteger(t * 64.0) - n * 64.0), kPowerMargin * kMarginScale, power)) {
      return false;
    }
    out = static_cast<float>(power * PowerOfTwo(static_cast<i64>(n)));
    return true;
  }

  template <int kMarginScale = 1>
  [[nodiscard, gnu::always_inline]] inline bool IntrinsicLn(
    const float x,
    float& out
  ) noexcept
  {
    const double v = x;
    return IsPositiveFloat(v) && DecideFloat(kLn2 * Log2(v), kLogMargin * kMarginScale, out);
  }

  template <int kMarginScale = 1>
  [[nodiscard, gnu::always_inline]] inline bool IntrinsicLog10(
    const float x,
    float& out
  ) noexcept
  {
    const double v = x;
    return IsPositiveFloat(v) && DecideFloat(kLg2 * Log2(v), kLogMargin * kMarginScale, out);
  }

  template <int kMarginScale = 1>
  [[nodiscard, gnu::always_inline]] inline bool IntrinsicLnQuotient(
    const float x,
    const double base,
    float& out
  ) noexcept
  {
    const double v = x;
    return IsPositiveFloat(v) && base >= 0x1p-1022 && base < 0x1p1023 &&
      DecideFloat(Log2(v) / Log2(base), kLogQuotientMargin * kMarginScale, out); // both fldln2 factors cancel
  }

  template <int kMarginScale = 1>
  [[nodiscard, gnu::always_inline]] inline bool ScaledLnQuotient(
    const float numerator,
    const float denominator,
    const float scale,
    float& out
  ) noexcept
  {
    const double quotient = static_cast<double>(numerator) / static_cast<double>(denominator);
    if (!(quotient >= 0x1p-1000 && quotient < 0x1p1000)) {
      return false;
    }
    return DecideFloat(
      kLn2 * Log2(Round24Even(quotient)) * static_cast<double>(scale), kLogTimesMargin * kMarginScale, out
    );
  }
} // namespace fa::x87::fast
