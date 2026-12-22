// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Engine addition (#262): a power of two in a few double operations.
// Computed at 300 bits; every entry is the real value rounded to the nearest double, and a pair's
// second member the remainder rounded to the nearest double. A changed digit changes the bound the
// rounding decision relies on: run tools/x87-oracle/X87FastProof.cpp over every routine.
#pragma once

#include "legacy/math/x87/common/IntelConstants.h"
#include "legacy/math/x87/fast/Binary64.h"
#include "legacy/math/x87/fast/Constants.h"

#include <iterator>

#pragma clang fp contract(off)

namespace fa::x87::fast
{
  /// 2^(j/64), j = index - 32.
  alignas(kTableAlignment) constexpr double kExp2[65] = {
    0x1.6a09e667f3bcdp-1, 0x1.6dfb23c651a2fp-1, 0x1.71f75e8ec5f74p-1, 0x1.75feb564267c9p-1, 0x1.7a11473eb0187p-1,
    0x1.7e2f336cf4e62p-1, 0x1.82589994cce13p-1, 0x1.868d99b4492edp-1, 0x1.8ace5422aa0dbp-1, 0x1.8f1ae99157736p-1,
    0x1.93737b0cdc5e5p-1, 0x1.97d829fde4e50p-1, 0x1.9c49182a3f090p-1, 0x1.a0c667b5de565p-1, 0x1.a5503b23e255dp-1,
    0x1.a9e6b5579fdbfp-1, 0x1.ae89f995ad3adp-1, 0x1.b33a2b84f15fbp-1, 0x1.b7f76f2fb5e47p-1, 0x1.bcc1e904bc1d2p-1,
    0x1.c199bdd85529cp-1, 0x1.c67f12e57d14bp-1, 0x1.cb720dcef9069p-1, 0x1.d072d4a07897cp-1, 0x1.d5818dcfba487p-1,
    0x1.da9e603db3285p-1, 0x1.dfc97337b9b5fp-1, 0x1.e502ee78b3ff6p-1, 0x1.ea4afa2a490dap-1, 0x1.efa1bee615a27p-1,
    0x1.f50765b6e4540p-1, 0x1.fa7c1819e90d8p-1, 0x1.0000000000000p+0, 0x1.02c9a3e778061p+0, 0x1.059b0d3158574p+0,
    0x1.0874518759bc8p+0, 0x1.0b5586cf9890fp+0, 0x1.0e3ec32d3d1a2p+0, 0x1.11301d0125b51p+0, 0x1.1429aaea92de0p+0,
    0x1.172b83c7d517bp+0, 0x1.1a35beb6fcb75p+0, 0x1.1d4873168b9aap+0, 0x1.2063b88628cd6p+0, 0x1.2387a6e756238p+0,
    0x1.26b4565e27cddp+0, 0x1.29e9df51fdee1p+0, 0x1.2d285a6e4030bp+0, 0x1.306fe0a31b715p+0, 0x1.33c08b26416ffp+0,
    0x1.371a7373aa9cbp+0, 0x1.3a7db34e59ff7p+0, 0x1.3dea64c123422p+0, 0x1.4160a21f72e2ap+0, 0x1.44e086061892dp+0,
    0x1.486a2b5c13cd0p+0, 0x1.4bfdad5362a27p+0, 0x1.4f9b2769d2ca7p+0, 0x1.5342b569d4f82p+0, 0x1.56f4736b527dap+0,
    0x1.5ab07dd485429p+0, 0x1.5e76f15ad2148p+0, 0x1.6247eb03a5585p+0, 0x1.6623882552225p+0, 0x1.6a09e667f3bcdp+0,
  };

  /// (2^r - 1) / r, lowest order first.
  constexpr Constants kExp2B =
    {0x1.62e42fefa39efp-1, 0x1.ebfbdff82c58fp-3, 0x1.c6b08d704a0c0p-5, 0x1.3b2ab6fba4e77p-7, 0x1.5d87fe78a6731p-10};

  static_assert(
    sizeof(kExp2B) == kTableAlignment,
    "Each kernel's constants must fill cache lines of their own (docs/X87_MATH.md, Compiler settings)"
  );
  static_assert(std::size(kExp2) == 65, "The kernel indexes this table without a check");

  /// fldl2e as a double, within 2^-54 of the register's constant.
  constexpr Constant kL2e = {static_cast<double>(detail::kFldL2eSignificand) * 0x1p-63};

  /**
   * @brief 2^f within 2^-51, relative, for |f| <= 1/2 with at most 24 bits.
   *
   * `j` is the integer nearest 64 f, or nearest 64 times the value f was rounded from: the caller has that
   * one earlier, so the table is read while f is still being rounded. |f - j / 64| <= 1/128 + 2^-26.
   */
  [[nodiscard, gnu::always_inline]] inline double Exp2(
    const double f,
    const double j
  ) noexcept
  {
    const double r = f - j * 0x1p-6; // exact
    const double power = kExp2[static_cast<int>(j) + 32];
    const double r2 = r * r;
    const double high = Fma(r2, kExp2B[4], Fma(kExp2B[3], r, kExp2B[2]));
    return Fma(power * r, Fma(r2, high, Fma(kExp2B[1], r, kExp2B[0])), power);
  }
} // namespace fa::x87::fast
