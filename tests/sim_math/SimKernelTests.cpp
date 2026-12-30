// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Added in our engine implementation (sim_SseIntRounding): the SSE conversions against the x87 ones they replace,
// bit for bit, on every 251st float bit pattern and on edge values. SCFA_SSEINT_STRIDE=1 walks all 2^32 patterns,
// and SCFA_SSEINT_PART=<k>/<n> the k-th of n equal parts of them, for n runs side by side.

#include "legacy/math/X87Math.h"

#include <gtest/gtest.h>

#include <bit>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>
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
