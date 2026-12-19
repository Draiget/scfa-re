// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include <gtest/gtest.h>

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "moho/ui/UiVecPack.h"
#include "moho/ui/UiVecSvg.h"

// Added in our engine implementation: the SVG compiler for pictures made while the game runs, against what
// tools/ui-vec/vecpack.py makes of the same documents (tools/ui-vec/test_vecpack.py has the same cases).
namespace
{
  std::string Svg(
    const std::string& body,
    const std::string& viewBox = "0 0 24 24"
  )
  {
    return "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"" + viewBox + "\">" + body + "</svg>";
  }

  moho::UiVecCompiled Compile(
    const std::string& text
  )
  {
    auto compiled = moho::UiVecCompileSvg(text, "test");
    EXPECT_TRUE(compiled.has_value()) << (compiled ? std::string() : compiled.error());
    return compiled ? std::move(*compiled) : moho::UiVecCompiled{};
  }

  bool IsMarker(
    const moho::UiVecQuadD& q
  )
  {
    return q.p[0] == q.p[1] && q.p[1] == q.p[2];
  }

  // the picture as a one-picture pack, as the GPU would read it
  moho::UiVecPack PackOf(
    moho::UiVecCompiled picture
  )
  {
    std::vector<std::pair<std::string, moho::UiVecCompiled>> pictures;
    pictures.emplace_back("p", std::move(picture));
    auto bytes = moho::UiVecBuildPack(pictures);
    EXPECT_TRUE(bytes.has_value());
    moho::UiVecPack pack;
    std::string why;
    EXPECT_TRUE(pack.Load(bytes ? std::move(*bytes) : std::vector<std::uint8_t>{}, why)) << why;
    return pack;
  }
} // namespace

TEST(
  UiVecSvg,
  FillsARectWithItsFourSidesAndSolidPaint
)
{
  const moho::UiVecCompiled c = Compile(Svg("<rect x=\"2\" y=\"3\" width=\"10\" height=\"8\" fill=\"#ff0000\"/>"));
  ASSERT_EQ(c.layers.size(), 1u);
  EXPECT_EQ(c.layers[0].kind, moho::UiVecLayerKind::FillNonZero);
  EXPECT_EQ(c.layers[0].quads.size(), 4u);
  EXPECT_DOUBLE_EQ(c.layers[0].bounds[0], 2.0);
  EXPECT_DOUBLE_EQ(c.layers[0].bounds[3], 11.0);
  ASSERT_EQ(c.paints.size(), 1u);
  EXPECT_EQ(c.paints[0].color0, 0xffff0000u);
  EXPECT_DOUBLE_EQ(c.viewBox[2], 24.0);
}

TEST(
  UiVecSvg,
  AppliesGroupTransformsAndScalesStrokeWidth
)
{
  const moho::UiVecCompiled c = Compile(Svg(
    "<g transform=\"translate(10 2) scale(2)\"><path d=\"M0 0L1 0\" stroke=\"#fff\" stroke-width=\"1\" "
    "stroke-linecap=\"round\" fill=\"none\"/></g>"
  ));
  ASSERT_EQ(c.layers.size(), 1u);
  EXPECT_EQ(c.layers[0].kind, moho::UiVecLayerKind::Stroke);
  EXPECT_DOUBLE_EQ(c.layers[0].halfWidth, 1.0);
  ASSERT_EQ(c.layers[0].quads.size(), 1u);
  EXPECT_DOUBLE_EQ(c.layers[0].quads[0].p[0].x, 10.0);
  EXPECT_DOUBLE_EQ(c.layers[0].quads[0].p[2].x, 12.0);
}

TEST(
  UiVecSvg,
  OpenStrokeEndsFollowLinecapWithMarkers
)
{
  const moho::UiVecCompiled butt = Compile(Svg("<path d=\"M2 10H20V18\" stroke=\"#fff\" fill=\"none\"/>"));
  ASSERT_EQ(butt.layers.size(), 1u);
  EXPECT_EQ(butt.layers[0].kind, moho::UiVecLayerKind::StrokeButt);
  ASSERT_EQ(butt.layers[0].quads.size(), 4u);
  EXPECT_TRUE(IsMarker(butt.layers[0].quads.front()));
  EXPECT_TRUE(IsMarker(butt.layers[0].quads.back()));

  const moho::UiVecCompiled shut =
    Compile(Svg("<rect x=\"2\" y=\"2\" width=\"10\" height=\"10\" fill=\"none\" stroke=\"#fff\"/>"));
  EXPECT_EQ(shut.layers[0].quads.size(), 4u);
  const moho::UiVecCompiled square =
    Compile(Svg("<path d=\"M2 10H20\" stroke=\"#fff\" stroke-linecap=\"square\" fill=\"none\"/>"));
  EXPECT_EQ(square.layers[0].kind, moho::UiVecLayerKind::StrokeSquare);
}

TEST(
  UiVecSvg,
  StrokeEndsDrawFlatRoundOrSquare
)
{
  // a 4-unit-wide line from x 4 to 20 at y 12; 2 units before its start
  const auto before = [](const char* cap) {
    const moho::UiVecPack pack = PackOf(Compile(Svg(
      std::string("<path d=\"M4 12H20\" stroke=\"#fff\" stroke-width=\"4\" stroke-linecap=\"") + cap +
      "\" fill=\"none\"/>"
    )));
    const moho::UiVecPicture& picture = pack.Pictures()[0];
    const moho::UiVecLayer& layer = pack.Layers()[picture.mFirstLayer];
    return std::make_pair(
      moho::UiVecLayerDistance(pack, picture, layer, 3.0f, 12.0f),
      moho::UiVecLayerDistance(pack, picture, layer, 12.0f, 12.0f)
    );
  };
  const auto [butt, buttMiddle] = before("butt");
  const auto [round, roundMiddle] = before("round");
  const auto [square, squareMiddle] = before("square");
  EXPECT_NEAR(butt, 1.0f, 0.02f);    // flat at x 4: 1 unit outside
  EXPECT_NEAR(round, -1.0f, 0.02f);  // the round end reaches x 2
  EXPECT_NEAR(square, -1.0f, 0.02f); // the square end reaches x 2 too
  EXPECT_NEAR(buttMiddle, -2.0f, 0.02f);
  EXPECT_NEAR(roundMiddle, -2.0f, 0.02f);
  EXPECT_NEAR(squareMiddle, -2.0f, 0.02f);
}

TEST(
  UiVecSvg,
  GradientsKeepStopsAndOpacityGroupsAndBlur
)
{
  const moho::UiVecCompiled c = Compile(Svg(
    "<defs><linearGradient id=\"g\" x2=\"0\" y2=\"1\"><stop offset=\"0\" stop-color=\"#ff0000\"/>"
    "<stop offset=\"40%\" stop-color=\"#00ff00\" stop-opacity=\".5\"/><stop offset=\"1\" stop-color=\"#0000ff\"/>"
    "</linearGradient></defs><g opacity=\".5\" style=\"filter: blur(2)\"><rect width=\"10\" height=\"20\" "
    "fill=\"url(#g)\"/><circle cx=\"5\" cy=\"5\" r=\"2\" fill=\"#fff\" opacity=\".5\"/></g>"
  ));
  ASSERT_EQ(c.layers.size(), 2u);
  const moho::UiVecCompiledPaint& paint = c.paints[c.layers[0].paint];
  EXPECT_EQ(paint.kind, moho::UiVecPaintKind::Linear);
  ASSERT_EQ(paint.stops.size(), 3u);
  EXPECT_DOUBLE_EQ(paint.stops[1].first, 0.4);
  EXPECT_EQ(paint.stops[1].second, 0x8000ff00u);
  // the box's own height: the gradient runs top to bottom
  EXPECT_DOUBLE_EQ(paint.ends[3] - paint.ends[1], 20.0 + 2 * 6.0);
  EXPECT_EQ(c.layers[0].group, 1u);
  EXPECT_DOUBLE_EQ(c.layers[0].groupOpacity, 0.5);
  EXPECT_DOUBLE_EQ(c.layers[0].blur, 2.0);
  // the circle's own opacity stays its paint's; the group's applies once
  EXPECT_DOUBLE_EQ(c.paints[c.layers[1].paint].opacity, 0.5);
}

TEST(
  UiVecSvg,
  DashesCutTheLine
)
{
  const moho::UiVecCompiled c = Compile(
    Svg("<path d=\"M0 10H20\" stroke=\"#fff\" stroke-dasharray=\"4 2\" stroke-linecap=\"round\" fill=\"none\"/>")
  );
  // 0-4, 6-10, 12-16, 18-20
  ASSERT_EQ(c.layers[0].quads.size(), 4u);
  EXPECT_NEAR(c.layers[0].quads[1].p[0].x, 6.0, 1e-3);
}

TEST(
  UiVecSvg,
  ArcsAndRelativeCommandsAndCompactFlags
)
{
  const moho::UiVecCompiled c = Compile(Svg("<path d=\"m2 12a10 10 0 0120 0z\" fill=\"#fff\"/>"));
  ASSERT_EQ(c.layers.size(), 1u);
  // the half circle from 2,12 over the top to 22,12, then the closing line
  // control points sit a little outside the curve
  EXPECT_LT(c.layers[0].bounds[1], 2.05);
  EXPECT_GT(c.layers[0].bounds[1], 1.0);
  EXPECT_NEAR(c.layers[0].bounds[2], 22.0, 1e-9);
}

TEST(
  UiVecSvg,
  RefusesWhatItCannotDraw
)
{
  EXPECT_FALSE(moho::UiVecCompileSvg(Svg("<text>x</text>"), "t").has_value());
  EXPECT_FALSE(moho::UiVecCompileSvg(Svg("<path d=\"M0 0L5 5\" filter=\"url(#f)\"/>"), "t").has_value());
  EXPECT_FALSE(moho::UiVecCompileSvg(Svg("<rect width=\"4\" height=\"4\" fill=\"url(#scan)\"/>"), "t").has_value());
  EXPECT_FALSE(moho::UiVecCompileSvg(Svg("<rect width=\"4\" height=\"4\" fill=\"hsl(0,0%,0%)\"/>"), "t").has_value());
  EXPECT_FALSE(moho::UiVecCompileSvg(Svg("<path d=\"5 5L1 1\"/>"), "t").has_value());
  EXPECT_FALSE(moho::UiVecCompileSvg("<svg><path d=\"M0 0\"></svg>", "t").has_value());
  EXPECT_FALSE(moho::UiVecCompileSvg("<g/>", "t").has_value());
}

// Every design picture of the converter's pack (SCFA_VEC_COMPARE_PACK) compiled again from its file under
// SCFA_VEC_COMPARE_DIR: the same layers, paints and segments. Skipped unless both are set.
TEST(
  UiVecSvg,
  MatchesTheConverterOnItsPictures
)
{
  const char* const packPath = std::getenv("SCFA_VEC_COMPARE_PACK");
  const char* const dir = std::getenv("SCFA_VEC_COMPARE_DIR");
  if (!packPath || !dir) {
    GTEST_SKIP() << "SCFA_VEC_COMPARE_PACK and SCFA_VEC_COMPARE_DIR not set";
  }
  std::ifstream in(packPath, std::ios::binary);
  std::vector<std::uint8_t> bytes((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
  moho::UiVecPack reference;
  std::string why;
  ASSERT_TRUE(reference.Load(std::move(bytes), why)) << why;
  int compared = 0;
  int differing = 0;
  for (const moho::UiVecPicture& picture : reference.Pictures()) {
    const std::string name(reference.NameOf(picture));
    if (!name.starts_with("svg/")) {
      continue;
    }
    std::ifstream file(std::filesystem::path(dir) / name.substr(4), std::ios::binary);
    std::stringstream text;
    text << file.rdbuf();
    auto compiled = moho::UiVecCompileSvg(text.str(), name);
    ASSERT_TRUE(compiled.has_value()) << compiled.error();
    const moho::UiVecPack mine = PackOf(std::move(*compiled));
    const moho::UiVecPicture& own = mine.Pictures()[0];
    ++compared;
    std::string diff;
    if (own.mLayerCount != picture.mLayerCount) {
      diff = "layer count " + std::to_string(own.mLayerCount) + " vs " + std::to_string(picture.mLayerCount);
    }
    for (std::uint32_t l = 0; diff.empty() && l < own.mLayerCount; ++l) {
      const moho::UiVecLayer& a = mine.Layers()[own.mFirstLayer + l];
      const moho::UiVecLayer& b = reference.Layers()[picture.mFirstLayer + l];
      if (a.mKind != b.mKind || a.mSegmentCount != b.mSegmentCount || a.mGroup != b.mGroup) {
        diff = "layer " + std::to_string(l) + " kind, segment count or group";
        break;
      }
      for (int k = 0; k < 4; ++k) {
        if (std::fabs(a.mBounds[k] - b.mBounds[k]) > 1e-3f * (1.0f + std::fabs(b.mBounds[k]))) {
          diff = "layer " + std::to_string(l) + " bounds";
        }
      }
      if (std::fabs(a.mHalfWidth - b.mHalfWidth) > 1e-4f || std::fabs(a.mBlur - b.mBlur) > 1e-4f) {
        diff = "layer " + std::to_string(l) + " width or blur";
      }
      const moho::UiVecPaint& pa = mine.Paints()[a.mPaint];
      const moho::UiVecPaint& pb = reference.Paints()[b.mPaint];
      if (
        pa.mKind != pb.mKind || pa.mColor0 != pb.mColor0 || pa.mColor1 != pb.mColor1 || pa.mColor2 != pb.mColor2 ||
        pa.mColor3 != pb.mColor3 || pa.mOffsets != pb.mOffsets || std::fabs(pa.mOpacity - pb.mOpacity) > 1e-5f
      ) {
        diff = "layer " + std::to_string(l) + " paint";
      }
      for (std::uint32_t s = 0; diff.empty() && s < a.mSegmentCount; ++s) {
        for (int k = 0; k < 6; ++k) {
          const int da = mine.Segments()[a.mFirstSegment + s].mPoints[k];
          const int db = reference.Segments()[b.mFirstSegment + s].mPoints[k];
          if (std::abs(da - db) > 1) {
            diff = "layer " + std::to_string(l) + " segment " + std::to_string(s);
          }
        }
      }
    }
    if (!diff.empty()) {
      if (++differing <= 10) {
        ADD_FAILURE() << name << ": " << diff;
      }
    }
  }
  std::printf("compared %d pictures, %d differ\n", compared, differing);
  EXPECT_GT(compared, 0);
  EXPECT_EQ(differing, 0);
}
