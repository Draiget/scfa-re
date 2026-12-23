// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Host tests of ren_HiddenUnits' decisions that need no device (src/moho/render/HiddenUnitsShader.h): which materials
// count as units, and the constants the pass hands its shader.

#include <gtest/gtest.h>

#include "moho/render/HiddenUnitsShader.h"

namespace
{
  // A left-handed perspective projection's depth terms for a near plane at 1 and a far plane at 1000.
  constexpr float kZScale = 1000.0f / 999.0f;
  constexpr float kZOffset = -1000.0f / 999.0f;
} // namespace

TEST(
  HiddenUnits,
  OnlyUnitMaterialsCount
)
{
  EXPECT_TRUE(moho::IsUnitCartographicTechnique("CartographicUnit"));
  EXPECT_TRUE(moho::IsUnitCartographicTechnique("CartographicBuild"));
  // trees, rocks and wrecks; shield bubbles; order markers; the placement preview; a material with no strategic drawing
  EXPECT_FALSE(moho::IsUnitCartographicTechnique("CartographicFeature"));
  EXPECT_FALSE(moho::IsUnitCartographicTechnique("CartographicShield"));
  EXPECT_FALSE(moho::IsUnitCartographicTechnique("CartographicFeedback"));
  EXPECT_FALSE(moho::IsUnitCartographicTechnique("CartographicPlace"));
  EXPECT_FALSE(moho::IsUnitCartographicTechnique(""));
}

TEST(
  HiddenUnits,
  ConstantsCarryTheProjectionAndTheView
)
{
  const moho::HiddenUnitsConstants constants =
    moho::MakeHiddenUnitsConstants(kZScale, kZOffset, 1.0f, 0.0f, 2, 1.5f, 960, 0, 960, 1080);
  EXPECT_FLOAT_EQ(constants.depth[0], kZScale);
  EXPECT_FLOAT_EQ(constants.depth[1], kZOffset);
  EXPECT_FLOAT_EQ(constants.depth[2], 1.0f);
  EXPECT_FLOAT_EQ(constants.depth[3], 0.0f);
  EXPECT_FLOAT_EQ(constants.margin[0], 1.5f);
  // the last pixel of the view, not the one past it: the shader clamps its neighbour reads to these
  EXPECT_FLOAT_EQ(constants.view[0], 960.0f);
  EXPECT_FLOAT_EQ(constants.view[1], 0.0f);
  EXPECT_FLOAT_EQ(constants.view[2], 1919.0f);
  EXPECT_FLOAT_EQ(constants.view[3], 1079.0f);
}

TEST(
  HiddenUnits,
  ANegativeBiasIsNoMargin
)
{
  const moho::HiddenUnitsConstants constants =
    moho::MakeHiddenUnitsConstants(kZScale, kZOffset, 1.0f, 0.0f, 1, -3.0f, 0, 0, 64, 64);
  EXPECT_FLOAT_EQ(constants.margin[0], 0.0f);
}

TEST(
  HiddenUnits,
  OutlineHasNoFillAndSilhouetteHasBoth
)
{
  const moho::HiddenUnitsConstants outline =
    moho::MakeHiddenUnitsConstants(kZScale, kZOffset, 1.0f, 0.0f, 1, 1.0f, 0, 0, 64, 64);
  EXPECT_FLOAT_EQ(outline.look[1], 0.0f);
  EXPECT_GT(outline.look[2], 0.5f);
  const moho::HiddenUnitsConstants silhouette =
    moho::MakeHiddenUnitsConstants(kZScale, kZOffset, 1.0f, 0.0f, 2, 1.0f, 0, 0, 64, 64);
  EXPECT_GT(silhouette.look[1], 0.0f);
  EXPECT_LT(silhouette.look[1], silhouette.look[2]);
  // a level past the last one draws as the last one
  const moho::HiddenUnitsConstants beyond =
    moho::MakeHiddenUnitsConstants(kZScale, kZOffset, 1.0f, 0.0f, 7, 1.0f, 0, 0, 64, 64);
  EXPECT_FLOAT_EQ(beyond.look[1], silhouette.look[1]);
}

// Without the ground's heights the shader skips its ground test; with them it gets the way back to the world.
TEST(
  HiddenUnits,
  TheGroundTestIsOffUntilItsHeightsAreSet
)
{
  moho::HiddenUnitsConstants constants =
    moho::MakeHiddenUnitsConstants(kZScale, kZOffset, 1.0f, 0.0f, 2, 1.0f, 0, 0, 64, 64);
  EXPECT_FLOAT_EQ(constants.field[0], 0.0f);
  float toWorld[16];
  for (int i = 0; i < 16; ++i) {
    toWorld[i] = static_cast<float>(i + 1);
  }
  const float eye[3] = {10.0f, 20.0f, 30.0f};
  moho::SetHiddenUnitsGround(constants, toWorld, eye, 257, 513, 0);
  EXPECT_FLOAT_EQ(constants.field[0], 257.0f);
  EXPECT_FLOAT_EQ(constants.field[1], 513.0f);
  EXPECT_FLOAT_EQ(constants.field[2], 1.0f); // a stride of 0 would divide by zero in the shader
  EXPECT_FLOAT_EQ(constants.eye[1], 20.0f);
  EXPECT_FLOAT_EQ(constants.inverseViewProjection[0], 1.0f);
  EXPECT_FLOAT_EQ(constants.inverseViewProjection[15], 16.0f);
}

// The option starts on, as the shape with its outline.
TEST(
  HiddenUnits,
  TheDefaultLevelIsTheSilhouette
)
{
  EXPECT_EQ(moho::kHiddenUnitsDefaultLevel, 2);
  const moho::HiddenUnitsLook look = moho::HiddenUnitsLookFor(moho::kHiddenUnitsDefaultLevel);
  EXPECT_GT(look.fillAlpha, 0.0f);
  EXPECT_GT(look.lineAlpha, look.fillAlpha);
}

TEST(
  HiddenUnits,
  TheLineWidensWithTheViewsHeight
)
{
  EXPECT_EQ(moho::HiddenUnitsLineReach(8), 1);
  EXPECT_EQ(moho::HiddenUnitsLineReach(720), 1);
  EXPECT_EQ(moho::HiddenUnitsLineReach(1080), 1);
  EXPECT_EQ(moho::HiddenUnitsLineReach(1440), 1);
  EXPECT_EQ(moho::HiddenUnitsLineReach(2160), 2);
}
