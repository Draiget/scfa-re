// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// The checks of the simulation per water of a map with water bodies that need no GPU: the shore fields per domain
// against a brute-force reference, the fetch of small lakes, the window centre on several levels. The checks that run
// the compute shader are in the water lab (tools/watersimlab.py domains, docs/graphics/WATER_SIMULATION.md). Pure C++,
// no engine objects.

#include <gtest/gtest.h>

// The checks themselves are shared with the water lab (tools/watersimlab/domains_cpu.h), which also runs them next to
// the GPU checks; the code they run is the engine's (ShoreField.h, WaterDomains.h, WaterSourceGate.h), not a copy.
#include "../../tools/watersimlab/domains_cpu.h"

TEST(
  WaterDomains,
  CpuChecks
)
{
  domains::Check check;
  RunDomainsCpu(check);
  EXPECT_GT(check.ok, 0);
  EXPECT_EQ(check.failed, 0);
}

TEST(
  WaterDomains,
  CloseViewUsesTheDistanceToTheLake
)
{
  // At this angle the sea plane (25) is well behind the raised lake. Over the low lake it is above the eye.
  const auto ground = [](float, float) {
    return 0.f;
  };
  for (const float level : {40.f, 10.f}) {
    const auto lake = [level](float, float, float& water) {
      water = level;
      return true;
    };
    float x = 0.f, z = 0.f, distance = 0.f;
    ASSERT_TRUE(
      moho::water::WaterWindowCentre(
        100.f, level + 10.f, 80.f, 0.f, -0.25f, std::sqrt(0.9375f), 6000.f, 8.f, ground, lake, x, z, &distance
      )
    );
    EXPECT_NEAR(distance, 40.f, 0.001f);
    EXPECT_NEAR(x, 100.f, 0.001f);
    EXPECT_NEAR(z, 80.f + 40.f * std::sqrt(0.9375f), 0.001f);
  }
}
