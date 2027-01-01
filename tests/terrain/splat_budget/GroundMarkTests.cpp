// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#include <gtest/gtest.h>
#include "moho/terrain/GroundMarkFit.h"

namespace moho::groundmarks
{
  namespace
  {
    TEST(
      GroundMarks,
      ReplacesAuthoredMovementIndependentlyOfSampling
    )
    {
      for (auto path :
           {"tank_treads_albedo",
            "/env/Common/splats/tank_treads007_albedo.dds",
            "CommanderPrint_albedo.dds",
            "collosus_tread_02.dds",
            "ythotha_tread_right_01.dds",
            "Ythotha_Tread_Left_01.dds",
            "/mods/example/env/common/splats/Basilisk_Foot_albedo.dds"})
        EXPECT_TRUE(MovementTexture(path)) << path;
      EXPECT_FALSE(MovementTexture("/env/common/splats/scorch_002_albedo.dds"));
      EXPECT_FALSE(MovementTexture("tank_treads_damage.dds"));
      EXPECT_FALSE(MovementTexture("footbridge_albedo.dds"));
    }

    TEST(
      GroundMarks,
      SmallStrideCanStillCrossTheLiftThreshold
    )
    {
      Step leg;
      float tolerance = StrikeTolerance(.62f);
      EXPECT_FALSE(leg.Touch(-.003f, tolerance));
      EXPECT_FALSE(leg.Touch(.05f, tolerance));
      EXPECT_TRUE(leg.Touch(-.004f, tolerance));
      EXPECT_FALSE(leg.Touch(.002f, tolerance));
    }

    TEST(
      GroundMarks,
      TinySolesStayProportionalAndWithinTheStance
    )
    {
      const float scale = SoleScale(.0091f, .0162f, .62f);
      EXPECT_GT(.0091f * scale, .05f);
      EXPECT_LE(.0162f * scale, .1f);
      EXPECT_FLOAT_EQ(scale, SoleScale(.0162f, .0091f, .62f));
      EXPECT_FLOAT_EQ(1.f, SoleScale(.25f, .32f, 1.f));
      EXPECT_FLOAT_EQ(1.f, SoleScale(.01f, .55f, .6f));
      EXPECT_FLOAT_EQ(1.f, SoleScale(.01f, 0, .6f));
    }

    struct Model
    {
      std::vector<SScmVertex> points;
      std::vector<std::uint16_t> indices;
      void Pad(
        float x,
        float z,
        float width,
        float length,
        int bone = 0,
        float y = 0
      )
      {
        const auto start = points.size();
        for (int i = 0; i < 4; i++) {
          auto& v = points.emplace_back();
          v.mLocalPositionX = x + width * (i % 2);
          v.mLocalPositionZ = z + length * (i / 2);
          v.mLocalPositionY = y;
          v.mBoneIndex = static_cast<std::uint8_t>(bone);
        }
        for (auto n : {0, 1, 2, 2, 1, 3})
          indices.push_back(static_cast<std::uint16_t>(start + n));
      }
      Layout Fit() const
      {
        return Measure(points, indices, [](int i) -> std::string_view {
          return i == 1 ? "Leg_Lower_01" : i == 2 ? "Wheel_L" : "Root";
        });
      }
    };

    TEST(
      GroundMarks,
      UnnamedLegBonesUseTheWalkingAnimation
    )
    {
      Model m;
      m.Pad(-2, -1, 1, 2, 1);
      m.Pad(1, -1, 1, 2, 2);
      const auto layout = Measure(m.points, m.indices, [](int) {
        return "Object28";
      }, Motion::Walk);
      ASSERT_EQ(layout.contacts.size(), 2u);
      EXPECT_EQ(layout.contacts[0].kind, Kind::Foot);
      EXPECT_EQ(layout.contacts[1].bone, 2);
    }

    TEST(
      GroundMarks,
      ParkedSupportDoesNotMakeAWalkingVehicle
    )
    {
      Model m;
      m.Pad(-2, -1, 1, 2, 0);
      m.Pad(1, -1, 1, 2, 0);
      m.Pad(0, 2, .3f, .4f, 1, .17f);
      const auto layout = Measure(m.points, m.indices, [](int n) {
        return n ? "Foot_Front" : "Body";
      }, Motion::Roll);
      ASSERT_EQ(layout.contacts.size(), 2u);
      EXPECT_EQ(layout.contacts.front().kind, Kind::Track);
    }

    TEST(
      GroundMarks,
      TracksCanHaveWheelBonesAndStowedWeapons
    )
    {
      Model m;
      for (float x : {-3.f, 2.f})
        for (float z : {-4.f, 2.f})
          m.Pad(x, z, 1, 2, 2);
      m.Pad(0, 0, 1, 1, 1, -1.f);
      const auto layout = Measure(m.points, m.indices, [](int n) {
        return n == 1 ? "Turret_02" : "Wheel_Left";
      }, Motion::Roll);
      ASSERT_EQ(layout.contacts.size(), 2u);
      EXPECT_EQ(layout.contacts[0].kind, Kind::Track);
      EXPECT_FLOAT_EQ(layout.contacts[0].y, 0.f);
    }

    TEST(
      GroundMarks,
      AnimatedFeetCanSitAboveARootHelper
    )
    {
      Model m;
      m.Pad(-.1f, -.1f, .2f, .2f, 0, -.08f);
      m.Pad(-2, -1, 1, 2, 1);
      m.Pad(1, -1, 1, 2, 2);
      const auto layout = Measure(m.points, m.indices, [](int) {
        return "D_001";
      }, Motion::Walk);
      ASSERT_EQ(layout.contacts.size(), 2u);
      EXPECT_EQ(layout.contacts.front().kind, Kind::Foot);
    }

    TEST(
      GroundMarks,
      OpenTreadWallsHaveNoAreaAtTheFirstCut
    )
    {
      Model m;
      for (float x : {-2.f, 1.f}) {
        const auto start = m.points.size();
        m.Pad(x, -2, 1, 4);
        for (size_t i = start; i < start + 4; ++i) {
          m.points[i].mLocalPositionX = x;
          m.points[i].mLocalPositionY = (i % 2) * .13f;
        }
        m.Pad(x, -2, 1, 4, 0, .13f);
      }
      const auto layout = m.Fit();
      ASSERT_EQ(layout.contacts.size(), 2u);
      EXPECT_EQ(layout.contacts.front().kind, Kind::Track);
      EXPECT_NEAR(layout.contacts.front().width, 1.f, .05f);
    }

    TEST(
      GroundMarks,
      UnsupportedWalkingMeshLeavesNoTrack
    )
    {
      Model m;
      m.Pad(-1, -1, 2, 2, 0);
      EXPECT_TRUE(Measure(
                    m.points,
                    m.indices,
                    [](int) {
        return "Root";
      },
                    Motion::Walk
      )
                    .contacts.empty());
    }

    TEST(
      GroundMarks,
      FindsSeparateTreadsOnOneRigidBody
    )
    {
      Model m;
      m.Pad(-2, -3, 1, 6);
      m.Pad(1, -3, 1, 6);
      m.Pad(-2, -3, 4, 6, 0, .5f);
      auto rig = m.Fit();
      ASSERT_EQ(rig.contacts.size(), 2u);
      EXPECT_EQ(rig.contacts[0].kind, Kind::Track);
      EXPECT_NEAR(rig.contacts[0].width, 1, .07);
      EXPECT_NEAR(rig.contacts[1].x, 1.5, .07);
      EXPECT_NEAR(rig.contacts[0].length, 6, .1);
    }
    TEST(
      GroundMarks,
      TyresOnOneLineLeaveOnePath
    )
    {
      Model m;
      for (float x : {-1.5f, 1.f})
        for (float z : {-2.f, 0.f, 2.f})
          m.Pad(x, z, .5f, .3f, 2);
      const auto rig = m.Fit();
      ASSERT_EQ(rig.contacts.size(), 2u);
      EXPECT_EQ(rig.contacts.front().kind, Kind::Wheel);
      EXPECT_NEAR(rig.contacts.front().width, .5, .06);
      EXPECT_LT(rig.contacts.front().length, 1.f);
    }
    TEST(
      GroundMarks,
      KeepsGapBetweenToesAndIgnoresRaisedSole
    )
    {
      Model m;
      m.Pad(-1, -1, 2, 1, 1);
      m.Pad(-1, 0, .5f, 1, 1);
      m.Pad(.5f, 0, .5f, 1, 1);
      m.Pad(-1, 0, 2, 1, 1, .3f);
      const auto rig = m.Fit();
      ASSERT_EQ(rig.contacts.size(), 1u);
      const auto& foot = rig.contacts.front();
      EXPECT_EQ(foot.kind, Kind::Foot);
      EXPECT_TRUE(foot.sole[8][16]);
      EXPECT_FALSE(foot.sole[24][16]);
      EXPECT_TRUE(foot.sole[24][4]);
      EXPECT_TRUE(foot.sole[24][27]);
      EXPECT_NEAR(foot.area, 3, .2);
    }
    TEST(
      GroundMarks,
      RejectsBadOrEmptyGeometry
    )
    {
      Model m;
      EXPECT_TRUE(m.Fit().contacts.empty());
      m.Pad(0, 0, 1, 1, 1);
      m.indices = {0, 1, 79};
      EXPECT_TRUE(m.Fit().contacts.empty());
      m.indices = {0, 1, 2};
      m.points.front().mLocalPositionX = std::numeric_limits<float>::infinity();
      EXPECT_TRUE(m.Fit().contacts.empty());
    }
    TEST(
      GroundMarks,
      ScaleAndContactAreaAffectFiniteLifetime
    )
    {
      EXPECT_LT(Lifetime(.4f, .04f), Lifetime(4.f, 4.f));
      EXPECT_LT(Lifetime(2, .1f), Lifetime(2, 1));
      EXPECT_GT(Lifetime(0, 0), 0);
      EXPECT_LE(Lifetime(1000, 100000), 600);
      EXPECT_EQ(Opacity(60, 60), 0);
      EXPECT_GT(Opacity(36, 60), Opacity(55, 60));
    }
    TEST(
      GroundMarks,
      NeverJoinUnobservedOrDiscontinuousMotion
    )
    {
      EXPECT_TRUE(Continuous(1, .3f, 4));
      EXPECT_FALSE(Continuous(2, .3f, 4));
      EXPECT_FALSE(Continuous(-1, .3f, 4));
      EXPECT_FALSE(Continuous(1, 35, 4));
    }
    TEST(
      GroundMarks,
      ThinLanesStayInsideTheStanceAndLargeTreadsKeepTheirWidth
    )
    {
      EXPECT_FLOAT_EQ(LaneWidth(.0856f, 1.f), .125f);
      EXPECT_FLOAT_EQ(LaneWidth(.014f, 1.4f), .056f);
      EXPECT_LE(LaneWidth(.04f, .5f), .09f);
      EXPECT_FLOAT_EQ(LaneWidth(.6f, 2.f), .6f);
      EXPECT_FLOAT_EQ(LaneWidth(0, 1.f), 0);
    }
    TEST(
      GroundMarks,
      ViewRangeMatchesTheFadeLimitAndCapsLongStrips
    )
    {
      EXPECT_FLOAT_EQ(ViewRange(.5f), 115.f);
      EXPECT_FLOAT_EQ(ViewRange(3.f), 200.f);
    }
    TEST(
      GroundMarks,
      OnlyVisibleChassisContributeToTheFit
    )
    {
      Model m;
      for (float x : {-2.f, 1.f})
        m.Pad(x, -3, 1, 6);
      auto stock = m.Fit();
      for (float x : {-5.f, 4.f})
        for (float z : {-3.f, 1.f})
          m.Pad(x, z, 1, .45f, 2, -.6f);
      auto fit = [&](unsigned hidden) {
        return Measure(m.points, m.indices, [](int i) {
          return i == 2 ? "Upgrade" : "Body";
        }, Motion::Roll, std::bitset<256>(hidden));
      };
      const auto base = fit(4);
      ASSERT_EQ(base.contacts.size(), 2u);
      EXPECT_EQ(base.contacts[0].kind, Kind::Track);
      EXPECT_FLOAT_EQ(base.area, stock.area);
      EXPECT_FLOAT_EQ(base.span, stock.span);
      const auto changed = fit(1);
      ASSERT_EQ(changed.contacts.size(), 2u);
      EXPECT_EQ(changed.contacts[0].kind, Kind::Wheel);
      EXPECT_GT(changed.span, base.span);
      EXPECT_TRUE(fit(5).contacts.empty());
    }

    TEST(
      GroundMarks,
      OpenBottomRequiresAnEnclosedCrossSection
    )
    {
      Model m;
      const auto wall = [&](float x, float z, float u, float v) {
        const auto start = m.points.size();
        m.Pad(x, z, 0, 0);
        for (int i = 0; i < 4; ++i) {
          auto& p = m.points[start + i];
          p.mLocalPositionY = (i / 2) * .5f;
          if (i % 2) {
            p.mLocalPositionX = u;
            p.mLocalPositionZ = v;
          }
        }
      };
      for (float x : {-2.f, 1.f}) {
        wall(x, -3, x, 3);
        wall(x + 1, -3, x + 1, 3);
      }
      EXPECT_TRUE(m.Fit().contacts.empty());
      for (float x : {-2.f, 1.f}) {
        wall(x, -3, x + 1, -3);
        wall(x, 3, x + 1, 3);
      }
      const auto layout = m.Fit();
      ASSERT_EQ(layout.contacts.size(), 2u);
      EXPECT_NEAR(layout.area, 12.f, .1f);
      EXPECT_NEAR(layout.contacts.front().width, 1.f, .03f);
      EXPECT_EQ(layout.contacts.front().kind, Kind::Track);
    }

    TEST(
      GroundMarks,
      ThreeSeparatedAxlesAreNotASplitPairOfBelts
    )
    {
      Model m;
      for (float x : {-2.f, 1.f})
        for (float z : {-5.f, 4.f})
          m.Pad(x, z, 1, 1.45f);
      const auto pair = m.Fit();
      ASSERT_EQ(pair.contacts.size(), 2u);
      EXPECT_EQ(pair.contacts.front().kind, Kind::Track);
      for (float x : {-2.f, 1.f})
        m.Pad(x, -2, 1, 1.45f);
      const auto triple = m.Fit();
      ASSERT_EQ(triple.contacts.size(), 2u);
      EXPECT_EQ(triple.contacts.front().kind, Kind::Wheel);
      EXPECT_NEAR(triple.contacts.front().length, 1.45f, .08f);
    }

    TEST(
      GroundMarks,
      IncompleteStripsCanGrowWithoutBridgingTurnsOrReversals
    )
    {
      const float length = StripLength(.59f, .86f);
      EXPECT_TRUE(CanExtend(.32f, 0, .32f, 0, .59f, length));
      EXPECT_FALSE(CanExtend(.32f, 0, -.32f, 0, .59f, length));
      EXPECT_FALSE(CanExtend(.32f, 0, 0, .32f, .59f, length));
      EXPECT_FALSE(CanExtend(length, 0, .1f, 0, .59f, length));
      EXPECT_FALSE(CanExtend(.32f, 0, .32f, .05f, .08f, length));
    }
    TEST(
      GroundMarks,
      CruisingSpeedCanCoverTheRestOfAStrip
    )
    {
      const float length = StripLength(.12f, .16f);
      EXPECT_TRUE(CanExtend(.31f, 0, .31f, 0, .12f, length));
      EXPECT_FALSE(CanExtend(.62f, 0, .31f, 0, .12f, length));
      EXPECT_FALSE(CanExtend(2.3f, 0, .3f, 0, 1.f, 2.5f));
    }
    TEST(
      GroundMarks,
      ScreenWidthIsBoundedAndOnlyRaisedAtDistance
    )
    {
      EXPECT_FLOAT_EQ(DisplayScale(Kind::Wheel, .12f, .01f), 1.f);
      EXPECT_NEAR(DisplayScale(Kind::Wheel, .12f, .0225f), 1.5f, .001f);
      EXPECT_FLOAT_EQ(DisplayScale(Kind::Wheel, .12f, .06f), 2.f);
      EXPECT_FLOAT_EQ(DisplayScale(Kind::Foot, .04f, .1f), 2.4f);
      EXPECT_FLOAT_EQ(DisplayScale(Kind::Foot, .15f, .035f, true), 3.2f);
      EXPECT_FLOAT_EQ(DisplayScale(Kind::Foot, 1.92f, .035f, true), 1.f);
      EXPECT_FLOAT_EQ(DisplayScale(Kind::Track, .1f, .2f), 1.75f);
      EXPECT_FLOAT_EQ(DisplayScale(Kind::Track, .1f, -1.f), 1.f);
    }
    TEST(
      GroundMarks,
      ASmallSupportingPatchScalesTheFractureWithTheChassis
    )
    {
      Contact pad{Kind::Foot, 3, 0, 0, 0, .015f, .025f, .0003f};
      EXPECT_NEAR(FractureDiameter(pad, 1.f), .24f, .0001f);
      EXPECT_NEAR(FractureDiameter(pad, 5.f), 1.2f, .0001f);
      EXPECT_FLOAT_EQ(FractureDiameter(pad, .2f), 0);
      pad.kind = Kind::Wheel;
      EXPECT_FLOAT_EQ(FractureDiameter(pad, 1.f), 0);
      pad.kind = Kind::Foot;
      pad.length = .25f;
      EXPECT_FLOAT_EQ(FractureDiameter(pad, 1.f), 0);
      pad.length = .09f;
      pad.width = .1f;
      pad.area = .008f;
      EXPECT_FLOAT_EQ(FractureDiameter(pad, 1.f), 0);
    }

    TEST(
      GroundMarks,
      SmallFeetAreRelativeToTheChassisAndDoNotDependOnZoom
    )
    {
      for (float s : {.25f, 1.f, 8.f, 48.f}) {
        Contact f{Kind::Foot, 7, 0, 0, 0, .03f * s, .05f * s, .0015f * s * s};
        EXPECT_FLOAT_EQ(.24f * s, FractureDiameter(f, s));
        f.length = .11f * s;
        EXPECT_FLOAT_EQ(0, FractureDiameter(f, s));
        f.length = .08f * s;
        f.width = .07f * s;
        f.area = .004f * s * s;
        EXPECT_FLOAT_EQ(0, FractureDiameter(f, s));
        f.kind = Kind::Track;
        f.area = .001f * s * s;
        EXPECT_FLOAT_EQ(0, FractureDiameter(f, s));
      }
    }

    TEST(
      GroundMarks,
      SmallContactThresholdsIncludeBothLimits
    )
    {
      Contact f{Kind::Foot, 4, 0, 0, 0, .04f, .10f, .003f};
      EXPECT_FLOAT_EQ(.24f, FractureDiameter(f, 1.f));
      f.area = .00301f;
      EXPECT_EQ(0, FractureDiameter(f, 1.f));
      f.area = .002f;
      f.length = .10001f;
      EXPECT_EQ(0, FractureDiameter(f, 1.f));
    }

    TEST(
      GroundMarks,
      CracksStayOutsideTheSoleAndItsToeGap
    )
    {
      Contact pad{Kind::Foot, 7, 0, 0, 0, .04f, .04f, .0012f};
      const float diameter = FractureDiameter(pad, 1.f);
      const auto empty = FracturedSole(pad, diameter);
      for (const auto& row : empty.cracks)
        EXPECT_EQ(std::ranges::max(row), 0);
      for (auto& row : pad.sole)
        for (int i = 0; i < kResolution; ++i)
          if (i < 11 || i >= 21)
            row.set(i);
      const auto tile = FracturedSole(pad, diameter);
      const int n = FootTile::side;
      int contact = 0, cuts = 0, edge = 0, light = 0;
      for (int z = 0; z < n; ++z)
        for (int x = 0; x < n; ++x) {
          if (tile.sole[z][x])
            ++contact;
          const int depth = tile.cracks[z][x];
          if (!depth)
            continue;
          ++cuts;
          if (depth < 80)
            ++light;
          ASSERT_TRUE(x > 0 && x < n - 1 && z > 0 && z < n - 1);
          EXPECT_FALSE(tile.sole[z][x]);
          EXPECT_FALSE(x >= 22 && x <= 41 && z >= 22 && z <= 41);
          if (tile.sole[z][x - 1] || tile.sole[z][x + 1] || tile.sole[z - 1][x] || tile.sole[z + 1][x])
            ++edge;
        }
      EXPECT_FALSE(tile.sole[32][32]);
      EXPECT_GT(contact, 170);
      EXPECT_GT(edge, 1);
      EXPECT_GT(cuts, 20);
      EXPECT_LT(cuts, contact);
      EXPECT_GT(light, 5);
      EXPECT_EQ(tile.cracks, FracturedSole(pad, diameter).cracks);
      ++pad.bone;
      const auto other = FracturedSole(pad, diameter);
      EXPECT_EQ(tile.sole, other.sole);
      EXPECT_NE(tile.cracks, other.cracks);
    }

    TEST(
      GroundMarks,
      SmallPanIsMeasuredFromTheBatchView
    )
    {
      MarkView base{};
      base.eye = {300, 60, 250};
      base.pixel = {0, -.001f, .0001f, .23f};
      auto pan = base;
      EXPECT_TRUE(base.Covers(pan, 0));
      pan.eye[0] += .25f;
      pan.planes[2][3] += .25f;
      EXPECT_TRUE(base.Covers(pan, .035f));
      EXPECT_FALSE(base.Covers(pan, 0));
      pan.eye[0] += .35f;
      EXPECT_FALSE(base.Covers(pan, .035f));
    }

    TEST(
      GroundMarks,
      AZoomOrAClippingPlaneCanInvalidateTheSameEye
    )
    {
      const MarkView base{};
      MarkView pan{};
      pan.planes[0][3] = MarkView::border + .01f;
      EXPECT_FALSE(base.Covers(pan, .025f));
      pan = base;
      pan.planes[5][1] = .003f;
      EXPECT_FALSE(base.Covers(pan, .025f));
      pan = base;
      pan.pixel[3] += .0001f;
      EXPECT_TRUE(base.Covers(pan, .025f));
      EXPECT_FALSE(base.Covers(pan, .01f));
      pan.pixel[0] = .00001f;
      EXPECT_FALSE(base.Covers(pan, .025f));
    }

    TEST(
      GroundMarks,
      RequiresLiftBetweenStrikes
    )
    {
      Step step;
      EXPECT_FALSE(step.Touch(0, .1f));
      EXPECT_FALSE(step.Touch(0, .1f));
      EXPECT_FALSE(step.Touch(.23f, .1f));
      EXPECT_TRUE(step.Touch(.08f, .1f));
      EXPECT_FALSE(step.Touch(.12f, .1f));
      EXPECT_FALSE(step.Touch(.05f, .1f));
    }
  } // namespace
} // namespace moho::groundmarks
