// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
// Host test of the sky's light on level ground from a cube map (src/moho/render/lighting/SkyIrradiance) and of the
// cube faces the DDS reader decodes for it (src/moho/render/lights/LightTexture DecodeDdsCubeFace), on synthetic files.

#include <array>
#include <cstdint>
#include <vector>

#include <gtest/gtest.h>

#include "moho/render/lighting/SkyIrradiance.h"
#include "moho/render/lights/LightTexture.h"

namespace
{
  void Put32(
    std::vector<std::uint8_t>& b,
    const std::size_t at,
    const std::uint32_t v
  )
  {
    for (int i = 0; i < 4; ++i) {
      b[at + i] = static_cast<std::uint8_t>(v >> (8 * i));
    }
  }

  // An uncompressed 32-bit cube map, `side` texels a face, one mip, each face one grey level (0..255).
  std::vector<std::uint8_t> Cube(
    const std::uint32_t side,
    const std::array<std::uint8_t, 6>& faces,
    const bool allFaces = true
  )
  {
    std::vector<std::uint8_t> b(128 + 6 * side * side * 4, 0);
    Put32(b, 0, 0x20534444u); // "DDS "
    Put32(b, 4, 124);
    Put32(b, 8, 0x1 | 0x2 | 0x4 | 0x1000); // caps, height, width, pixel format
    Put32(b, 12, side);
    Put32(b, 16, side);
    Put32(b, 28, 1);
    Put32(b, 76, 32);
    Put32(b, 80, 0x40 | 0x1); // RGB with alpha
    Put32(b, 88, 32);
    Put32(b, 92, 0x00FF0000u);
    Put32(b, 96, 0x0000FF00u);
    Put32(b, 100, 0x000000FFu);
    Put32(b, 104, 0xFF000000u);
    Put32(b, 108, 0x1000 | 0x8); // texture, complex
    Put32(b, 112, 0x200 | (allFaces ? 0xFC00u : 0x0400u));
    for (int f = 0; f < 6; ++f) {
      for (std::uint32_t i = 0; i < side * side; ++i) {
        const std::size_t at = 128 + (static_cast<std::size_t>(f) * side * side + i) * 4;
        b[at + 0] = faces[f];
        b[at + 1] = faces[f];
        b[at + 2] = faces[f];
        b[at + 3] = 255;
      }
    }
    return b;
  }
} // namespace

TEST(
  SkyIrradiance,
  CubeFacesDecodeInTheirOrder
)
{
  const std::vector<std::uint8_t> file = Cube(4, {10, 20, 30, 40, 50, 60});
  for (int face = 0; face < 6; ++face) {
    moho::lights::Rgba8Image image;
    ASSERT_TRUE(moho::lights::DecodeDdsCubeFace(file.data(), file.size(), 16, face, image)) << face;
    EXPECT_EQ(image.width, 4u);
    EXPECT_EQ(image.rgba[0], 10 + 10 * face) << face;
  }
  moho::lights::Rgba8Image image;
  // the plain reader still refuses a cube map, the face reader a plain texture or a cube missing faces
  EXPECT_FALSE(moho::lights::DecodeDds(file.data(), file.size(), 16, image));
  EXPECT_FALSE(moho::lights::DecodeDdsCubeFace(file.data(), file.size(), 16, 6, image));
  const std::vector<std::uint8_t> partial = Cube(4, {10, 20, 30, 40, 50, 60}, false);
  EXPECT_FALSE(moho::lights::DecodeDdsCubeFace(partial.data(), partial.size(), 16, 0, image));
  // a truncated file
  EXPECT_FALSE(moho::lights::DecodeDdsCubeFace(file.data(), file.size() - 8, 16, 5, image));
}

TEST(
  SkyIrradiance,
  AnEvenSkyGivesItsOwnLinearLight
)
{
  const std::vector<std::uint8_t> file = Cube(8, {128, 128, 128, 128, 128, 128});
  float rgb[3];
  ASSERT_TRUE(moho::lighting::SkyIrradianceFromCube(file.data(), file.size(), rgb));
  const float expected = 0.2195f; // (128 / 255) ^ 2.2
  for (const float c : rgb) {
    EXPECT_NEAR(c, expected, 0.002f);
  }
}

TEST(
  SkyIrradiance,
  OnlyTheUpperHalfLightsLevelGround
)
{
  // a black ground (-Y) changes nothing; a white zenith (+Y) counts more than a white horizon (+X)
  float even[3];
  const std::vector<std::uint8_t> whiteAbove = Cube(8, {255, 255, 255, 0, 255, 255});
  ASSERT_TRUE(moho::lighting::SkyIrradianceFromCube(whiteAbove.data(), whiteAbove.size(), even));
  EXPECT_NEAR(even[0], 1.0f, 0.001f);

  float zenith[3];
  float horizon[3];
  const std::vector<std::uint8_t> top = Cube(8, {0, 0, 255, 0, 0, 0});
  const std::vector<std::uint8_t> side = Cube(8, {255, 0, 0, 0, 0, 0});
  ASSERT_TRUE(moho::lighting::SkyIrradianceFromCube(top.data(), top.size(), zenith));
  ASSERT_TRUE(moho::lighting::SkyIrradianceFromCube(side.data(), side.size(), horizon));
  EXPECT_GT(zenith[0], 0.4f);
  EXPECT_LT(horizon[0], 0.2f);
  EXPECT_NEAR(zenith[0] + 4.0f * horizon[0], 1.0f, 0.01f); // the zenith and the four sides make up the half-sphere
}

TEST(
  SkyIrradiance,
  NotACubeMapIsRefused
)
{
  std::vector<std::uint8_t> file = Cube(4, {1, 2, 3, 4, 5, 6});
  file[112] = 0; // caps2: no cube map
  file[113] = 0;
  float rgb[3] = {7, 7, 7};
  EXPECT_FALSE(moho::lighting::SkyIrradianceFromCube(file.data(), file.size(), rgb));
  EXPECT_EQ(rgb[0], 0.0f);
}
