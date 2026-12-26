// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// The sync walk in chunks (sim_SyncWalkChunks, src/moho/sim/SyncWalkChunks.cpp) and the array beside the dirty list it
// reads (sim_DirtyEntityOrder), on real units without a game: the packet has the one-by-one walk's records in its
// order.

#include "scfa/core/reflection/Reflection.h"

#if SCFA_ARCH_64BIT

#include <cstddef>
#include <memory>
#include <new>
#include <sstream>
#include <vector>

#include <gtest/gtest.h>

#include "moho/animation/CAniActor.h"
#include "moho/sim/Sim.h"
#include "moho/sim/SimDriver.h"
#include "moho/sim/SimWorkerPool.h"
#include "moho/sim/SyncWalkChunks.h"
#include "moho/sim/UnitUpdateFill.h"
#include "moho/unit/core/Unit.h"
#include "scfa/core/containers/ReadArchive.h"

namespace
{
  /// A unit in no game, constructed as a load does it.
  std::unique_ptr<moho::Unit> LoneUnit()
  {
    const auto noSim = std::make_shared<std::istringstream>("0"); // the null pointer's marker
    const std::unique_ptr<scfa::ReadArchive> archive(scfa::CreateTextReadArchive(noSim));
    scfa::SerConstructResult result;
    moho::Unit::MemberConstruct(*archive, 0, scfa::RRef{}, result);
    return std::unique_ptr<moho::Unit>(static_cast<moho::Unit*>(result.mInfo.object));
  }

  /// What a client reads of one record.
  struct SSeen
  {
    moho::EntId id;
    float a; // health or fuel ratio
    float b; // position or shield ratio
    int flag;

    friend bool operator==(const SSeen&, const SSeen&) = default;
  };

  struct SLanes
  {
    std::vector<SSeen> unitShort;
    std::vector<SSeen> unitWhole;
    std::vector<SSeen> entityShort;
    std::vector<SSeen> entityWhole;

    explicit SLanes(
      const moho::SSyncData& packet
    )
    {
      for (const auto& r : packet.mUnitHotUpdates) {
        unitShort.push_back({r.mEntityId, r.mData.mFuelRatio, r.mData.mShieldRatio, r.mReconFlags});
      }
      for (const auto& r : packet.mUnitUpdates) {
        unitWhole.push_back({r.mEntityId, r.mVariableData.mFuelRatio, r.mVariableData.mShieldRatio, r.mReconFlags});
      }
      for (const auto& r : packet.mEntityHotUpdates) {
        entityShort.push_back({r.mEntityId, r.mData.mHealth, r.mData.mCurTransform.pos_.x, r.mData.mRequestRefreshUI});
      }
      for (const auto& r : packet.mEntityUpdates) {
        entityWhole.push_back(
          {r.mEntityId,
           r.mVariableData.mHealth,
           r.mVariableData.mCurTransform.pos_.x,
           r.mVariableData.mRequestRefreshUI}
        );
      }
    }
  };

  /// What the walk without chunks does for one unit (Sim::Sync).
  void WalkOne(
    moho::Unit& unit,
    moho::SSyncData& packet
  )
  {
    moho::SSyncWalkResult result;
    unit.RefreshSyncBlock();
    unit.PrepareSyncWalk(result);
    if (result.mKind == moho::SSyncWalkResult::EKind::Serial) {
      unit.Entity::Sync(&packet);
      return;
    }
    ASSERT_EQ(result.mKind, moho::SSyncWalkResult::EKind::Records);
    if (result.mUnitHot && result.mEntityHot) {
      moho::QueueEntityHotUpdate(&packet, result.mEntityId, *result.mEntityData, result.mRequestRefreshUI);
      moho::QueueUnitHotUpdate(&packet, result.mEntityId, unit.VarDat());
    } else if (result.mUnitHot) {
      ASSERT_TRUE(moho::QueueSyncWalkEntityRecord(&packet, result));
      moho::QueueUnitHotUpdate(&packet, result.mEntityId, unit.VarDat());
      unit.mEntityColdSent = 1u;
    } else {
      ASSERT_TRUE(moho::QueueSyncWalkRecords(&packet, result));
      unit.mSyncColdSent = 1u;
      unit.mEntityColdSent = 1u;
    }
  }

  class SyncWalkChunks : public ::testing::Test
  {
  protected:
    static constexpr std::size_t kUnits = 700u;

    SyncWalkChunks()
    {
      new (&mSim->mCoordEntities) decltype(mSim->mCoordEntities)();
      new (&mSim->mDirtyOrder) decltype(mSim->mDirtyOrder)();
      mKeptHandles = moho::POSE_KeepClientHandles();
      moho::POSE_SetKeepClientHandles(false); // these units have no animation actor
      mSim->mSyncFilter.focusArmy = -1;       // an observer: every unit is visible
      moho::sim_Workers = 3;
      for (std::size_t i = 0; i < kUnits; ++i) {
        mUnits.push_back(LoneUnit());
        moho::Unit& unit = *mUnits.back();
        unit.SimulationRef = mSim;
        unit.id_ = static_cast<moho::EntId>(1000u + i);
        unit.mVarDat.mHealth = static_cast<float>(i) + 0.5f;
        unit.mVarDat.mCurTransform.pos_.x = static_cast<float>(i) * 3.0f;
        unit.VarDat().mFuelRatio = static_cast<float>(i) * 0.25f;
        unit.VarDat().mShieldRatio = -static_cast<float>(i);
      }
    }

    ~SyncWalkChunks() override
    {
      for (const std::unique_ptr<moho::Unit>& unit : mUnits) {
        unit->UnlinkDirty();
        unit->SimulationRef = nullptr;
      }
      mUnits.clear();
      using Order = decltype(mSim->mDirtyOrder);
      mSim->mDirtyOrder.~Order();
      moho::sim_Workers = 0;
      moho::POSE_SetKeepClientHandles(mKeptHandles);
    }

    /// The same mix of units each time: short and whole records, units synced one by one, and units that publish
    /// nothing; some moved to the list's end, some gone from it.
    void Arrange()
    {
      for (std::size_t i = 0; i < kUnits; ++i) {
        moho::Unit& unit = *mUnits[i];
        unit.UnlinkDirty();
        unit.NeedSyncGameData = false;
        unit.mInterfaceCreated = 1u;
        unit.mOnDestroyDispatched = 0u;
        unit.mQueueRelinkBlocked = i % 11u == 3u ? 0u : 1u; // 0: synced one by one, then leaves the list
        unit.mSyncColdSent = i % 5u == 1u ? 0u : 1u;        // 0: whole unit and entity records
        unit.mEntityColdSent = i % 7u == 2u ? 0u : 1u;      // 0: short unit, whole entity record
        unit.mVarDat.mRequestRefreshUI = i % 3u == 0u ? 1u : 0u;
        if (i % 13u == 5u) {
          unit.mOnDestroyDispatched = 1u; // publishes nothing
          unit.mInterfaceCreated = 0u;
        }
      }
      for (std::size_t i = 0; i < kUnits; ++i) {
        mUnits[(i * 37u) % kUnits]->LinkDirty(*mSim);
      }
      for (std::size_t i = 0; i < kUnits; i += 9u) {
        mUnits[i]->LinkDirty(*mSim); // to the end
      }
      for (std::size_t i = 4u; i < kUnits; i += 17u) {
        mUnits[i]->UnlinkDirty();
      }
    }

    [[nodiscard]] std::vector<moho::Entity*> List() const
    {
      std::vector<moho::Entity*> entities;
      for (moho::Entity* const entity : mSim->mCoordEntities.owners()) {
        entities.push_back(entity);
      }
      return entities;
    }

    [[nodiscard]] std::vector<moho::Entity*> Array() const
    {
      std::vector<moho::Entity*> entities;
      for (moho::Entity* const entity : mSim->mDirtyOrder.Entries()) {
        if (entity != nullptr) {
          entities.push_back(entity);
        }
      }
      return entities;
    }

    struct SimStorage
    {
      alignas(moho::Sim) std::byte bytes[sizeof(moho::Sim)]{};
    };
    std::unique_ptr<SimStorage> mSimStorage = std::make_unique<SimStorage>();
    moho::Sim* mSim = reinterpret_cast<moho::Sim*>(mSimStorage->bytes);
    std::vector<std::unique_ptr<moho::Unit>> mUnits;
    bool mKeptHandles = false;
  };
} // namespace

TEST_F(
  SyncWalkChunks,
  TheArrayKeepsTheListsOrder
)
{
  Arrange();
  ASSERT_LT(List().size(), mSim->mDirtyOrder.Entries().size()) << "the array has gaps to skip";
  EXPECT_EQ(Array(), List());
  EXPECT_EQ(mSim->mDirtyOrder.Count(), List().size());

  const std::span<moho::Entity* const> entries = mSim->mDirtyOrder.Compact();
  ASSERT_EQ(entries.size(), List().size());
  for (std::size_t i = 0; i < entries.size(); ++i) {
    entries[i]->mDirtyPlace = static_cast<std::uint32_t>(i + 1u); // the coordinate pass does this
  }
  EXPECT_EQ(Array(), List());

  // A unit that dies leaves both.
  mUnits[20].reset();
  mUnits.erase(mUnits.begin() + 20);
  mUnits[30]->LinkDirty(*mSim);
  EXPECT_EQ(Array(), List());
  EXPECT_EQ(Array().back(), mUnits[30].get());
}

TEST_F(
  SyncWalkChunks,
  ThePacketIsTheOneByOneWalks
)
{
  moho::SetSyncUnitDeltaForPacket(true);
  moho::SetSyncEntityDeltaForPacket(true);

  Arrange();
  moho::SSyncData oneByOne;
  const std::vector<moho::Entity*> before = List();
  {
    moho::CUnitUpdateFills fills(&oneByOne);
    oneByOne.mUnitUpdates.reserve(before.size());
    oneByOne.mEntityUpdates.reserve(before.size());
    for (moho::Entity* const entity : before) {
      WalkOne(*entity->IsUnit(), oneByOne);
    }
    fills.Finish();
  }
  const std::vector<moho::Entity*> listAfter = List();

  Arrange();
  ASSERT_EQ(List(), before);
  moho::SSyncData chunks;
  {
    moho::CUnitUpdateFills fills(&chunks);
    ASSERT_TRUE(fills.Active());
    ASSERT_TRUE(moho::PrepareSyncChunks(*mSim));
    EXPECT_EQ(moho::PlaceSyncChunks(chunks, fills), static_cast<std::int32_t>(before.size()));
    fills.Finish();
  }

  const SLanes expected(oneByOne);
  const SLanes got(chunks);
  EXPECT_FALSE(expected.unitShort.empty());
  EXPECT_FALSE(expected.unitWhole.empty());
  EXPECT_GT(expected.entityWhole.size(), expected.unitWhole.size()) << "short unit records with whole entity records";
  EXPECT_TRUE(got.unitShort == expected.unitShort);
  EXPECT_TRUE(got.unitWhole == expected.unitWhole);
  EXPECT_TRUE(got.entityShort == expected.entityShort);
  EXPECT_TRUE(got.entityWhole == expected.entityWhole);
  EXPECT_EQ(List(), listAfter);
  EXPECT_EQ(Array(), listAfter);
  for (moho::Entity* const entity : listAfter) {
    EXPECT_EQ(entity->mVarDat.mRequestRefreshUI, 0u);
    if (entity->mOnDestroyDispatched == 0u) {
      EXPECT_EQ(entity->mEntityColdSent, 1u);
      EXPECT_EQ(entity->IsUnit()->mSyncColdSent, 1u);
    }
  }

  moho::SetSyncUnitDeltaForPacket(false);
  moho::SetSyncEntityDeltaForPacket(false);
}

#endif
