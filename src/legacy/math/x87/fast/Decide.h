// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Engine addition (#262): when an approximation settles how the exact value rounds.
#pragma once

#include "legacy/math/x87/fast/Round24.h"

#pragma clang fp contract(off)

/**
 * Each function takes an approximation v of the instruction's result Q and a margin that bounds
 * |v - Q|. Where v lies farther than the margin from the midpoint between two neighbouring results,
 * Q rounds as v does and the function gives that result; anywhere else it returns false and the
 * caller runs the exact model ([Ziv 1991](https://doi.org/10.1145/114697.116813)).
 *
 * @invariant A margin covers the kernel's own error and 2^-62 relative for the distance between the
 *   true function and the instruction's 64-bit result. A margin set too small changes sim results.
 *
 * Below a power of two the results lie twice as dense, so the nearest midpoint is half as far there.
 * That limits the margins: under 2^27 ulps of v for 24 bits, under 2^-54 relative for a double.
 *
 * @par The routines (the Attempt files)
 * Each routine follows its instruction sequence rounding for rounding and returns true with the bits the
 * exact model gives, or false where a rounding is too close to call or an operand is outside the
 * kernels' domain (zeros where they are special, infinities, NaNs, extreme magnitudes).
 *
 * `kMarginScale` is 1 in the engine. The checks take 0, which decides every rounding and so must give wrong
 * bits somewhere, and larger values, whose undecided cases are the ones near a midpoint.
 *
 * @see `tools/x87-oracle/X87FastProof.cpp`, which compares the two on every float.
 */
namespace fa::x87::fast
{
  /// Whether v is more than `margin` of its ulps from every 24-bit midpoint.
  /// @pre margin < 2^27. The kernels' margins are constants far below it.
  [[nodiscard, gnu::always_inline]] inline bool FarFromMidpoint24(
    const u64 bits,
    const u64 margin
  ) noexcept
  {
    return (bits & kDropped) - (kMidpoint - margin) > 2 * margin;
  }

  /// The same with an absolute margin, false for one of 2^27 ulps or more. `biased` is v's exponent field.
  [[nodiscard, gnu::always_inline]] inline bool FarFromMidpoint24(
    const u64 bits,
    const u64 biased,
    const double margin
  ) noexcept
  {
    const double ulp = FromBits((biased - 52) << 52);
    const i64 distance = static_cast<i64>(bits & kDropped) - static_cast<i64>(kMidpoint);
    return static_cast<double>(distance < 0 ? -distance : distance) * ulp > margin && margin < ulp * 0x1p27;
  }

  /// Whether a double with this exponent field stores as a normal float: [2^-126, 2^127).
  [[nodiscard, gnu::always_inline]] inline bool IsNormalFloat(
    const u64 biased
  ) noexcept
  {
    return biased - 897 <= 252;
  }

  /// Q as `fstp m32` stores it, |v - Q| < `margin` ulps of v.
  [[nodiscard, gnu::always_inline]] inline bool DecideFloat(
    const double v,
    const u64 margin,
    float& out
  ) noexcept
  {
    const u64 bits = Bits(v);
    if (!IsNormalFloat((bits >> 52) & 0x7FF) || !FarFromMidpoint24(bits, margin)) {
      return false;
    }
    out = static_cast<float>(v);
    return true;
  }

  /// The same with an absolute margin, for a v formed by a cancelling sum.
  [[nodiscard, gnu::always_inline]] inline bool DecideFloatWithin(
    const double v,
    const double margin,
    float& out
  ) noexcept
  {
    const u64 bits = Bits(v);
    const u64 biased = (bits >> 52) & 0x7FF;
    if (!IsNormalFloat(biased) || !FarFromMidpoint24(bits, biased, margin)) {
      return false;
    }
    out = static_cast<float>(v);
    return true;
  }

  /// Q rounded to 24 bits in a register, |v - Q| < `margin` ulps of v. Declines a v outside the normal floats,
  /// which a register holds and Round24AsFloat() doesn't.
  [[nodiscard, gnu::always_inline]] inline bool Decide24(
    const double v,
    const u64 margin,
    double& out
  ) noexcept
  {
    const u64 bits = Bits(v);
    if (!IsNormalFloat((bits >> 52) & 0x7FF) || !FarFromMidpoint24(bits, margin)) {
      return false;
    }
    out = Round24AsFloat(v);
    return true;
  }

  /// The same with an absolute margin.
  [[nodiscard, gnu::always_inline]] inline bool Decide24Within(
    const double v,
    const double margin,
    double& out
  ) noexcept
  {
    const u64 bits = Bits(v);
    const u64 biased = (bits >> 52) & 0x7FF;
    if (!IsNormalFloat(biased) || !FarFromMidpoint24(bits, biased, margin)) {
      return false;
    }
    out = Round24AsFloat(v);
    return true;
  }

  /// Q as `fstp m64` stores it, |(hi + lo) - Q| <= `margin` |hi| and hi the double nearest hi + lo. From 2^-969 on
  /// half an ulp of hi is a normal double. Declines a smaller hi.
  /// @pre margin < 2^-54.
  [[nodiscard, gnu::always_inline]] inline bool DecideDouble(
    const double hi,
    const double lo,
    const double margin,
    double& out
  ) noexcept
  {
    const double magnitude = Abs(hi);
    if (!(magnitude >= 0x1p-969 && magnitude < 0x1p1000)) {
      return false;
    }
    const u64 bits = Bits(hi);
    if ((bits & ((u64{1} << 52) - 1)) == 0 && lo != 0 && (lo < 0) != (hi < 0)) {
      return false; // the doubles below a power of two are twice as dense
    }
    const double halfUlp = FromBits((((bits >> 52) & 0x7FF) - 53) << 52);
    if (!(Abs(lo) + magnitude * margin < halfUlp)) {
      return false;
    }
    out = hi;
    return true;
  }
} // namespace fa::x87::fast
