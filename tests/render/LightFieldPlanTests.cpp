// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Host tests of which tiles of the light field a frame works out (LightFieldPlan.h, ren_LightFieldLean): no light that
// reaches a cell may be missing from the list its group reads, and a tile left out has to hold the right values
// already.

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <random>
#include <vector>

#include <gtest/gtest.h>

#include "moho/render/lights/LightFieldPlan.h"

namespace
{
  using namespace moho::lights;

  constexpr std::uint32_t kSamples = 257U;
  constexpr std::uint32_t kCells = 128U;
  constexpr std::uint32_t kTiles = kCells / kFieldTileCells;
  constexpr std::uint32_t kAllGroups = kTiles * kTiles * kFieldLayers;

  struct Item
  {
    std::uint32_t x, z, layer;
    bool known, march, lit;
  };

  [[nodiscard]] Item Read(
    const FieldPlan& plan,
    const std::uint32_t item
  )
  {
    const std::uint32_t word = plan.Words()[kFieldWorkItems + item];
    return {
      word & 63U,
      word >> 6U & 63U,
      word >> 12U & 7U,
      (word >> 15U & 1U) != 0U,
      (word >> 16U & 1U) != 0U,
      (word >> 17U & 1U) != 0U
    };
  }

  // The raw heights of hills up to 60 units high, two to a word.
  [[nodiscard]] std::vector<std::uint32_t> Hills()
  {
    std::vector<std::uint32_t> words((static_cast<std::size_t>(kSamples) * kSamples + 1U) / 2U, 0U);
    for (std::uint32_t z = 0; z < kSamples; ++z) {
      for (std::uint32_t x = 0; x < kSamples; ++x) {
        const float height =
          30.0f + 20.0f * std::sin(static_cast<float>(x) * 0.05f) + 10.0f * std::cos(static_cast<float>(z) * 0.11f);
        const std::size_t index = static_cast<std::size_t>(z) * kSamples + x;
        words[index / 2U] |= static_cast<std::uint32_t>(height * 128.0f) << ((index & 1U) * 16U);
      }
    }
    return words;
  }

  [[nodiscard]] float Ground(
    const std::vector<std::uint32_t>& words,
    const float x,
    const float z
  )
  {
    const auto held = [](const float at) {
      return std::clamp(at, 0.0f, static_cast<float>(kSamples) - 1.001f);
    };
    const auto left = static_cast<std::uint32_t>(held(x));
    const auto top = static_cast<std::uint32_t>(held(z));
    const float fx = held(x) - static_cast<float>(left);
    const float fz = held(z) - static_cast<float>(top);
    const auto at = [&](const std::uint32_t sx, const std::uint32_t sz) {
      const std::size_t index = static_cast<std::size_t>(sz) * kSamples + sx;
      return static_cast<float>(words[index / 2U] >> ((index & 1U) * 16U) & 0xFFFFU) / 128.0f;
    };
    return std::lerp(
      std::lerp(at(left, top), at(left + 1U, top), fx), std::lerp(at(left, top + 1U), at(left + 1U, top + 1U), fx), fz
    );
  }

  void AddLight(
    std::vector<float>& lights,
    const float x,
    const float y,
    const float z,
    const float radius
  )
  {
    lights.insert(lights.end(), {x, y, z, radius, 1.0f, 1.0f, 1.0f, 0.0f, x, y, z, 0.0f});
  }

  [[nodiscard]] FieldPlanInput Still()
  {
    FieldPlanInput in;
    in.window = {64.0f, 64.0f, 1.0f, kCells};
    in.sun = SunWork::Keep;
    in.sunOn = true;
    in.lean = kFieldLeanHeights;
    return in;
  }

  // A camera over (x, z) that looks down along z, `pitch` radians below the horizon.
  [[nodiscard]] FieldView Camera(
    const float x,
    const float y,
    const float z,
    const float pitch
  )
  {
    constexpr float kAcross = 0.6f;
    constexpr float kUp = 0.35f;
    FieldView view;
    const float corners[4][2] = {{-kAcross, kUp}, {kAcross, kUp}, {kAcross, -kUp}, {-kAcross, -kUp}};
    for (int ray = 0; ray < 4; ++ray) {
      const float right = corners[ray][0];
      const float up = corners[ray][1];
      const float dir[3] = {right, -std::sin(pitch) + up * std::cos(pitch), std::cos(pitch) + up * std::sin(pitch)};
      const float length = std::sqrt(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
      const float pos[3] = {x, y, z};
      for (int axis = 0; axis < 3; ++axis) {
        view.dir[ray][axis] = dir[axis] / length;
        view.pos[ray][axis] = pos[axis] + view.dir[ray][axis];
      }
    }
    return view;
  }

  TEST(
    LightFieldPlan,
    TheGroundOfARectangleLiesWithinItsBounds
  )
  {
    const std::vector<std::uint32_t> words = Hills();
    HeightBounds bounds;
    bounds.Build(words, kSamples, kSamples);
    std::mt19937 random(7U);
    std::uniform_real_distribution<float> place(-40.0f, 300.0f);
    std::uniform_real_distribution<float> share(0.0f, 1.0f);
    for (int round = 0; round < 400; ++round) {
      const float x = place(random);
      const float z = place(random);
      const float width = share(random) * (round % 2 == 0 ? 12.0f : 200.0f);
      const HeightBounds::Range range = bounds.Over(x, z, x + width, z + width);
      for (int point = 0; point < 50; ++point) {
        const float height = Ground(words, x + width * share(random), z + width * share(random));
        ASSERT_GE(height, range.low - 0.001f);
        ASSERT_LE(height, range.high + 0.001f);
      }
    }
    // and they are the bounds of a small part, not of the map
    const HeightBounds::Range part = bounds.Over(30.0f, 30.0f, 34.0f, 34.0f);
    EXPECT_LT(part.high - part.low, 25.0f);
  }

  TEST(
    LightFieldPlan,
    EveryLightThatReachesACellIsInItsList
  )
  {
    const std::vector<std::uint32_t> words = Hills();
    HeightBounds bounds;
    bounds.Build(words, kSamples, kSamples);
    std::mt19937 random(11U);
    std::uniform_real_distribution<float> place(40.0f, 216.0f);
    std::uniform_real_distribution<float> over(-5.0f, 50.0f);
    std::uniform_real_distribution<float> radius(0.5f, 30.0f);
    std::vector<float> lights;
    for (int light = 0; light < 60; ++light) {
      const float x = place(random);
      const float z = place(random);
      AddLight(lights, x, Ground(words, x, z) + over(random), z, radius(random));
      if (light % 3 == 0) { // a beam: its other end
        lights[lights.size() - 4U] = x + over(random);
        lights[lights.size() - 2U] = z - over(random);
      }
    }
    for (const int lean : {kFieldLeanTiles, kFieldLeanLists, kFieldLeanHeights}) {
      FieldPlanInput in = Still();
      in.lights = lights;
      in.heights = &bounds;
      in.waterLow = 28.0f;
      in.waterHigh = 28.0f;
      in.lean = lean;
      FieldPlan plan;
      const std::uint32_t groups = plan.Make(in);
      ASSERT_EQ(groups, kAllGroups);
      std::size_t listed = 0;
      for (std::uint32_t group = 0; group < groups; ++group) {
        const Item item = Read(plan, group);
        const std::size_t block = (static_cast<std::size_t>(item.z / 4U) * kFieldMaxBlocks + item.x / 4U) * 4U;
        const auto list = plan.Words().subspan(plan.Words()[block], plan.Words()[block + 1U]);
        listed += item.lit ? list.size() : 0U;
        for (std::uint32_t cell = 0; cell < 64U; cell += 3U) {
          const float x = in.window.originX + static_cast<float>(item.x * 8U + cell % 8U) + 0.5f;
          const float z = in.window.originZ + static_cast<float>(item.z * 8U + cell / 8U) + 0.5f;
          const float ground = Ground(words, x, z);
          const float y = (item.layer == 0U ? ground : std::max(ground, 28.0f)) + kFieldLayerHeights[item.layer];
          for (std::uint32_t light = 0; light < lights.size() / 12U; ++light) {
            const float* const a = &lights[light * 12U];
            const float to[3] = {a[8] - a[0], a[9] - a[1], a[10] - a[2]};
            const float square = to[0] * to[0] + to[1] * to[1] + to[2] * to[2];
            const float t = std::clamp(
              ((x - a[0]) * to[0] + (y - a[1]) * to[1] + (z - a[2]) * to[2]) / std::max(square, 0.0001f), 0.0f, 1.0f
            );
            const float d[3] = {a[0] + to[0] * t - x, a[1] + to[1] * t - y, a[2] + to[2] * t - z};
            const float reach = std::max(a[3], 1.5f);
            if (d[0] * d[0] + d[1] * d[1] + d[2] * d[2] >= reach * reach * 0.999f) {
              continue;
            }
            ASSERT_TRUE(item.lit);
            ASSERT_TRUE(
              std::ranges::any_of(
                list,
                [&](const std::uint32_t entry) {
              return (entry & 0xFFFFU) == light && (entry >> (16U + item.layer) & 1U) != 0U;
            }
              )
            ) << "light "
              << light << ", layer " << item.layer << ", step " << lean;
          }
        }
      }
      if (lean > kFieldLeanTiles) {
        EXPECT_LT(listed, groups * std::size_t{60}) << "the lists hold every light";
      }
    }
  }

  TEST(
    LightFieldPlan,
    ACasterNearATileIsInItsList
  )
  {
    std::vector<float> lights;
    AddLight(lights, 128.0f, 5.0f, 128.0f, 90.0f);
    std::vector<float> casters;
    std::mt19937 random(3U);
    std::uniform_real_distribution<float> place(50.0f, 210.0f);
    for (int caster = 0; caster < 40; ++caster) {
      const float half = 1.0f + static_cast<float>(caster % 5);
      const float w = 1.0f / (half * half);
      casters.insert(
        casters.end(),
        {place(random), 1.0f, place(random), 0.0f, half, 0.0f, 0.0f, w, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f}
      );
    }
    FieldPlanInput in = Still();
    in.lights = lights;
    in.casters = casters;
    in.shadows = true;
    in.lean = kFieldLeanLists;
    FieldPlan plan;
    const std::uint32_t groups = plan.Make(in);
    for (std::uint32_t group = 0; group < groups; ++group) {
      const Item item = Read(plan, group);
      if (!item.lit) {
        continue;
      }
      const std::size_t block = (static_cast<std::size_t>(item.z / 4U) * kFieldMaxBlocks + item.x / 4U) * 4U;
      const auto list = plan.Words().subspan(plan.Words()[block + 2U], plan.Words()[block + 3U]);
      const float x = in.window.originX + static_cast<float>(item.x) * 8.0f;
      const float z = in.window.originZ + static_cast<float>(item.z) * 8.0f;
      for (std::uint32_t caster = 0; caster < casters.size() / 16U; ++caster) {
        const float* const c = &casters[caster * 16U];
        const float reach = std::max(c[4], 1.0f) * 1.8f + 16.0f;
        if (c[0] + reach >= x && c[0] - reach <= x + 8.0f && c[2] + reach >= z && c[2] - reach <= z + 8.0f) {
          ASSERT_NE(std::ranges::find(list, caster), list.end());
        }
      }
    }
  }

  TEST(
    LightFieldPlan,
    WhatNothingChangesIsNotWorkedOutAgain
  )
  {
    FieldPlanInput in = Still();
    FieldPlan plan;
    EXPECT_EQ(plan.Make(in), kAllGroups);
    EXPECT_TRUE(Read(plan, 0U).march) << "a tile new in the window has no sun yet";
    ++in.frame;
    EXPECT_EQ(plan.Make(in), 0U);

    std::vector<float> lights;
    AddLight(lights, 100.0f, 0.3f, 100.0f, 2.9f);
    in.lights = lights;
    ++in.frame;
    const std::uint32_t lit = plan.Make(in);
    EXPECT_GT(lit, 0U);
    EXPECT_LE(lit, 20U);
    for (std::uint32_t group = 0; group < lit; ++group) {
      EXPECT_TRUE(Read(plan, group).lit);
      EXPECT_FALSE(Read(plan, group).march);
    }
    ++in.frame;
    EXPECT_EQ(plan.Make(in), lit) << "light is worked out every frame";
    in.lights = {};
    ++in.frame;
    EXPECT_EQ(plan.Make(in), lit) << "the tiles it left turn dark";
    ++in.frame;
    EXPECT_EQ(plan.Make(in), 0U);

    in.groundChanged = true;
    ++in.frame;
    EXPECT_EQ(plan.Make(in), kTiles * kTiles * 2U) << "the two lowest layers hold heights";
    in.groundChanged = false;
    plan.Forget();
    ++in.frame;
    EXPECT_EQ(plan.Make(in), kAllGroups);
  }

  TEST(
    LightFieldPlan,
    AMovedWindowKeepsTheSunOfTheTilesItHad
  )
  {
    FieldPlanInput in = Still();
    in.window.originX = -16.0f; // some of it left of the map
    FieldPlan plan;
    EXPECT_EQ(plan.Make(in), kAllGroups);
    in.window.originX += 16.0f;
    in.window.originZ -= 8.0f;
    ++in.frame;
    const std::uint32_t groups = plan.Make(in);
    EXPECT_EQ(groups, kTiles * kTiles * 2U) << "the upper layers hold zeroes at any place";
    for (std::uint32_t group = 0; group < groups; ++group) {
      const Item item = Read(plan, group);
      EXPECT_EQ(item.march, item.x >= kTiles - 2U || item.z == 0U) << item.x << ", " << item.z;
    }
    EXPECT_EQ(plan.HomeX(), 0U);
    EXPECT_EQ(plan.HomeZ(), 56U); // 7 tiles from the map's edge
  }

  TEST(
    LightFieldPlan,
    ASunThatMovesReachesEveryTileOnceInEightFrames
  )
  {
    FieldPlanInput in = Still();
    FieldPlan plan;
    EXPECT_EQ(plan.Make(in), kAllGroups);
    in.sun = SunWork::Refresh;
    std::vector<int> marched(kTiles * kTiles * 2U, 0);
    for (int frame = 0; frame < kSunRefreshFrames; ++frame) {
      ++in.frame;
      const std::uint32_t groups = plan.Make(in);
      EXPECT_EQ(groups, kTiles * kTiles * 2U / 8U);
      for (std::uint32_t group = 0; group < groups; ++group) {
        const Item item = Read(plan, group);
        EXPECT_TRUE(item.march);
        ++marched[(item.layer * kTiles + item.z) * kTiles + item.x];
      }
    }
    EXPECT_TRUE(std::ranges::all_of(marched, [](const int times) {
      return times == 1;
    }));
    in.sun = SunWork::March;
    ++in.frame;
    EXPECT_EQ(plan.Make(in), kTiles * kTiles * 2U);
  }

  TEST(
    LightFieldPlan,
    AShadowIsForgottenWithItsLight
  )
  {
    std::vector<float> lights;
    AddLight(lights, 100.0f, 0.3f, 100.0f, 2.0f);
    const std::vector<float> caster{
      100.0f, 0.0f, 100.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f
    };
    FieldPlanInput in = Still();
    in.casters = caster;
    in.shadows = true;
    const auto known = [&](FieldPlan& plan, const bool light) {
      in.lights = light ? std::span<const float>(lights) : std::span<const float>();
      ++in.frame;
      const std::uint32_t groups = plan.Make(in);
      bool all = groups != 0U;
      for (std::uint32_t group = 0; group < groups; ++group) {
        const Item item = Read(plan, group);
        all = all && item.lit && item.known;
      }
      return all;
    };
    FieldPlan plan;
    (void)plan.Make(in);
    EXPECT_FALSE(known(plan, true));
    EXPECT_TRUE(known(plan, true));
    EXPECT_FALSE(known(plan, false));
    EXPECT_FALSE(known(plan, true));
    EXPECT_TRUE(known(plan, true));
  }

  TEST(
    LightFieldPlan,
    WhateverTheViewShowsLiesInItsTiles
  )
  {
    const FieldWindow window{0.0f, 0.0f, 1.0f, 512U};
    std::mt19937 random(5U);
    std::uniform_real_distribution<float> share(0.0f, 1.0f);
    for (const float pitch : {1.5f, 1.1f, 0.7f, 0.4f, 0.2f}) {
      const FieldView view = Camera(250.0f, 90.0f, 200.0f, pitch);
      const FieldTileRows rows = FieldTilesInView(view, window, 10.0f, 1.0f);
      const FieldTileRows wide = FieldTilesInView(view, window, 10.0f, 25.0f);
      std::uint32_t shown = 0;
      for (std::uint32_t row = 0; row < kFieldMaxTiles; ++row) {
        shown += static_cast<std::uint32_t>(std::popcount(rows[row]));
        EXPECT_EQ(rows[row] & ~wide[row], 0U);
      }
      for (int round = 0; round < 20000; ++round) {
        const float u = share(random);
        const float v = share(random);
        const float along = share(random) * 600.0f;
        float point[3];
        for (int axis = 0; axis < 3; ++axis) {
          const float top = std::lerp(view.dir[0][axis], view.dir[1][axis], u);
          const float bottom = std::lerp(view.dir[3][axis], view.dir[2][axis], u);
          point[axis] = view.pos[0][axis] + std::lerp(top, bottom, v) * along;
        }
        if (point[1] < 10.0f || !(point[0] >= 0.0f && point[0] < 512.0f && point[2] >= 0.0f && point[2] < 512.0f)) {
          continue;
        }
        const auto x = static_cast<std::uint32_t>(point[0] / 8.0f);
        const auto z = static_cast<std::uint32_t>(point[2] / 8.0f);
        ASSERT_NE(rows[z] >> x & 1U, 0U) << "pitch " << pitch << " at " << point[0] << ", " << point[2];
      }
      if (pitch > 1.0f) {
        EXPECT_LT(shown, 1000U) << "of 4096 tiles";
      }
    }
  }

  TEST(
    LightFieldPlan,
    ATileOutOfViewWaitsUntilItIsShown
  )
  {
    const std::vector<std::uint32_t> flat((static_cast<std::size_t>(kSamples) * kSamples + 1U) / 2U, 0U);
    HeightBounds bounds;
    bounds.Build(flat, kSamples, kSamples);
    std::vector<float> lights;
    AddLight(lights, 128.0f, 2.0f, 128.0f, 200.0f); // all of the window
    FieldPlanInput in = Still();
    in.lights = lights;
    in.heights = &bounds;
    in.lean = kFieldLeanView;
    FieldView view = Camera(100.0f, 40.0f, 80.0f, 1.2f);
    in.view = &view;
    FieldPlan plan;
    const std::uint32_t first = plan.Make(in);
    EXPECT_LT(first, kAllGroups);
    // each tile the view shows runs in every frame, each one round it in one frame of two
    const FieldTileRows shown = FieldTilesInView(view, in.window, 0.0f, in.window.cellSize);
    const FieldTileRows wide = FieldTilesInView(view, in.window, 0.0f, in.window.cellSize + kFieldViewMargin);
    std::vector<int> times(kAllGroups, 0);
    for (int frame = 0; frame < 2; ++frame) {
      ++in.frame;
      const std::uint32_t groups = plan.Make(in);
      for (std::uint32_t group = 0; group < groups; ++group) {
        const Item item = Read(plan, group);
        ++times[(item.layer * kTiles + item.z) * kTiles + item.x];
      }
    }
    for (std::uint32_t z = 0; z < kTiles; ++z) {
      for (std::uint32_t x = 0; x < kTiles; ++x) {
        const int expected = (shown[z] >> x & 1U) != 0U ? 2 : (wide[z] >> x & 1U) != 0U ? 1 : 0;
        for (std::uint32_t layer = 0; layer < kFieldLayers; ++layer) {
          ASSERT_EQ(times[(layer * kTiles + z) * kTiles + x], expected) << x << ", " << z << ", layer " << layer;
        }
      }
    }
    // the camera jumps: what it shows then is worked out in the very frame, sun included
    view = Camera(150.0f, 40.0f, 130.0f, 1.2f);
    ++in.frame;
    const FieldTileRows then = FieldTilesInView(view, in.window, 0.0f, in.window.cellSize);
    std::vector<bool> ran(kAllGroups, false);
    const std::uint32_t groups = plan.Make(in);
    for (std::uint32_t group = 0; group < groups; ++group) {
      const Item item = Read(plan, group);
      ran[(item.layer * kTiles + item.z) * kTiles + item.x] = true;
      if (item.layer < 2U && (wide[item.z] >> item.x & 1U) == 0U) {
        EXPECT_TRUE(item.march);
      }
    }
    for (std::uint32_t z = 0; z < kTiles; ++z) {
      for (std::uint32_t x = 0; x < kTiles; ++x) {
        if ((then[z] >> x & 1U) != 0U) {
          EXPECT_TRUE(ran[z * kTiles + x]);
        }
      }
    }
  }
} // namespace
