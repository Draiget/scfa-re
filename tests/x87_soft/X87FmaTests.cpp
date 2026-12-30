// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Added in our engine implementation (sim_FmaMath): the routines of legacy/math/X87Fma.h give the bits of the software
// x87's model and of an Intel x87 unit. The model runs on any processor, so these tests need the fused multiply-add
// and nothing else of the machine. Every case of every set: scfa_x87_fma_check
// (https://github.com/Draiget/scfa-re/blob/master/docs/development/X87_MATH.md#checks).
#include "X87Cases.h"
#include "X87FmaTable.h"

#include <gtest/gtest.h>

#include <bit>
#include <cmath>
#include <cstdint>
#include <limits>
#include <map>
#include <string>
#include <string_view>

using namespace x87_reference;
namespace fma = fa::x87::fma;

namespace
{
  // tests/x87_reference/hard-cases.txt as a string literal: cmake/ScfaX87.cmake writes the header.
  constexpr std::string_view kHardCases =
#include <x87-hard-cases.inc>
    ;

  [[nodiscard]] std::uint64_t Mix(
    std::uint64_t value
  ) noexcept
  {
    value = (value ^ (value >> 30)) * 0xBF58476D1CE4E5B9ull;
    value = (value ^ (value >> 27)) * 0x94D049BB133111EBull;
    return value ^ (value >> 31);
  }

  /// Every test needs the instruction: a processor without it takes the x87 unit (legacy/math/X87Math.cpp).
  class X87Fma : public testing::Test
  {
  protected:
    void SetUp() override
    {
      if (!fma::Usable()) {
        GTEST_SKIP() << "this processor has no fused multiply-add";
      }
    }
  };

  TEST_F(
    X87Fma,
    HardCasesGiveIntelsBits
  )
  {
    std::string error;
    const auto cases = ParseHardCases(kHardCases, error);
    ASSERT_TRUE(cases) << error;
    const Implementation fused = FmaImplementation();
    std::map<std::string_view, int> compared;
    for (const HardCase& hard : *cases) {
      const Routine& routine = *hard.routine;
      if (!IsFmaRoutine(routine)) {
        continue;
      }
      ASSERT_TRUE(hard.recorded) << routine.name;
      ++compared[routine.name];
      Outputs out{};
      routine.evaluate(fused, hard.in, out);
      EXPECT_TRUE(std::equal(out.begin(), out.begin() + routine.outputs.size(), hard.out.begin()))
        << routine.name << ' ' << Describe(routine, hard.in) << ": Intel " << Hex(routine.outputs, hard.out)
        << ", fused " << Hex(routine.outputs, out);
    }
    for (const Routine& routine : Routines()) {
      if (IsFmaRoutine(routine)) {
        EXPECT_GT(compared[routine.name], 0) << routine.name << " has no hard case";
      }
    }
  }

  // A sample of every set of the full check, also where a fast path declines and the routine falls back.
  TEST_F(
    X87Fma,
    EverySetGivesTheModelsBits
  )
  {
    const Implementation fused = FmaImplementation();
    int sets = 0;
    for (const CaseSet& set : CaseSets()) {
      if (!IsFmaRoutine(*set.routine)) {
        continue;
      }
      ++sets;
      const Routine& routine = *set.routine;
      std::uint64_t compared = 0;
      int different = 0;
      const auto compare = [&](const Inputs& in) {
        Outputs model{};
        Outputs out{};
        routine.evaluate(kSoftware, in, model);
        routine.evaluate(fused, in, out);
        ++compared;
        if (model != out && ++different <= 3) {
          ADD_FAILURE() << set.name << ' ' << Describe(routine, in) << ": the model " << Hex(routine.outputs, model)
                        << ", fused " << Hex(routine.outputs, out);
        }
      };
      if (set.IsIndexed()) {
        const std::uint64_t all = set.blocks * set.casesPerBlock;
        Inputs in{};
        for (std::uint64_t i = 0; i < 20'000; ++i) {
          set.Form(Mix(i) % all, in);
          compare(in);
        }
      } else {
        // A set of pairs forms its cases a block at a time, and many blocks have none.
        for (std::uint32_t block = 0; block < set.blocks && compared < 5'000; block += 1 + set.blocks / 16) {
          ForEachCase(set, block, compare);
        }
      }
      EXPECT_GT(compared, 0u) << set.name;
      EXPECT_EQ(different, 0) << set.name;
    }
    EXPECT_GE(sets, 22);
  }

  // No set holds these three: each must equal the routines that the sets do hold.
  TEST_F(
    X87Fma,
    PairsAndFloatArcsEqualTheirParts
  )
  {
    for (std::uint64_t bits = 0; bits <= 0xFFFFFFFFull; bits += 6007) {
      const float x = std::bit_cast<float>(static_cast<std::uint32_t>(bits));
      const fma::SineCosine both = fma::SinCosf(x);
      ASSERT_EQ(std::bit_cast<std::uint32_t>(both.sine), std::bit_cast<std::uint32_t>(fma::Sinf(x))) << bits;
      ASSERT_EQ(std::bit_cast<std::uint32_t>(both.cosine), std::bit_cast<std::uint32_t>(fma::Cosf(x))) << bits;
      if (x >= -1.0f && x <= 1.0f) {
        const auto acos = static_cast<float>(fma::Acos(static_cast<double>(x)));
        const auto asin = static_cast<float>(fma::Asin(static_cast<double>(x)));
        ASSERT_EQ(std::bit_cast<std::uint32_t>(fma::Acosf(x)), std::bit_cast<std::uint32_t>(acos)) << bits;
        ASSERT_EQ(std::bit_cast<std::uint32_t>(fma::Asinf(x)), std::bit_cast<std::uint32_t>(asin)) << bits;
      }
    }
  }

  // fmod is exact by the C standard, so the fused remainder has one right answer: the C library's.
  TEST_F(
    X87Fma,
    SmallRemaindersAreExact
  )
  {
    const auto expectSame = [](const double x, const double y) {
      double remainder = 0.0;
      if (fma::SmallRemainder(x, y, remainder)) {
        EXPECT_EQ(std::bit_cast<std::uint64_t>(remainder), std::bit_cast<std::uint64_t>(std::fmod(x, y)))
          << std::hexfloat << x << ", " << y;
        return true;
      }
      return false;
    };
    constexpr double kInfinity = std::numeric_limits<double>::infinity();
    constexpr double kNaN = std::numeric_limits<double>::quiet_NaN();
    for (const double x : {1.5, -1.5, 0x1p-1074, -0x1.fffffffffffffp1023}) {
      EXPECT_TRUE(expectSame(x, kInfinity));
      EXPECT_TRUE(expectSame(x, -kInfinity));
      EXPECT_TRUE(expectSame(x, x)); // no remainder, with x's sign
      EXPECT_FALSE(expectSame(x, 0.0));
      EXPECT_FALSE(expectSame(x, kNaN));
      EXPECT_FALSE(expectSame(kNaN, x));
      EXPECT_FALSE(expectSame(kInfinity, x));
      EXPECT_FALSE(expectSame(0.0, x));
    }
    EXPECT_TRUE(expectSame(1.5, 0.1)); // 15 by the rounded quotient, 14 and a remainder in truth
    EXPECT_TRUE(expectSame(0x1p-1022 + 0x1p-1074, 0x1p-1022)); // a denormal remainder
    EXPECT_TRUE(expectSame(0x1p53 - 1.0, 1.0));
    EXPECT_FALSE(expectSame(0x1p53, 1.0));
    std::uint64_t roundedUp = 0;
    for (std::uint64_t i = 0; i < 2'000'000 && !HasFailure(); ++i) {
      const std::uint64_t random = Mix(i + 1);
      const std::uint64_t other = Mix(random);
      const double y =
        std::ldexp(1.0 + std::ldexp(static_cast<double>(random >> 12), -52), static_cast<int>(random % 2044) - 1022);
      const double multiple = y * static_cast<double>(1 + (other >> (12 + other % 52)));
      const double below = std::nextafter(multiple, 0.0);
      if (std::isfinite(multiple)) {
        roundedUp += std::trunc(below / y) * y > below;
        expectSame(below, y);
        expectSame(-below, y);
        expectSame(multiple, -y);
      }
      expectSame(std::bit_cast<double>(random), std::bit_cast<double>(other));
      expectSame(
        static_cast<double>(std::bit_cast<float>(static_cast<std::uint32_t>(random))),
        std::bit_cast<float>(static_cast<std::uint32_t>(other))
      );
    }
    EXPECT_GT(roundedUp, 1000u) << "the quotients that round up are not reached";
  }
} // namespace
