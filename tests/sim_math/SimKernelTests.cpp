// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Added in our engine implementation (sim_SseIntRounding): the SSE conversions against the x87 ones they replace,
// bit for bit, on every 251st float bit pattern and on edge values. SCFA_SSEINT_STRIDE=1 walks all 2^32 patterns,
// and SCFA_SSEINT_PART=<k>/<n> the k-th of n equal parts of them, for n runs side by side.
// And sim_FmaMath: the functions it turns give the same bits with it on and off, on an Intel processor.

#include "legacy/math/X87Math.h"

#include <gtest/gtest.h>

#if SCFA_ARCH_X87 && SCFA_PLATFORM_WINDOWS
#include <intrin.h>
#elif SCFA_ARCH_X87
#include <cpuid.h>
#endif

#include <bit>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iterator>
#include <limits>

namespace
{
  struct ScopedSwitch
  {
    bool& mFlag;
    bool mSaved;
    ScopedSwitch(
      bool& flag,
      const bool value
    )
      : mFlag(flag)
      , mSaved(flag)
    {
      mFlag = value;
    }
    ~ScopedSwitch()
    {
      mFlag = mSaved;
    }
  };

  /// Whether the x87 unit is Intel's: the reference of the simulation's math, which AMD's differs from in last bits.
  [[nodiscard]] bool IsIntelProcessor()
  {
    char vendor[13] = {};
#if SCFA_ARCH_X87 && SCFA_PLATFORM_WINDOWS
    int regs[4] = {};
    __cpuid(regs, 0);
    std::memcpy(vendor, &regs[1], 4);
    std::memcpy(vendor + 4, &regs[3], 4);
    std::memcpy(vendor + 8, &regs[2], 4);
#elif SCFA_ARCH_X87
    unsigned regs[4] = {};
    (void)__get_cpuid(0, &regs[0], &regs[1], &regs[2], &regs[3]);
    std::memcpy(vendor, &regs[1], 4);
    std::memcpy(vendor + 4, &regs[3], 4);
    std::memcpy(vendor + 8, &regs[2], 4);
#endif
    return std::strcmp(vendor, "GenuineIntel") == 0;
  }

  /// Every function that sim_FmaMath turns, at one float and with the operands the game gives the others.
  struct MathResults
  {
    float floats[24];
    double doubles[8];
  };

  MathResults Compute(
    const float x,
    const bool fused
  )
  {
    const ScopedSwitch scoped(fa::gFmaMath.wanted, fused);
    const fa::SineCosine both = fa::SinCosX87(x);
    const auto wide = static_cast<double>(x);
    float blend[4] = {};
    const float from[4] = {0.5f, 0.5f, -0.5f, 0.5f};
    const float to[4] = {0.1f, 0.7f, 0.7f, -0.1f};
    fa::SlerpSphericalBlend(blend, from, to, x, 0.25f, 0.75f);
    return {
      .floats =
        {fa::sinf(x),
         fa::cosf(x),
         both.sine,
         both.cosine,
         fa::tanf(x),
         fa::atanf(x),
         fa::atan2f(x, 0.37f),
         fa::atan2f(-2.5f, x),
         fa::acosf(x),
         fa::AsinfX87(x),
         fa::Atan2Difference(x, 1.0f, 2.0f, 3.0f),
         fa::Atan2Plus(x, 1.5f, 0.3f),
         fa::SinTimesCos(x, 0.4f),
         fa::CosTimesCos(x, x * 0.5f),
         fa::SinOfProductTimes(x, 0.5f, 2.0f),
         fa::IntrinsicExp(x),
         fa::IntrinsicLn(x),
         fa::IntrinsicLog10(x),
         fa::IntrinsicLnQuotient(x, 10.0),
         fa::ScaledLnQuotient(x, 3.0f, 2.0f),
         blend[0],
         blend[1],
         blend[2],
         blend[3]},
      .doubles = {
        fa::acos(wide),
        fa::asin(wide),
        fa::pow(wide, 2.0),
        fa::pow(wide, 0.5),
        fa::pow(2.0, wide),
        fa::pow(wide, wide),
        fa::fmod(wide, 3.7),
        fa::fmod(1000.3, wide)
      }
    };
  }

  struct IntResults
  {
    std::int32_t round;
    std::int32_t floor;
    std::int32_t ceil;
    std::int32_t truncated;
  };

  IntResults Convert(
    const float value,
    const bool sse
  )
  {
    const ScopedSwitch scoped(fa::gSseIntRounding, sse);
    return {fa::RoundToInt(value), fa::FloorToIntX87(value), fa::CeilToIntX87(value), fa::TruncateToInt(value)};
  }

  void ExpectSameConversion(
    const std::uint32_t bits
  )
  {
    const float value = std::bit_cast<float>(bits);
    const IntResults x87 = Convert(value, false);
    const IntResults sse = Convert(value, true);
    ASSERT_EQ(x87.round, sse.round) << "RoundToInt of 0x" << std::hex << bits;
    ASSERT_EQ(x87.floor, sse.floor) << "FloorToIntX87 of 0x" << std::hex << bits;
    ASSERT_EQ(x87.ceil, sse.ceil) << "CeilToIntX87 of 0x" << std::hex << bits;
    ASSERT_EQ(x87.truncated, sse.truncated) << "TruncateToInt of 0x" << std::hex << bits;
    // The cast, from integer arithmetic on the bits: no conversion instruction takes part.
    const std::uint32_t magnitude = bits & 0x7FFFFFFFu;
    const int exponent = static_cast<int>(magnitude >> 23) - 127;
    std::int64_t expected = std::numeric_limits<std::int32_t>::min();
    if (exponent < 0) {
      expected = 0;
    } else if (exponent < 31) {
      const std::int64_t mantissa = (magnitude & 0x7FFFFFu) | 0x800000u;
      const std::int64_t whole = exponent >= 23 ? mantissa << (exponent - 23) : mantissa >> (23 - exponent);
      expected = (bits >> 31) != 0u ? -whole : whole;
    }
    ASSERT_EQ(sse.truncated, expected) << "TruncateToInt of 0x" << std::hex << bits;
  }
} // namespace

TEST(
  SimKernels,
  SseIntRoundingMatchesX87
)
{
  const float edges[] = {
    0.0f,
    -0.0f,
    0.5f,
    -0.5f,
    1.5f,
    -1.5f,
    2.5f,
    -2.5f,
    0.49999997f,
    -0.49999997f,
    8388607.5f,
    -8388607.5f,
    16777216.0f,
    2147483520.0f,
    -2147483520.0f,
    2147483648.0f,
    -2147483648.0f,
    4294967296.0f,
    -4294967296.0f,
    std::numeric_limits<float>::infinity(),
    -std::numeric_limits<float>::infinity(),
    std::numeric_limits<float>::quiet_NaN(),
    -std::numeric_limits<float>::quiet_NaN(),
    std::numeric_limits<float>::denorm_min(),
    -std::numeric_limits<float>::denorm_min(),
    std::numeric_limits<float>::max(),
    -std::numeric_limits<float>::max()
  };
  for (const float edge : edges) {
    ExpectSameConversion(std::bit_cast<std::uint32_t>(edge));
  }
  std::uint64_t stride = 251u;
  if (const char* const env = std::getenv("SCFA_SSEINT_STRIDE"); env != nullptr && std::atoi(env) > 0) {
    stride = static_cast<std::uint64_t>(std::atoi(env));
  }
  std::uint64_t first = 0u;
  std::uint64_t end = 0x100000000ull;
  if (const char* const env = std::getenv("SCFA_SSEINT_PART"); env != nullptr) {
    char* rest = nullptr;
    const std::uint64_t part = std::strtoul(env, &rest, 10);
    const std::uint64_t parts = *rest == '/' ? std::strtoul(rest + 1, nullptr, 10) : 0u;
    ASSERT_TRUE(part >= 1u && part <= parts) << env;
    first = end / parts * (part - 1u);
    end = part == parts ? end : end / parts * part;
  }
  for (std::uint64_t bits = first; bits < end; bits += stride) {
    ExpectSameConversion(static_cast<std::uint32_t>(bits));
  }
}

// sim_FmaMath: the fast paths give an Intel x87 unit's bits, so on an Intel processor the switch changes no result of
// the functions it turns. Every case of every routine: scfa_x87_fma_check. On another processor the unit itself rounds
// some last bits in another way, and scfa_x87_fma_tests compares the fast paths with the model there.
TEST(
  SimKernels,
  FmaMathMatchesAnIntelX87Unit
)
{
  if (!fa::gFmaMath.usable) {
    GTEST_SKIP() << "this build has no fast paths, or this processor no fused multiply-add";
  }
  if (!IsIntelProcessor()) {
    GTEST_SKIP() << "the x87 unit of this processor is not the reference";
  }
  ASSERT_TRUE(fa::gFmaMath.wanted) << "sim_FmaMath is on by default";
  for (std::uint64_t bits = 0u; bits <= 0xFFFFFFFFull; bits += 4099u) {
    const float value = std::bit_cast<float>(static_cast<std::uint32_t>(bits));
    const MathResults unit = Compute(value, false);
    const MathResults fused = Compute(value, true);
    for (std::size_t i = 0; i < std::size(unit.floats); ++i) {
      ASSERT_EQ(std::bit_cast<std::uint32_t>(unit.floats[i]), std::bit_cast<std::uint32_t>(fused.floats[i]))
        << "float function " << i << " of 0x" << std::hex << bits;
    }
    for (std::size_t i = 0; i < std::size(unit.doubles); ++i) {
      ASSERT_EQ(std::bit_cast<std::uint64_t>(unit.doubles[i]), std::bit_cast<std::uint64_t>(fused.doubles[i]))
        << "double function " << i << " of 0x" << std::hex << bits;
    }
  }
}
