// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// The tick of ground units computed from its inputs (src/moho/unit/UnitTickCompute.h) on real units without a game:
// what it computes is what the ordinary tick does, a wrong bit in its record is found, and it changes nothing itself.

#include "scfa/core/reflection/Reflection.h"

#if SCFA_ARCH_64BIT

#include <cstddef>
#include <cstring>
#include <functional>
#include <memory>
#include <new>
#include <sstream>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "UnitTickWorld.h"
#include "moho/ai/CAiSteeringImpl.h"
#include "moho/animation/CAniActor.h"
#include "moho/animation/CAniPose.h"
#include "moho/animation/CAniSkel.h"
#include "moho/resource/blueprints/RUnitBlueprint.h"
#include "moho/sim/COGrid.h"
#include "moho/sim/CRandomStream.h"
#include "moho/sim/CSimConVarInstanceBase.h"
#include "moho/sim/STIMap.h"
#include "moho/sim/Sim.h"
#include "moho/task/CTaskThread.h"
#include "moho/unit/CUnitCommandQueue.h"
#include "moho/unit/CUnitMotion.h"
#include "moho/unit/UnitTickCapture.h"
#include "moho/unit/UnitTickCompute.h"
#include "moho/unit/core/Unit.h"
#include "scfa/core/containers/ReadArchive.h"

namespace
{
  using moho::EUnitTickSerial;
  using namespace unit_tick_world;

  class UnitTickSplit : public ::testing::Test
  {
  protected:
    UnitTickSplit()
    {
      SetUpGroundBlueprint(mBlueprint);
    }

    ~UnitTickSplit() override
    {
      moho::sim_UnitComputeCheck = false;
    }

    /// Computes `ground`'s tick, lets `spoil` change the record, runs the ordinary tick and names the difference.
    [[nodiscard]] static std::string Compare(
      GroundUnit& ground,
      const std::function<void(moho::SUnitTickRecord&)>& spoil = {}
    )
    {
      const auto input = std::make_unique<moho::SUnitTickInput>();
      const auto record = std::make_unique<moho::SUnitTickRecord>();
      moho::SUnitTickReads reads;
      EUnitTickSerial reason = moho::UNIT_CaptureTick(*ground.unit, false, *input, reads);
      if (reason == EUnitTickSerial::None) {
        reason = moho::UNIT_ComputeTick(*input, *record);
      }
      if (reason != EUnitTickSerial::None) {
        return std::string("not split: ") + moho::UNIT_TickSerialName(reason);
      }
      if (spoil) {
        spoil(*record);
      }
      int result = 0;
      const char* const difference = moho::UNIT_CheckTick(*ground.unit, *input, *record, result);
      return difference != nullptr ? difference : "";
    }

    moho::RUnitBlueprint mBlueprint{nullptr, moho::RResId{}};
  };
} // namespace

TEST_F(
  UnitTickSplit,
  AStandingUnitIsComputedExactly
)
{
  World world(mBlueprint, kApart);
  EXPECT_EQ(Compare(*world.first), "") << "the first tick puts it on the ground";
  EXPECT_FALSE(world.first->motion.mProcessSurfaceCollision);
  EXPECT_EQ(Compare(*world.first), "");
  world.first->unit->mVarDat.mHealth = 80.0f;
  world.first->unit->mUnitVarDat.mAttributes.regenRate = 3.0f;
  EXPECT_EQ(Compare(*world.first), "");
  EXPECT_GT(world.first->unit->mVarDat.mHealth, 80.0f);
}

TEST_F(
  UnitTickSplit,
  AMovingUnitThatPushesAnotherIsComputedExactly
)
{
  World world(mBlueprint);
  world.first->Drive(0.35f);
  EXPECT_EQ(Compare(*world.first), "");
  EXPECT_TRUE(world.first->motion.mIsBeingPushed) << "the units touch, so the test covers a push";
  EXPECT_TRUE(world.second->motion.mIsBeingPushed);
  EXPECT_EQ(Compare(*world.first), "") << "a pushed unit brakes";
}

TEST_F(
  UnitTickSplit,
  ALinkThatLeavesBesideTheSteeringsIsNoDifference
)
{
  World world(mBlueprint, kApart); // a push wakes the steering, and then the check leaves it out
  moho::CAiSteeringImpl steering;
  world.first->unit->AiSteering = &steering;
  // The steering's link to the other unit points on to the one that holds it as the formation's leader, and the tick
  // takes that one out, as the first unit is in no formation.
  world.first->unit->mInfoCache.mFormationLeadRef.Set(world.second->unit.get());
  steering.mCollisionInfo.mUnit.Set(world.second->unit.get());
  ASSERT_NE(steering.mCollisionInfo.mUnit.nextInOwner, nullptr);
  EXPECT_EQ(Compare(*world.first), "");
  EXPECT_EQ(steering.mCollisionInfo.mUnit.nextInOwner, nullptr) << "or the test proves nothing";
  EXPECT_EQ(steering.mCollisionInfo.mUnit.GetObjectPtr(), world.second->unit.get());
  steering.mCollisionInfo.mUnit.Set(nullptr);
  world.first->unit->AiSteering = nullptr;
}

TEST_F(
  UnitTickSplit,
  AWrongBitInTheRecordIsFound
)
{
  using Record = moho::SUnitTickRecord;
  const auto flip = [](float& value) {
    auto* const bytes = reinterpret_cast<unsigned char*>(&value);
    bytes[0] = static_cast<unsigned char>(bytes[0] ^ 1u);
  };
  const struct
  {
    const char* mName;
    std::function<void(Record&)> mSpoil;
  } cases[] = {
    {"velocity",
     [&](Record& r) {
    flip(r.mMotion.mVelocity.x);
  }},
    {"last position",
     [&](Record& r) {
    flip(r.mMotion.mPos.z);
  }},
    {"pending transform",
     [&](Record& r) {
    flip(r.mPending.pos_.y);
  }},
    {"top speed",
     [&](Record& r) {
    flip(r.mFormationTopSpeed);
  }},
    {"stun ticks",
     [&](Record& r) {
    r.mStunTicks ^= 1;
  }},
    {"motion of a unit it touches",
     [&](Record& r) {
    flip(r.mPushes[0].mImpulse.x);
  }},
    {"contact links",
     [&](Record& r) {
    r.mLinksContacts = false;
  }},
    {"noted gather", [&](Record& r) {
    r.mNotesGather = false;
  }},
  };
  for (const auto& wrong : cases) {
    World world(mBlueprint);
    world.first->Drive(0.35f);
    EXPECT_EQ(Compare(*world.first, wrong.mSpoil), wrong.mName);
  }
}

TEST_F(
  UnitTickSplit,
  ATickItCannotSplitLeavesNothingChanged
)
{
  const struct
  {
    EUnitTickSerial mReason;
    std::function<void(World&)> mSetUp;
  } cases[] = {
    {EUnitTickSerial::Fuel,
     [](World& w) {
    w.first->motion.mFuelUseTime = 1.0f;
  }},
    {EUnitTickSerial::BeingBuilt,
     [](World& w) {
    w.first->unit->mVarDat.mIsBeingBuilt = 1;
  }},
    {EUnitTickSerial::Layer,
     [](World& w) {
    w.first->unit->mVarDat.mLayerMask = moho::LAYER_Water;
  }},
    // These come up in the middle of the computation.
    {EUnitTickSerial::HorzEvent,
     [](World& w) {
    w.first->motion.mHorzEvent = kTopSpeed;
  }},
    {EUnitTickSerial::TerrainType,
     [](World& w) {
    w.first->unit->CurrentTerrainType = 7u;
  }},
    {EUnitTickSerial::RandomPush,
     [](World& w) {
    w.first->unit->mVarDat.mLastTransform.pos_ = w.second->unit->GetPosition();
  }},
    {EUnitTickSerial::HealthStep, [](World& w) {
    w.first->unit->mVarDat.mHealth = 74.9f;
    w.first->unit->mUnitVarDat.mAttributes.regenRate = 10.0f;
  }},
  };
  for (const auto& rare : cases) {
    SCOPED_TRACE(moho::UNIT_TickSerialName(rare.mReason));
    World world(mBlueprint);
    world.first->Drive(0.35f);
    rare.mSetUp(world);
    const auto unit = BytesOf(*world.first->unit);
    const auto motion = BytesOf(world.first->motion);
    const auto other = BytesOf(world.second->motion);
    const auto random = BytesOf(world.random);

    const auto input = std::make_unique<moho::SUnitTickInput>();
    const auto record = std::make_unique<moho::SUnitTickRecord>();
    moho::SUnitTickReads reads;
    EUnitTickSerial reason = moho::UNIT_CaptureTick(*world.first->unit, false, *input, reads);
    if (reason == EUnitTickSerial::None) {
      reason = moho::UNIT_ComputeTick(*input, *record);
    }
    EXPECT_EQ(reason, rare.mReason) << moho::UNIT_TickSerialName(reason);
    EXPECT_EQ(unit, BytesOf(*world.first->unit));
    EXPECT_EQ(motion, BytesOf(world.first->motion));
    EXPECT_EQ(other, BytesOf(world.second->motion));
    EXPECT_EQ(random, BytesOf(world.random));
  }
}

#endif
