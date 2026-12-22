// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Engine addition (#262): the sine, cosine and tangent in a few double operations.
// Computed at 300 bits; every entry is the real value rounded to the nearest double, and a pair's
// second member the remainder rounded to the nearest double. A changed digit changes the bound the
// rounding decision relies on: run tools/x87-oracle/X87FastProof.cpp over every routine.
#pragma once

#include "legacy/math/x87/common/IntelConstants.h"
#include "legacy/math/x87/fast/Binary64.h"
#include "legacy/math/x87/fast/Constants.h"

#include <bit>
#include <cstdint>

#pragma clang fp contract(off)

namespace fa::x87::fast
{
  // Taylor coefficients, lowest order first: (r - sin r) / r^3 and (cos r - 1) / r^2.
  constexpr Constants kSinS = {
    0x1.5555555555555p-3,
    -0x1.1111111111111p-7,
    0x1.a01a01a01a01ap-13,
    -0x1.71de3a556c734p-19,
    0x1.ae64567f544e4p-26,
    -0x1.6124613a86d09p-33
  };
  constexpr Constants kCosC = {
    -0x1.0000000000000p-1,
    0x1.5555555555555p-5,
    -0x1.6c16c16c16c17p-10,
    0x1.a01a01a01a01ap-16,
    -0x1.27e4fb7789f5cp-22,
    0x1.1eed8eff8d898p-29,
    -0x1.93974a8c07c9dp-37
  };

  static_assert(
    sizeof(kSinS) == kTableAlignment && sizeof(kCosC) == kTableAlignment,
    "Each kernel's constants must fill cache lines of their own (docs/X87_MATH.md, Compiler settings)"
  );

  /// 2 / pi, then Intel's 66-bit pi / 2 as the exact sum of two: its top 53 bits and the last 13.
  constexpr Constants kReduce = {
    0x1.45f306dc9c883p-1,
    static_cast<double>(static_cast<u64>(detail::kPi66 >> 13)) * 0x1p-52,
    static_cast<double>(static_cast<u64>(detail::kPi66 & 0x1FFF)) * 0x1p-65
  };

  /// The largest operand Reduce() is exact for; beyond it k * kReduce[2] needs more than 53 bits.
  constexpr double kReduceLimit = 0x1p30;

  /// x = quadrant * (pi66 / 2) + hi + lo.
  template <class T>
  struct ReducedAngle
  {
    T hi;
    T lo;
    T quadrant; ///< The bits of the double end in the quadrant, modulo 4.
  };

  /**
   * @brief Reduces x by Intel's 66-bit pi, exactly.
   * @pre |x| < kReduceLimit, with at most 24 significant bits.
   * @return |hi| <= 0.786. Near a tie the quadrant may be the farther one; the sum stays exact.
   */
  template <class T>
  [[nodiscard, gnu::always_inline]] inline ReducedAngle<T> Reduce(
    const T x
  ) noexcept
  {
    const T quadrant = x * T(kReduce[0]) + 0x1.8p52; // an integer in the lowest bits
    const T k = quadrant - 0x1.8p52;
    const T r = Fma(-k, T(kReduce[1]), x); // exact: a multiple of 2^-52 below 1
    const T p = k * T(kReduce[2]);         // exact: 30 by 13 bits
    const T hi = r - p;
    const T back = hi - r;
    return {hi, (r - (hi - back)) + (-p - back), quadrant};
  }

  /**
   * @brief Reduce() from kReduceLimit up, in integers.
   * @pre kReduceLimit <= |x| < 2^63, with at most 24 significant bits.
   * @return |hi| <= pi/4, hi + lo exact.
   */
  [[nodiscard, gnu::cold, gnu::noinline]] inline ReducedAngle<double> ReduceLarge(
    const double x
  ) noexcept
  {
    // In units of 2^-65, where kPi66 is pi/2: at most 2^128.
    const u64 bits = Bits(Abs(x));
    const auto significand = static_cast<detail::u128>((bits >> 29 & 0x7FFFFF) | 0x800000);
    const detail::u128 units = significand << ((bits >> 52) - 1023 - 23 + 65);
    u64 quadrant = static_cast<u64>(units / detail::kPi66);
    detail::u128 rest = units % detail::kPi66;
    bool negative = x < 0;
    if (2 * rest > detail::kPi66) {
      rest = detail::kPi66 - rest;
      ++quadrant;
      negative = !negative;
    }
    if (x < 0) {
      quadrant = 0 - quadrant;
    }
    // hi back as an integer from its bits: a conversion to 128 bits would call the compiler's runtime.
    const auto hi = static_cast<double>(rest);
    const u64 hiBits = Bits(hi);
    const auto shift = static_cast<int>(hiBits >> 52) - 1023 - 52;
    const detail::u128 whole = static_cast<detail::u128>((hiBits & 0xFFFFFFFFFFFFF) | 0x10000000000000)
      << (shift > 0 ? shift : 0);
    const auto lo = shift > 0 ? static_cast<double>(static_cast<i64>(rest - whole)) : 0.0;
    const double unit = negative ? -0x1p-65 : 0x1p-65;
    return {hi * unit, lo * unit, FromBits(quadrant)};
  }

  /// The angles a kernel answers; it returns false for the others.
  enum class Angles
  {
    Any,  ///< Below 2^63, from where fsin leaves its operand.
    Small ///< Below kReduceLimit, so that the kernel calls nothing and its caller keeps nothing across a call.
  };

  /// Reduce() or ReduceLarge(), whichever covers x; false for an angle outside kAngles.
  template <Angles kAngles = Angles::Any>
  [[nodiscard, gnu::always_inline]] inline bool ReduceAny(
    const double x,
    ReducedAngle<double>& out
  ) noexcept
  {
    if (Abs(x) < kReduceLimit) [[likely]] {
      out = Reduce(x);
      return true;
    }
    if constexpr (kAngles == Angles::Any) {
      if (Abs(x) < 0x1p63) {
        out = ReduceLarge(x);
        return true;
      }
    }
    return false;
  }

  /// sin(hi + lo), z = hi^2: Taylor to the 13th power, truncated below 2^-44.95.
  template <class T>
  [[nodiscard, gnu::always_inline]] inline T SinReduced(
    const T hi,
    const T lo,
    const T z
  ) noexcept
  {
    const T z2 = z * z;
    const T high = Fma(z2, Fma(T(kSinS[5]), z, T(kSinS[4])), Fma(T(kSinS[3]), z, T(kSinS[2])));
    const T s = Fma(z2, high, Fma(T(kSinS[1]), z, T(kSinS[0])));
    return hi - Fma(hi * z, s, -lo);
  }

  /// cos(hi + lo), z = hi^2: Taylor to the 14th power, truncated below 2^-49.3.
  template <class T>
  [[nodiscard, gnu::always_inline]] inline T CosReduced(
    const T hi,
    const T lo,
    const T z
  ) noexcept
  {
    const T z2 = z * z;
    const T high = Fma(z2, T(kCosC[6]), Fma(T(kCosC[5]), z, T(kCosC[4])));
    const T c = Fma(z2, Fma(z2, high, Fma(T(kCosC[3]), z, T(kCosC[2]))), Fma(T(kCosC[1]), z, T(kCosC[0])));
    return 1.0 + Fma(z, c, -(hi * lo));
  }

  enum class Trig : std::int64_t
  {
    Sine = 0,
    Cosine = 1, ///< cos x = sin(x + pi/2): one quadrant on.
  };

  /// The coefficients of SinReduced() and CosReduced(), by the quadrant's lowest bit.
  alignas(kTableAlignment) inline constexpr double kSinCosS[2][8] = {
    {kSinS.values[0], kSinS.values[1], kSinS.values[2], kSinS.values[3], kSinS.values[4], kSinS.values[5], 0.0, 0.0},
    {kCosC.values[0],
     kCosC.values[1],
     kCosC.values[2],
     kCosC.values[3],
     kCosC.values[4],
     kCosC.values[5],
     kCosC.values[6],
     0.0},
  };

  /**
   * @brief fsin or fcos of a value with at most 24 bits; false outside ReduceAny()'s range.
   *
   * Evaluates one polynomial with the coefficients that the quadrant selects: less work than both
   * polynomials, and no branch that turning angles would make unpredictable. The operations, and so
   * the result and its bound, are those of SinReduced() and CosReduced().
   */
  template <Angles kAngles = Angles::Any>
  [[nodiscard, gnu::always_inline]] inline bool SinOrCos(
    const double x,
    const Trig which,
    double& out
  ) noexcept
  {
    ReducedAngle<double> r;
    if (!ReduceAny<kAngles>(x, r)) [[unlikely]] {
      return false;
    }
    const u64 quadrant = Bits(r.quadrant) + static_cast<u64>(which);
    const bool odd = (quadrant & 1) != 0;
    const double* const c = kSinCosS[odd];
    const double z = r.hi * r.hi;
    const double z2 = z * z;
    const double high = Fma(z2, Fma(z2, c[6], Fma(c[5], z, c[4])), Fma(c[3], z, c[2]));
    const double p = Fma(z2, high, Fma(c[1], z, c[0]));
    const double value = (odd ? 1.0 : r.hi) + Fma(odd ? z : -(r.hi * z), p, odd ? -(r.hi * r.lo) : r.lo);
    out = FromBits(Bits(value) ^ ((quadrant & 2) << 62));
    return true;
  }

  struct SineCosine64
  {
    double sine;
    double cosine;
  };

  /// fsin and fcos of a value with at most 24 bits; false outside ReduceAny()'s range.
  template <Angles kAngles = Angles::Any>
  [[nodiscard, gnu::always_inline]] inline bool SinCos(
    const double x,
    SineCosine64& out
  ) noexcept
  {
    ReducedAngle<double> r;
    if (!ReduceAny<kAngles>(x, r)) [[unlikely]] {
      return false;
    }
    const u64 quadrant = Bits(r.quadrant);
    const double z = r.hi * r.hi;
    const double sine = SinReduced(r.hi, r.lo, z);
    const double cosine = CosReduced(r.hi, r.lo, z);
    const bool odd = (quadrant & 1) != 0;
    const double s = odd ? cosine : sine;
    const double c = odd ? sine : cosine;
    out.sine = (quadrant & 2) != 0 ? -s : s;
    out.cosine = ((quadrant + 1) & 2) != 0 ? -c : c; // cos x = sin(x + pi/2): one quadrant on
    return true;
  }

  /// fsin or fcos of each of two values with at most 24 bits; false when one is outside Reduce()'s range.
  [[nodiscard, gnu::always_inline]] inline bool SinCos2(
    const Double2 x,
    const Trig first,
    const Trig second,
    Double2& out
  ) noexcept
  {
    if (!__builtin_reduce_and(__builtin_elementwise_abs(x) < kReduceLimit)) {
      return false;
    }
    const ReducedAngle<Double2> r = Reduce(x);
    const Word2 quadrant = std::bit_cast<Word2>(r.quadrant) + Word2{static_cast<i64>(first), static_cast<i64>(second)};
    const Double2 z = r.hi * r.hi;
    const Double2 sine = SinReduced(r.hi, r.lo, z);
    const Double2 cosine = CosReduced(r.hi, r.lo, z);
    const Double2 value = (quadrant & 1) != 0 ? cosine : sine;
    out = std::bit_cast<Double2>(std::bit_cast<Word2>(value) ^ ((quadrant & 2) << 62));
    return true;
  }

  /// fptan of a value with at most 24 bits; false outside ReduceAny()'s range.
  template <Angles kAngles = Angles::Any>
  [[nodiscard, gnu::always_inline]] inline bool Tan(
    const double x,
    double& out
  ) noexcept
  {
    ReducedAngle<double> r;
    if (!ReduceAny<kAngles>(x, r)) [[unlikely]] {
      return false;
    }
    const u64 quadrant = Bits(r.quadrant);
    const double z = r.hi * r.hi;
    const double sine = SinReduced(r.hi, r.lo, z);
    const double cosine = CosReduced(r.hi, r.lo, z);
    out = (quadrant & 1) != 0 ? -(cosine / sine) : sine / cosine;
    return true;
  }
} // namespace fa::x87::fast
