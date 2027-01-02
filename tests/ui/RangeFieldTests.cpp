// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// The range rings sorted into a grid (moho/render/RangeField.h): the grid's answer at a ground point is the one every
// ring together gives, and only cells along an outline list rings.

#include "moho/render/RangeField.h"
#include "moho/render/ScreenCover.h"

#include <random>
#include <vector>

#include <gtest/gtest.h>

namespace
{
  using moho::RangeField;
  using moho::SRangeExtractionPayload;

  constexpr float kRed[4] = {1.0f, 0.0f, 0.0f, 1.0f};
  constexpr float kBlue[4] = {0.0f, 0.0f, 1.0f, 1.0f};

  /**
   * A group of rings (center x, z, inner and outer radius) with bands `band` thick, as the renderer makes them.
   */
  void Add(
    RangeField& field,
    const std::vector<SRangeExtractionPayload>& rings,
    const float band,
    const float color[4],
    const bool keep = false
  )
  {
    std::vector<SRangeExtractionPayload> fills;
    std::vector<SRangeExtractionPayload> edges;
    for (const SRangeExtractionPayload& ring : rings) {
      const float inner = ring.innerRadius <= 0.0f ? 0.0f : ring.innerRadius + band;
      fills.push_back({ring.centerX, ring.centerZ, inner, ring.outerRadius - band});
      edges.push_back({ring.centerX, ring.centerZ, ring.innerRadius, ring.innerRadius + band});
      edges.push_back({ring.centerX, ring.centerZ, ring.outerRadius - band, ring.outerRadius});
    }
    field.AddGroup(fills, edges, color, keep);
  }

  /**
   * Points where the grid and every ring disagree, out of `count` spread over `bounds`.
   */
  int Mismatches(
    const RangeField& field,
    const moho::RangeFieldBounds& bounds,
    const int count,
    int& hits
  )
  {
    std::mt19937 random(7u);
    std::uniform_real_distribution<float> x(bounds.minX, bounds.maxX);
    std::uniform_real_distribution<float> z(bounds.minZ, bounds.maxZ);
    int wrong = 0;
    hits = 0;
    for (int i = 0; i < count; ++i) {
      const float px = x(random);
      const float pz = z(random);
      const int direct = field.GroupAtDirect(px, pz);
      wrong += field.GroupAt(px, pz) != direct ? 1 : 0;
      hits += direct >= 0 ? 1 : 0;
    }
    return wrong;
  }

  TEST(
    RangeField,
    ARingShowsItsBandAndNothingInsideOrOutside
  )
  {
    RangeField field;
    field.Begin();
    Add(field, {{50.0f, 50.0f, 0.0f, 20.0f}}, 1.0f, kRed);
    ASSERT_TRUE(field.Build({0.0f, 0.0f, 100.0f, 100.0f}));
    EXPECT_EQ(field.GroupAt(69.5f, 50.01f), 0);
    EXPECT_EQ(field.GroupAt(68.0f, 50.0f), -1);
    EXPECT_EQ(field.GroupAt(50.0f, 50.0f), -1);
    EXPECT_EQ(field.GroupAt(70.5f, 50.0f), -1);
    EXPECT_EQ(field.GroupAt(-1.0f, 50.0f), -1);
    // most cells hold nothing: the disc's inside and all around it
    const std::size_t cells = static_cast<std::size_t>(field.CellsAcross()) * field.CellsDown();
    EXPECT_LT(field.Cells().size() - cells - 1u, cells / 20u);
  }

  TEST(
    RangeField,
    RingsOfOneGroupMerge
  )
  {
    RangeField field;
    field.Begin();
    Add(field, {{40.0f, 50.0f, 0.0f, 20.0f}, {60.0f, 50.0f, 0.0f, 20.0f}}, 1.0f, kRed);
    ASSERT_TRUE(field.Build({0.0f, 0.0f, 100.0f, 100.0f}));
    EXPECT_EQ(field.GroupAt(59.5f, 50.01f), -1); // the first one's edge, inside the second
    EXPECT_EQ(field.GroupAt(79.5f, 50.01f), 0);
  }

  TEST(
    RangeField,
    ALaterGroupShowsOverAnEarlierOneAndAKeptShapeHidesTheNext
  )
  {
    RangeField field;
    field.Begin();
    Add(field, {{50.0f, 50.0f, 0.0f, 20.0f}}, 1.0f, kRed);
    Add(field, {{50.0f, 50.0f, 0.0f, 20.0f}}, 1.0f, kBlue);
    ASSERT_TRUE(field.Build({0.0f, 0.0f, 100.0f, 100.0f}));
    EXPECT_EQ(field.GroupAt(69.5f, 50.01f), 1);

    field.Begin();
    Add(field, {{50.0f, 50.0f, 0.0f, 20.0f}}, 1.0f, kRed, true);
    Add(field, {{60.0f, 50.0f, 0.0f, 20.0f}}, 1.0f, kBlue);
    Add(field, {{60.0f, 50.0f, 0.0f, 20.0f}}, 1.0f, kRed);
    ASSERT_TRUE(field.Build({0.0f, 0.0f, 100.0f, 100.0f}));
    EXPECT_EQ(field.GroupAt(69.5f, 50.01f), 0); // the kept ring's own band
    EXPECT_EQ(field.GroupAt(79.5f, 50.01f), 2); // the third group isn't held back
    EXPECT_EQ(field.GroupAt(40.5f, 50.01f), 2); // inside the kept shape only the third shows
  }

  TEST(
    RangeField,
    TheGridAnswersAsEveryRingTogetherDoes
  )
  {
    std::mt19937 random(11u);
    std::uniform_real_distribution<float> place(-60.0f, 260.0f);
    std::uniform_real_distribution<float> size(0.5f, 90.0f);
    std::uniform_real_distribution<float> share(0.0f, 1.0f);
    for (const float band : {0.05f, 0.6f, 4.0f, 30.0f}) {
      RangeField field;
      field.Begin();
      for (int group = 0; group < 6; ++group) {
        std::vector<SRangeExtractionPayload> rings;
        for (int i = 0; i < 25; ++i) {
          const float outer = size(random);
          rings.push_back({place(random), place(random), share(random) < 0.5f ? 0.0f : outer * share(random), outer});
        }
        Add(field, rings, band, kRed, group % 2 == 0);
      }
      const moho::RangeFieldBounds bounds{0.0f, 10.0f, 200.0f, 130.0f};
      ASSERT_TRUE(field.Build(bounds));
      int hits = 0;
      EXPECT_EQ(Mismatches(field, bounds, 20000, hits), 0) << "band " << band;
      EXPECT_GT(hits, 0) << "band " << band;
    }
  }

  TEST(
    RangeField,
    CountsTheRingsThatReachIntoView
  )
  {
    RangeField field;
    field.Begin();
    Add(field, {{50.0f, 50.0f, 0.0f, 20.0f}, {500.0f, 50.0f, 0.0f, 20.0f}}, 1.0f, kRed, true);
    Add(field, {{-15.0f, 50.0f, 0.0f, 20.0f}}, 1.0f, kBlue); // holds the kept shapes too, which aren't counted again
    EXPECT_EQ(field.RingsNear({0.0f, 0.0f, 100.0f, 100.0f}), 2u);
    EXPECT_EQ(field.RingsNear({200.0f, 0.0f, 300.0f, 100.0f}), 0u);
  }

  TEST(
    RangeField,
    OverlappingSeaRangesKeepBothBandsAtPixelPrecision
  )
  {
    RangeField field;
    field.Begin();
    const moho::RangeFieldBounds bounds{0.f, 0.f, 360.f, 250.f};
    std::vector<SRangeExtractionPayload> fleet;
    for (int i = 0; i < 144; ++i)
      fleet.push_back({56.f + 22.f * (i % 12), 35.f + 16.f * (i / 12), 10.f, 45.f});
    Add(field, fleet, .8f, kRed);
    Add(field, {{175.f, 100.f, 11.f, 29.f}}, .6f, kBlue);
    ASSERT_TRUE(field.Build(bounds));
    const auto full = field.CellsAcross();
    ASSERT_TRUE(field.Build(bounds, true));
    EXPECT_LT(field.CellsAcross(), full);
    int hits = 0;
    EXPECT_EQ(Mismatches(field, bounds, 25000, hits), 0);
    EXPECT_GT(hits, 0);

    const auto mid = field.CellsAcross();
    field.Begin();
    fleet.clear();
    for (int i = 0; i < 1024; ++i)
      fleet.push_back({80.f + 6.f * (i % 32), 35.f + 5.f * (i / 32), 10.f, 25.f});
    Add(field, fleet, .6f, kBlue);
    ASSERT_TRUE(field.Build(bounds, true));
    EXPECT_LT(field.CellsAcross(), mid);
    EXPECT_EQ(Mismatches(field, bounds, 10000, hits), 0);
    EXPECT_GT(hits, 0);
  }

  TEST(
    RangeField,
    TellsWhetherAnEdgeShowsInView
  )
  {
    RangeField field;
    field.Begin();
    const moho::RangeFieldBounds view{0.0f, 0.0f, 100.0f, 100.0f};
    EXPECT_FALSE(field.AnyEdgeIn(view));
    Add(field, {{500.0f, 50.0f, 0.0f, 20.0f}}, 1.0f, kRed);  // off to the side
    Add(field, {{50.0f, 50.0f, 0.0f, 400.0f}}, 1.0f, kRed);  // the view lies deep inside
    Add(field, {{-15.0f, -15.0f, 0.0f, 19.0f}}, 1.0f, kRed); // its square reaches the corner, its circle doesn't
    EXPECT_FALSE(field.AnyEdgeIn(view));
    Add(field, {{110.0f, 50.0f, 0.0f, 20.0f}}, 1.0f, kBlue);
    EXPECT_TRUE(field.AnyEdgeIn(view));
    // whatever a pixel of the view can find is never left out
    field.Begin();
    Add(field, {{50.0f, 50.0f, 0.0f, 70.0f}}, 1.0f, kBlue); // only the corners reach the edge
    ASSERT_TRUE(field.Build(view));
    EXPECT_EQ(field.GroupAt(0.4f, 0.4f) >= 0, field.GroupAtDirect(0.4f, 0.4f) >= 0);
    EXPECT_TRUE(field.AnyEdgeIn(view));
  }

  TEST(
    RangeField,
    CoversEveryPointOfItsEdgesAndNoFills
  )
  {
    // From high above, a unit of ground 10 pixels wide, (50, 50) in the middle of a view 1000 pixels wide.
    constexpr float kMatrix[16] = {
      0.02f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.02f, 0.0f, 0.0f, -1.0f, -1.0f, 0.0f, 1.0f
    };
    constexpr float kEye[3] = {50.0f, 10000.0f, 50.0f};
    const auto pixels = [&](const RangeField& field) {
      moho::ScreenCover cover(kMatrix, kEye);
      field.CoverEdges(cover, -300.0f, 300.0f);
      return cover.Pixels(0, 0, 1000, 1000);
    };
    RangeField field;
    field.Begin();
    EXPECT_TRUE(pixels(field).Empty());
    Add(field, {{500.0f, 50.0f, 0.0f, 20.0f}}, 1.0f, kRed);
    EXPECT_TRUE(pixels(field).Empty()); // off to the side
    const std::vector<SRangeExtractionPayload> disc{{20.0f, 20.0f, 0.0f, 15.0f}};
    field.AddGroup(disc, {}, kRed, false);
    EXPECT_TRUE(pixels(field).Empty()); // a fill alone draws nothing
    Add(field, {{40.0f, 60.0f, 0.0f, 10.0f}, {55.0f, 65.0f, 2.0f, 8.0f}}, 1.0f, kBlue);
    const moho::ScreenRect rect = pixels(field);
    EXPECT_LT(rect.right - rect.left, 360); // 33 units and the room
    EXPECT_LT(rect.bottom - rect.top, 260);
    int hits = 0;
    int outside = 0;
    for (int y = 0; y < 1000; ++y) {
      for (int x = 0; x < 1000; ++x) {
        if (field.GroupAtDirect((x + 0.5f) * 0.1f, (1000 - y - 0.5f) * 0.1f) >= 0) {
          ++hits;
          outside += x < rect.left || x >= rect.right || y < rect.top || y >= rect.bottom ? 1 : 0;
        }
      }
    }
    EXPECT_GT(hits, 1000);
    EXPECT_EQ(outside, 0);
  }

  TEST(
    RangeField,
    NothingInViewBuildsNothing
  )
  {
    RangeField field;
    field.Begin();
    EXPECT_FALSE(field.Build({0.0f, 0.0f, 10.0f, 10.0f}));
    Add(field, {{500.0f, 500.0f, 0.0f, 20.0f}}, 1.0f, kRed);
    EXPECT_FALSE(field.Build({0.0f, 0.0f, 10.0f, 10.0f}));
    EXPECT_FALSE(field.Build({5.0f, 5.0f, 5.0f, 9.0f}));
    // the view inside one ring's fill
    field.Begin();
    Add(field, {{5.0f, 5.0f, 0.0f, 100.0f}}, 1.0f, kRed);
    EXPECT_FALSE(field.Build({0.0f, 0.0f, 10.0f, 10.0f}));
  }
} // namespace

TEST(
  RangeField,
  EveryViewGetsItsTurnToFindASeaMinimum
)
{
  for (int views = 1; views <= 4; ++views) {
    for (int ship = 0; ship < views; ++ship) {
      moho::RangeLook look;
      // every view shows rings, only one of them has the ship, which is selected later
      const auto frame = [&](const bool selected) {
        int looked = 0;
        for (int view = 0; view < views; ++view) {
          if (!look.Skips()) {
            look.Note(true, selected && view == ship);
            ++looked;
          }
        }
        return looked;
      };
      int looked = 0;
      for (int i = 0; i < 170; ++i) {
        looked += frame(false);
      }
      EXPECT_EQ(looked, 10 * views) << views << " views";
      int frames = 0;
      while (!look.SeaSeen() && frames < 100) {
        frame(true);
        ++frames;
      }
      EXPECT_LE(frames, moho::RangeLook::kSkipped + 1) << views << " views, ship in " << ship;
      for (int i = 0; i < 50; ++i) {
        EXPECT_EQ(frame(true), views); // no view goes back to the volumes meanwhile
      }
      for (int i = 0; i < 50; ++i) {
        frame(false);
      }
      EXPECT_FALSE(look.SeaSeen());
    }
  }
}

TEST(
  RangeField,
  WithNoRingInViewEveryViewLooks
)
{
  moho::RangeLook look;
  for (int i = 0; i < 40; ++i) {
    EXPECT_FALSE(look.Skips());
    look.Note(false, false);
  }
}

TEST(
  RangeField,
  OnlyAnInViewMinimumAtSeaNeedsTheSurface
)
{
  RangeField field;
  const moho::RangeFieldBounds view{-13.f, -13.f, 13.f, 13.f};
  const auto afloat = [](float x, float) {
    return x >= 0.f;
  };
  field.Begin();
  Add(field, {{0.f, 0.f, 0.f, 45.f}, {-1.f, 0.f, 10.f, 45.f}, {25.f, 0.f, 10.f, 45.f}}, 0.12f, kBlue);
  EXPECT_FALSE(field.HasSeaMinimum(view, afloat));
  Add(field, {{0.f, 0.f, 10.f, 45.f}}, 0.12f, kBlue);
  EXPECT_TRUE(field.HasSeaMinimum(view, afloat));
  field.Begin();
  EXPECT_FALSE(field.HasSeaMinimum(view, afloat));
}

TEST(
  RangeField,
  ASeaGridTracksTheViewGroupsAndBothBands
)
{
  RangeField field;
  const moho::RangeFieldBounds view{0.f, 0.f, 240.f, 165.f};
  std::vector<SRangeExtractionPayload> fleet(144, {60.f, 60.f, 7.f, 42.f});
  const auto check = [&](const moho::RangeFieldBounds& bounds, std::size_t split, bool sea, bool keep) {
    const auto gather = [&](RangeField& target) {
      target.Begin();
      Add(target, {fleet.begin(), fleet.begin() + split}, 0.8f, kRed, keep);
      Add(target, {fleet.begin() + split, fleet.end()}, 0.8f, kBlue);
    };
    gather(field);
    RangeField fresh;
    gather(fresh);
    const bool draws = fresh.Build(bounds, sea);
    ASSERT_EQ(field.Build(bounds, sea), draws);
    EXPECT_EQ(field.Cells(), fresh.Cells());
    EXPECT_EQ(field.CellsAcross(), fresh.CellsAcross());
    EXPECT_EQ(field.CellsDown(), fresh.CellsDown());
    int hits = 0;
    EXPECT_EQ(Mismatches(field, bounds, 1200, hits), 0);
    EXPECT_EQ(hits > 0, draws);
  };
  check(view, 64, true, false);
  check(view, 64, true, false); // unchanged
  check(view, 65, true, false); // same rings, different group boundary
  fleet[0].centerX = 135.f;
  check(view, 65, true, false);
  fleet[0].innerRadius = 23.f;
  check(view, 65, true, false);
  fleet[0].outerRadius = 67.f;
  check(view, 65, true, false);
  check({20.f, 0.f, 260.f, 165.f}, 65, true, false);
  check(view, 65, true, true); // a kept shape masks the next group
  check(view, 65, false, true);
  check(view, 65, true, true);
  for (auto& ring : fleet) {
    ring.innerRadius = 0.f;
    ring.outerRadius = 400.f;
  }
  check(view, 65, true, false); // no edge, after a non-empty view
  check(view, 65, true, false);
}

TEST(
  RangeField,
  SeveralRangesCanAlreadyCoverTheWholeScreen
)
{
  constexpr float kMatrix[16] = {
    0.02f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.02f, 0.0f, 0.0f, -1.0f, -1.0f, 0.0f, 1.0f
  };
  constexpr float kEye[3] = {50.f, 200.f, 50.f};
  moho::ScreenCover cover(kMatrix, kEye);
  RangeField field;
  field.Begin();
  Add(field, {{20.f, 20.f, 0.f, 31.f}}, 1.f, kRed);
  field.CoverEdges(cover, 0.f, 20.f);
  EXPECT_FALSE(cover.IsWholeView());
  field.Begin();
  Add(field, {{80.f, 80.f, 0.f, 31.f}}, 1.f, kBlue);
  field.CoverEdges(cover, 0.f, 20.f);
  EXPECT_TRUE(cover.IsWholeView());
  EXPECT_EQ(cover.Pixels(13, 6, 960, 540), (moho::ScreenRect{13, 6, 973, 546}));
}
