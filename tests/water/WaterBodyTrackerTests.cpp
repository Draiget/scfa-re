// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
// The body tracker of the water simulation (src/moho/terrain/water/HullDisplacement.h): a body that stays at the pose
// its bins were worked out from is only kept (Hold), one that moved goes through Update and emits the change. Pure C++.

#include <vector>

#include <gtest/gtest.h>

#include "moho/terrain/water/HullDisplacement.h"
#include "moho/terrain/water/HullFoot.h"

TEST(
  WaterBodyTracker,
  UsesACrossingHullOnlyWhenTheDistantMeshEndsAtTheWaterline
)
{
  using moho::water::MissingHullDraft;
  EXPECT_TRUE(MissingHullDraft(0.0f, -1.5f, 13.0f));
  EXPECT_TRUE(MissingHullDraft(-6.1e-8f, -1.5f, 13.0f)); // UEF frigate
  EXPECT_TRUE(MissingHullDraft(6.1e-8f, -1.5f, 13.0f));
  EXPECT_FALSE(MissingHullDraft(-0.01f, -1.5f, 13.0f));
  EXPECT_FALSE(MissingHullDraft(0.4f, -1.5f, 13.0f));
  EXPECT_FALSE(MissingHullDraft(0.0f, 0.0f, 13.0f));
  EXPECT_FALSE(MissingHullDraft(0.0f, -1.5f, -0.2f));
}

namespace
{
  void Check(
    const bool condition,
    const char* const what
  )
  {
    EXPECT_TRUE(condition) << what;
  }

  moho::water::BodyPose PoseAt(
    const float x,
    const void* const shape
  )
  {
    moho::water::BodyPose pose;
    pose.values[0] = x;
    pose.values[7] = pose.values[8] = pose.values[9] = 1.0f;
    pose.shape = shape;
    return pose;
  }
} // namespace

TEST(
  WaterBodyTracker,
  WeightsTheWaterlineByTheBeamInWorldUnits
)
{
  using namespace moho::water;
  HullFoot hull;
  hull.nx = 4;
  hull.nz = 12;
  hull.cellX = 0.75f;
  hull.cellZ = 1.0f;
  const float layer = WakeLayer(hull, 1.0f, 1.0f);
  EXPECT_NEAR(layer, 0.24f, 1e-6f);
  EXPECT_FLOAT_EQ(WakeLayer(hull, 0.25f, 1.0f), 0.18f);
  EXPECT_FLOAT_EQ(WakeLayer(hull, 2.0f, 1.0f), 0.32f);
  EXPECT_FLOAT_EQ(WakeLayer(hull, 2.0f, 0.25f), layer);
  EXPECT_FLOAT_EQ(WakeDraft(0.0f, layer), 0.0f);
  EXPECT_GT(WakeDraft(0.1f, layer), 0.1f);
  EXPECT_FLOAT_EQ(WakeDraft(layer, layer), layer);
  EXPECT_GT(WakeDraft(1.0f, layer), WakeDraft(0.5f, layer));
  EXPECT_LT(WakeDraft(1.0f, layer), 2.0f * layer);
}

TEST(
  WaterBodyTracker,
  BroadHullsEaseTheWashWithoutChangingTheBow
)
{
  using namespace moho::water;
  HullFoot hull;
  hull.nx = 4;
  hull.nz = 12;
  const float narrow = WakeWashFoam(hull, 0.5f, 1.0f);
  const float broad = WakeWashFoam(hull, 1.0f, 1.0f);
  EXPECT_FLOAT_EQ(narrow, kBodyWashFoam);
  EXPECT_GT(broad, kBodyBowFoam);
  EXPECT_LT(broad, WakeWashFoam(hull, 0.75f, 1.0f));
  EXPECT_FLOAT_EQ(broad, WakeWashFoam(hull, 2.0f, 1.0f));
  EXPECT_FLOAT_EQ(BodyFoam(0.0f, broad), 0.0f);
  EXPECT_FLOAT_EQ(BodyFoam(0.5f, broad), 0.5f * kBodyBowFoam);
  EXPECT_FLOAT_EQ(BodyFoam(-0.5f, narrow), 0.5f * kBodyWashFoam);
  EXPECT_LT(BodyFoam(-0.5f, broad), BodyFoam(-0.5f, narrow));
  EXPECT_FLOAT_EQ(BodyFoam(-0.5f, broad), BodyFoam(-0.125f, broad) + BodyFoam(-0.375f, broad));
}

TEST(
  WaterBodyTracker,
  TheTwoSidesOfAWakeStillBalance
)
{
  using namespace moho::water;
  HullFoot hull;
  hull.nx = hull.nz = 1;
  hull.has[0] = true;
  hull.bottom[0] = -0.8f;
  hull.top[0] = 0.2f;
  const auto rotate = [](float x, float y, float z, float& wx, float& wy, float& wz) {
    wx = x;
    wy = y;
    wz = z;
  };
  BodyTracker tracker;
  std::vector<BodyBin> bins;
  std::vector<float> changes;
  const auto sample = [&](float x, float y) {
    bins.clear();
    BodyBins(hull, x, y, 0.f, 1.f, 1.f, 1.f, 0.f, rotate, bins);
    tracker.BeginFrame();
    tracker.Update(&hull, bins, [&](float, float, float d) {
      changes.push_back(d);
    });
    tracker.EndFrame();
  };
  sample(0.f, 0.f);
  sample(1.f, 0.f);
  const float draft = WakeDraft(0.8f, WakeLayer(hull, 1.f, 1.f));
  ASSERT_EQ(changes.size(), 2U);
  EXPECT_FLOAT_EQ(changes[0], -draft);
  EXPECT_FLOAT_EQ(changes[1], draft);
  sample(1.f, 0.f);
  EXPECT_EQ(changes.size(), 2U);
  sample(1.f, 2.f);
  EXPECT_TRUE(bins.empty());
}

TEST(
  WaterBodyTracker,
  HoldsAStillBodyAndUpdatesAMovedOne
)
{
  using moho::water::BodyBin;
  using moho::water::BodyTracker;
  int shapeA = 0;
  int shapeB = 0;
  int body = 0;
  BodyTracker tracker;
  int emitted = 0;
  const auto emit = [&](const float, const float, const float) {
    ++emitted;
  };

  tracker.BeginFrame();
  Check(!tracker.Hold(&body, PoseAt(1.0f, &shapeA)), "a body never seen is not held");
  std::vector<BodyBin> bins = {{0, 0, 1.0f}, {1, 0, 2.0f}};
  tracker.Update(&body, bins, emit);
  tracker.Remember(&body, PoseAt(1.0f, &shapeA));
  Check(emitted == 0, "the first update of a body emits nothing");
  tracker.EndFrame();
  Check(tracker.Size() == 1, "the body is tracked");

  tracker.BeginFrame();
  Check(tracker.Hold(&body, PoseAt(1.0f, &shapeA)), "the same pose is held");
  tracker.EndFrame();
  Check(tracker.Size() == 1, "a held body is kept by EndFrame");

  tracker.BeginFrame();
  Check(!tracker.Hold(&body, PoseAt(1.5f, &shapeA)), "another position is not held");
  Check(!tracker.Hold(&body, PoseAt(1.0f, &shapeB)), "another shape is not held");
  bins = {{0, 0, 1.0f}, {1, 0, 3.0f}, {2, 0, 0.5f}};
  tracker.Update(&body, bins, emit);
  Check(emitted == 2, "the moved body emits the two bins that changed");
  Check(!tracker.Hold(&body, PoseAt(1.5f, &shapeA)), "after an Update the old pose does not hold until Remember");
  tracker.Remember(&body, PoseAt(1.5f, &shapeA));
  tracker.EndFrame();

  tracker.BeginFrame();
  Check(tracker.Hold(&body, PoseAt(1.5f, &shapeA)), "the new pose is held");
  tracker.EndFrame();

  tracker.BeginFrame();
  tracker.EndFrame();
  Check(tracker.Size() == 0, "a body that is neither held nor updated is forgotten");

  tracker.BeginFrame();
  Check(!tracker.Hold(&body, PoseAt(1.5f, &shapeA)), "a forgotten body is not held");
}

TEST(
  WaterBodyTracker,
  WorksABodyOutWhenItMoves
)
{
  using moho::water::BodyBin;
  using moho::water::BodyTracker;
  int shapeA = 0;
  int shapeB = 0;
  int body = 0;
  BodyTracker tracker;
  int emitted = 0;
  float sum = 0.0f;
  const auto emit = [&](const float, const float, const float delta) {
    ++emitted;
    sum += delta;
  };

  tracker.BeginFrame();
  EXPECT_TRUE(tracker.SeeFirst(&body, PoseAt(1.0f, &shapeA)));
  tracker.EndFrame();
  EXPECT_EQ(tracker.Size(), 1U);

  tracker.BeginFrame();
  EXPECT_TRUE(tracker.Hold(&body, PoseAt(1.0f, &shapeA))) << "seen and still: held";
  tracker.EndFrame();

  // It moves: the bins of before are worked out first and emit nothing, the change from them is emitted.
  tracker.BeginFrame();
  EXPECT_FALSE(tracker.Hold(&body, PoseAt(2.0f, &shapeA)));
  EXPECT_FALSE(tracker.SeeFirst(&body, PoseAt(2.0f, &shapeA)));
  ASSERT_NE(tracker.EarlierPose(&body), nullptr);
  EXPECT_EQ(tracker.EarlierPose(&body)->values[0], 1.0f);
  std::vector<BodyBin> bins = {{0, 0, 1.0f}, {1, 0, 2.0f}};
  tracker.Update(&body, bins, emit, true);
  EXPECT_EQ(emitted, 0);
  EXPECT_EQ(tracker.EarlierPose(&body), nullptr);
  bins = {{1, 0, 2.0f}, {2, 0, 1.0f}};
  tracker.Update(&body, bins, emit);
  tracker.Remember(&body, PoseAt(2.0f, &shapeA));
  EXPECT_EQ(emitted, 2) << "the bin it left and the bin it entered";
  EXPECT_FLOAT_EQ(sum, 0.0f);
  tracker.EndFrame();

  // It moves on: the bins are known, nothing to work out twice.
  tracker.BeginFrame();
  EXPECT_FALSE(tracker.SeeFirst(&body, PoseAt(3.0f, &shapeA)));
  EXPECT_EQ(tracker.EarlierPose(&body), nullptr);

  // Another level of detail: seen anew, nothing is emitted for it.
  EXPECT_TRUE(tracker.SeeFirst(&body, PoseAt(3.0f, &shapeB)));
  ASSERT_NE(tracker.EarlierPose(&body), nullptr);
  EXPECT_EQ(emitted, 2);
}
