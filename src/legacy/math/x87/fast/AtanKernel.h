// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Engine addition (#262): the arctangent of a quotient in double, and as a pair of doubles.
// Computed at 300 bits; every entry is the real value rounded to the nearest double, and a pair's
// second member the remainder rounded to the nearest double. A changed digit changes the bound the
// rounding decision relies on: run tools/x87-oracle/X87FastProof.cpp over every routine.
#pragma once

#include "legacy/math/x87/fast/AtanTables.h"
#include "legacy/math/x87/fast/Binary64.h"

#pragma clang fp contract(off)

namespace fa::x87::fast
{
  /// (t - atan t) / t^3, lowest order first.
  constexpr Constants kAtanP =
    {0x1.5555555555555p-2, -0x1.999999999999ap-3, 0x1.2492492492492p-3, -0x1.c71c71c71c71cp-4, 0x1.745d1745d1746p-4};

  /// (atan t - t) / t^3 for the arctangent rounded to a double.
  constexpr Constants kAtan53P =
    {-0x1.5555555555555p-2, 0x1.999999999999ap-3, -0x1.2492492492492p-3, 0x1.c71c71c71c71cp-4};

  static_assert(
    sizeof(kAtanP) == kTableAlignment && sizeof(kAtan53P) == kTableAlignment,
    "Each kernel's constants must fill cache lines of their own (docs/X87_MATH.md, Compiler settings)"
  );

  /// Which of the tables' four offsets applies: the quotient inverted (|y| > |x|), and x negative.
  [[nodiscard, gnu::always_inline]] inline int ArctangentCase(
    const bool inverted,
    const double x
  ) noexcept
  {
    return (x < 0 ? 2 : 0) + (inverted ? 1 : 0);
  }

  /// Whether the case subtracts the reduced angle from its offset.
  [[nodiscard, gnu::always_inline]] inline bool ArctangentSubtracts(
    const int which
  ) noexcept
  {
    return which == 1 || which == 2;
  }

  /**
   * @brief fpatan(y, x) within 2^-49.5, relative.
   *
   * t = (num - c den) / (den + c num) for the nearest c = j/8, both sides exact for 24-bit operands, then
   * Taylor to the 11th power on |t| <= 1/16.
   *
   * @pre y and x finite with at most 24 bits each, y not zero. A zero x gives pi/2 with y's sign.
   */
  [[nodiscard, gnu::always_inline]] inline double Atan2(
    const double y,
    const double x
  ) noexcept
  {
    const double ay = Abs(y);
    const double ax = Abs(x);
    const bool inverted = ay > ax;
    const double num = inverted ? ax : ay;
    const double den = inverted ? ay : ax;
    const double j = RoundToInteger(num / den * 8.0);
    const double c = j * 0.125;
    const double t = Fma(-c, den, num) / Fma(c, num, den);
    const double t2 = t * t;
    const double t4 = t2 * t2;
    const double high = Fma(t4, kAtanP[4], Fma(kAtanP[3], t2, kAtanP[2]));
    const double p = Fma(t4, high, Fma(kAtanP[1], t2, kAtanP[0]));
    const double angle = Fma(-(t * t2), p, t);
    const int which = ArctangentCase(inverted, x);
    const double* const offset = kAtanC[which][static_cast<int>(j)];
    const double v = offset[0] + (offset[1] + (ArctangentSubtracts(which) ? -angle : angle));
    return y < 0 ? -v : v;
  }

  /**
   * @brief fpatan(y, x) as a pair within 2^-65, relative.
   *
   * Atan2() with c = j/64, the quotient in double-double
   * ([Dekker 1971](https://doi.org/10.1007/BF01397083)) and Taylor to the 9th power.
   *
   * @pre y and x finite, not both zero. A zero y gives 0 or pi without its sign.
   */
  [[nodiscard, gnu::always_inline]] inline Pair Atan2Pair(
    const double y,
    const double x
  ) noexcept
  {
    const double ay = Abs(y);
    const double ax = Abs(x);
    const bool inverted = ay > ax;
    const double num = inverted ? ax : ay;
    const double den = inverted ? ay : ax;
    const double j = RoundToInteger(num / den * 64.0);
    const double c = j * 0x1p-6;

    // ---- The reduced quotient ----
    const Pair cDen = ExactProduct(c, den);
    const Pair n = ExactSum(num - cDen.hi, -cDen.lo); // num - cDen.hi is exact: within a factor of 2, or c = 0
    const Pair cNum = ExactProduct(c, num);
    const Pair d = ExactSum(den, cNum.hi);
    const double dLo = d.lo + cNum.lo;
    const double t = n.hi / d.hi;
    const double tLo = (Fma(-t, d.hi, n.hi) + n.lo - t * dLo) / d.hi;

    // ---- atan(t + tLo) = t + low, then the offset ----
    const double u = t * t;
    const double p = Fma(u * u, Fma(kAtan53P[3], u, kAtan53P[2]), Fma(kAtan53P[1], u, kAtan53P[0]));
    const double low = Fma(t * u, p, Fma(-tLo, u, tLo));
    const int which = ArctangentCase(inverted, x);
    const bool subtract = ArctangentSubtracts(which);
    const double* const offset = kAtan64[which][static_cast<int>(j)];
    const Pair high = ExactSum(offset[0], subtract ? -t : t);
    const double rest = high.lo + (offset[1] + (subtract ? -low : low));
    const double hi = high.hi + rest;
    const double lo = rest - (hi - high.hi);
    return y < 0 ? Pair{-hi, -lo} : Pair{hi, lo};
  }
} // namespace fa::x87::fast
