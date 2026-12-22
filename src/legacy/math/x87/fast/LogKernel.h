// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Engine addition (#262): the binary logarithm in a few double operations.
// Computed at 300 bits; every entry is the real value rounded to the nearest double, and a pair's
// second member the remainder rounded to the nearest double. A changed digit changes the bound the
// rounding decision relies on: run tools/x87-oracle/X87FastProof.cpp over every routine.
#pragma once

#include "legacy/math/x87/common/IntelConstants.h"
#include "legacy/math/x87/fast/Binary64.h"
#include "legacy/math/x87/fast/LogTable.h"

#pragma clang fp contract(off)

namespace fa::x87::fast
{
  /// (ln(1 + u) - u) / u^2, lowest order first.
  constexpr Constants kLn1p =
    {-0x1.0000000000000p-1, 0x1.5555555555555p-2, -0x1.0000000000000p-2, 0x1.999999999999ap-3, -0x1.5555555555555p-3};
  /// 1 / ln 2 as the sum of both.
  constexpr Constants kInvLn2 = {0x1.71547652b82fep+0, 0x1.777d0ffda0d24p-56};

  static_assert(
    sizeof(kLn1p) == kTableAlignment,
    "Each kernel's constants must fill cache lines of their own (docs/X87_MATH.md, Compiler settings)"
  );

  /// fldln2 and fldlg2 as doubles, within 2^-54 of the registers' constants.
  constexpr Constant kLn2 = {static_cast<double>(detail::kFldLn2Significand) * 0x1p-64};
  constexpr Constant kLg2 = {static_cast<double>(detail::kFldLg2Significand) * 0x1p-65};

  /**
   * @brief log2(x) within 2^-49, relative, near x = 1 as well.
   * @pre x positive and a normal double.
   */
  [[nodiscard, gnu::always_inline]] inline double Log2(
    const double x
  ) noexcept
  {
    const u64 bits = Bits(x);
    const u64 offset = bits - kLogOff;
    const LogEntry& entry = kLog[(offset >> 45) & 127];
    const i64 exponent = static_cast<i64>(offset) >> 52;
    const double m = FromBits(bits - (offset & (u64{0xFFF} << 52)));
    const double u = Fma(m, entry.invc, -1.0);
    const double u2 = u * u;
    const double high = Fma(u2, kLn1p[4], Fma(kLn1p[3], u, kLn1p[2]));
    const double q = Fma(u2, high, Fma(kLn1p[1], u, kLn1p[0]));
    const double ln = Fma(u2, q, u);
    return (static_cast<double>(exponent) + entry.logcHi) + Fma(ln, kInvLn2[0], entry.logcLo);
  }
} // namespace fa::x87::fast
