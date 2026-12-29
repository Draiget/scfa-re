// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
//
// Whether a new formation counts as the one a unit still remembers: only when the sim's own order says so, never
// because of the memory it got or of the thread that freed something else.
#include <cstddef>
#include <cstdio>
#include <memory>
#include <sstream>
#include <thread>
#include <vector>

#include <gtest/gtest.h>

#include "LoneUnit.h"
#include "moho/ai/CAiFormationDBImpl.h"
#include "moho/ai/CAiFormationInstance.h"
#include "moho/ai/IAiCommandDispatchImpl.h"
#include "moho/animation/CAniPose.h"
#include "moho/resource/blueprints/RUnitBlueprint.h"
#include "moho/sim/SimArchiveMode.h"
#include "moho/sim/SimBlockLane.h"
#include "moho/sim/SimKeyframe.h"
#include "moho/sim/SimThreadRole.h"
#include "moho/task/CTaskThread.h"
#include "moho/unit/CUnitCommand.h"
#include "moho/unit/CUnitCommandQueue.h"
#include "platform/PlatformDefines.h"
#include "scfa/core/containers/ReadArchive.h"
#include "scfa/core/containers/WriteArchive.h"

#if SCFA_ARCH_64BIT
namespace
{
  using moho::SimBlockLane;

  class BlockLane : public ::testing::Test
  {
  protected:
    void SetUp() override
    {
      moho::tIsSimThread = true;
      SimBlockLane::SetFreeNumbers({});
    }

    void TearDown() override
    {
      SimBlockLane::SetFreeNumbers({});
      moho::tIsSimThread = false;
    }

    /// A formation's memory and number, without the game its constructor needs.
    [[nodiscard]] static moho::CFormationInstance* NewFormation()
    {
      void* const memory = moho::CAiFormationInstance::operator new(sizeof(moho::CAiFormationInstance));
      return static_cast<moho::CFormationInstance*>(static_cast<moho::CAiFormationInstance*>(memory));
    }

    static void Free(
      moho::CFormationInstance* const formation
    )
    {
      moho::CAiFormationInstance::operator delete(
        static_cast<moho::CAiFormationInstance*>(formation), sizeof(moho::CAiFormationInstance)
      );
    }

    /// What `UpdateInfoCache` keeps of the unit's formation.
    static void Remember(
      moho::Unit& unit,
      moho::CFormationInstance* const formation
    )
    {
      unit.mInfoCache.mFormationLayer = formation;
      unit.mInfoCache.mFormationNumber = SimBlockLane::NumberOf(formation);
    }

    /// `from`'s cache as a keyframe holds it, loaded into `to`; the pointers are found afterwards, as in a load.
    static void SaveAndLoad(
      const moho::Unit& from,
      moho::Unit& to
    )
    {
      const std::shared_ptr<std::FILE> file(std::tmpfile(), [](std::FILE* const f) {
        if (f != nullptr) {
          std::fclose(f);
        }
      });
      ASSERT_NE(file, nullptr);
      moho::gSimExactArchive.store(true);
      {
        const std::unique_ptr<scfa::WriteArchive> archive(scfa::CreateBinaryWriteArchive(file));
        from.mInfoCache.MemberSerialize(archive.get(), 1, scfa::RRef{});
        archive->Close();
      }
      std::rewind(file.get());
      {
        const std::unique_ptr<scfa::ReadArchive> archive(scfa::CreateBinaryReadArchive(file));
        to.mInfoCache.MemberDeserialize(archive.get(), 1, scfa::RRef{});
      }
      moho::gSimExactArchive.store(false);
    }

    /// An 11-bone pose's array, freed on another thread as a worker or the client does, or on this one.
    static void MakeAndFreePoseArray(
      const bool onSimThread
    )
    {
      moho::CAniPoseBoneArray bones{};
      bones.resize(moho::CAniPoseBoneArray::kBinaryLaneBones, moho::CAniPoseBone{});
      if (onSimThread) {
        bones.FreeHeapBones();
      } else {
        std::thread([&bones] {
          bones.FreeHeapBones();
        }).join();
      }
    }

    std::unique_ptr<moho::Unit> mEarlier = scfa::tests::LoneUnit();
    std::unique_ptr<moho::Unit> mLater = scfa::tests::LoneUnit();
  };

  /// An order's running task, which keeps the order's formation as the attack, patrol and formation move tasks do.
  class FormationTask final : public moho::CCommandTask
  {
  public:
    FormationTask(
      moho::CCommandTask* const parent,
      moho::CFormationInstance* const formation,
      SimBlockLane::Number& atItsEnd
    )
      : CCommandTask(parent)
      , mFormation(formation)
      , mAtItsEnd(atItsEnd)
    {}

    ~FormationTask() override
    {
      mAtItsEnd = SimBlockLane::NumberOf(mFormation);
    }

    int Execute() override
    {
      return 1;
    }

  private:
    moho::CFormationInstance* mFormation;
    SimBlockLane::Number& mAtItsEnd;
  };
} // namespace

TEST_F(
  BlockLane,
  TheNextFormationCountsAsTheOneFreedLast
)
{
  moho::CFormationInstance* const first = NewFormation();
  Remember(*mEarlier, first);
  EXPECT_TRUE(mEarlier->mInfoCache.FormationIsAlive());
  Free(first);
  EXPECT_FALSE(mEarlier->mInfoCache.FormationIsAlive());

  moho::CFormationInstance* const next = NewFormation();
  Remember(*mLater, next);
  EXPECT_TRUE(mEarlier->IsSameFormationLayerWith(mLater.get()));

  moho::CFormationInstance* const other = NewFormation();
  Remember(*mLater, other);
  EXPECT_FALSE(mEarlier->IsSameFormationLayerWith(mLater.get()));
  Free(other);
  Free(next);
}

// When the game is saved, a new formation has the freed one's number, in other memory. The loaded unit counts as in the
// same formation, as before, but must not follow it.
TEST_F(
  BlockLane,
  AUnitRemembersAFreedFormationThroughAKeyframe
)
{
  moho::CFormationInstance* const first = NewFormation();
  moho::CFormationInstance* const second = NewFormation();
  Remember(*mEarlier, first);
  const SimBlockLane::Number number = mEarlier->mInfoCache.FormationKey();
  Free(first);
  Free(second);
  SimBlockLane::Skip(); // an 11-bone pose takes the second's number
  moho::CFormationInstance* const holder = NewFormation();
  ASSERT_EQ(SimBlockLane::NumberOf(holder), number);
  ASSERT_NE(holder, first);
  Remember(*mLater, holder);
  EXPECT_TRUE(mEarlier->IsSameFormationLayerWith(mLater.get()));
  EXPECT_FALSE(mEarlier->mInfoCache.FormationIsAlive());

  const std::unique_ptr<moho::Unit> loaded = scfa::tests::LoneUnit();
  const std::unique_ptr<moho::Unit> loadedLater = scfa::tests::LoneUnit();
  SaveAndLoad(*mEarlier, *loaded);
  SaveAndLoad(*mLater, *loadedLater);
  moho::SIM_NoteKeyframeBlock(number, holder); // as the formation's own load does
  moho::SIM_ResolveKeyframeFormationPointers();

  EXPECT_EQ(loaded->mInfoCache.FormationKey(), number);
  EXPECT_TRUE(loaded->mInfoCache.HasFormation());
  EXPECT_FALSE(loaded->mInfoCache.FormationIsAlive());
  EXPECT_TRUE(loaded->IsSameFormationLayerWith(loadedLater.get()));
  EXPECT_EQ(loadedLater->mInfoCache.mFormationLayer, holder);
  EXPECT_TRUE(loadedLater->mInfoCache.FormationIsAlive());

  Free(holder);
  moho::CFormationInstance* const next = NewFormation();
  Remember(*loadedLater, next);
  EXPECT_TRUE(loaded->IsSameFormationLayerWith(loadedLater.get())) << "the next formation takes the number";
  Free(next);
}

// The pose takes the freed formation's place in the list. Where and by whom its memory is freed changes nothing.
TEST_F(
  BlockLane,
  APoseFreedOnAnyThreadLeavesTheNextFormationNew
)
{
  for (const bool onSimThread : {true, false}) {
    for (int round = 0; round < 64; ++round) {
      moho::CFormationInstance* const first = NewFormation();
      Remember(*mEarlier, first);
      Free(first);
      MakeAndFreePoseArray(onSimThread);
      moho::CFormationInstance* const next = NewFormation();
      Remember(*mLater, next);
      EXPECT_FALSE(mEarlier->IsSameFormationLayerWith(mLater.get())) << "round " << round << ", " << onSimThread;
      Free(next);
      MakeAndFreePoseArray(onSimThread); // the next round starts with an empty list too
    }
  }
}

TEST_F(
  BlockLane,
  OtherThreadsNeverTouchTheList
)
{
  SimBlockLane::Return(7u);
  std::thread([] {
    EXPECT_NE(SimBlockLane::Take(), 7u);
    SimBlockLane::Skip();
    SimBlockLane::Return(8u);
  }).join();
  EXPECT_EQ(SimBlockLane::FreeNumbers(), std::vector<SimBlockLane::Number>{7u});
}

TEST_F(
  BlockLane,
  NewNumbersStartAfterTheSavedOnes
)
{
  const SimBlockLane::Number saved = SimBlockLane::Take() + 1'000u;
  SimBlockLane::SetFreeNumbers({3u, saved});
  EXPECT_EQ(SimBlockLane::Take(), saved);
  EXPECT_EQ(SimBlockLane::Take(), 3u);
  EXPECT_GT(SimBlockLane::Take(), saved);
}

TEST_F(
  BlockLane,
  HeldStorageKeepsItsNumberThroughAKeyframe
)
{
  const std::byte storage[2]{};
  SimBlockLane::SetFreeNumbers({5u, 6u});
  SimBlockLane::NoteStorageAllocated(&storage[0], 800u);
  ASSERT_EQ(SimBlockLane::HeldNumbers().size(), 1u);
  EXPECT_EQ(SimBlockLane::HeldNumbers().front().number, 6u);
  const std::vector<SimBlockLane::HeldNumber> saved = SimBlockLane::HeldNumbers();

  // The load: the list is set, the storage is made again while the list stands still, and then gets its number.
  SimBlockLane::SetFreeNumbers({5u});
  moho::gSimKeyframeRestoring.store(true);
  SimBlockLane::NoteStorageAllocated(&storage[1], 800u);
  moho::gSimKeyframeRestoring.store(false);
  SimBlockLane::AdoptHeldNumbers(saved);
  EXPECT_EQ(SimBlockLane::FreeNumbers(), std::vector<SimBlockLane::Number>{5u});

  SimBlockLane::NoteStorageFreed(&storage[1]);
  EXPECT_EQ(SimBlockLane::Take(), 6u);
}

// The tasks keep no reference to the formation: the unit's queue must end them before the order frees it.
TEST_F(
  BlockLane,
  AnOrdersTasksEndBeforeItsFormationIsFreed
)
{
  using Queue = moho::CUnitCommandQueue;
  void (*const ways[])(Queue&) = {
    [](Queue& queue) {
    queue.RemoveFirstCommandFromQueue();
  },
    [](Queue& queue) {
    (void)queue.RemoveCommandFromQueue(0u);
  },
    [](Queue& queue) {
    queue.ClearCommandQueue();
  },
  };
  // An order's destructor needs a game: these stay, where a leak check still sees them.
  static std::vector<moho::CUnitCommand*> sOrders;

  const auto storage = std::make_unique<scfa::tests::SimStorage>();
  auto* const sim = reinterpret_cast<moho::Sim*>(storage->bytes);
  moho::CAiFormationDBImpl formations;
  sim->mFormationDB = &formations;
  moho::RUnitBlueprint blueprint{nullptr, moho::RResId{}};
  mEarlier->BluePrint = &blueprint;

  for (const auto way : ways) {
    moho::CTaskStage stage;
    Queue queue(mEarlier.get());
    moho::IAiCommandDispatchImpl dispatch;
    dispatch.mUnit = mEarlier.get();
    (void)moho::CTask::CreateTaskThread(&dispatch, &stage, false);
    queue.AddListener(&dispatch);

    scfa::SerConstructResult made;
    const std::unique_ptr<scfa::ReadArchive> none(
      scfa::CreateTextReadArchive(std::make_shared<std::istringstream>("0"))
    );
    moho::CUnitCommand::MemberConstruct(*none, 0, scfa::RRef{}, made);
    moho::CUnitCommand* const order = sOrders.emplace_back(static_cast<moho::CUnitCommand*>(made.mInfo.object));
    order->AddUnit(mEarlier.get(), queue.mCommandVec, -1);
    ASSERT_EQ(queue.mCommandVec.size(), 1u);

    auto* const formation = new moho::CAiFormationInstance();
    formation->mSim = sim;
    formation->AddReference();
    formation->mUnits.push_back(moho::WeakPtr<moho::IUnit>(mEarlier.get()));
    order->mFormationInstance = formation;
    const SimBlockLane::Number number = SimBlockLane::NumberOf(formation);
    ASSERT_NE(number, 0u);

    SimBlockLane::Number atItsEnd = 0u;
    new FormationTask(&dispatch, formation, atItsEnd);
    way(queue);

    EXPECT_EQ(atItsEnd, number) << "the task ended after its formation, or not at all";
    EXPECT_EQ(SimBlockLane::NumberOf(formation), 0u) << "its last unit left";
    EXPECT_EQ(order->mFormationInstance, nullptr);
    EXPECT_TRUE(queue.mCommandVec.empty());
  }
  mEarlier->BluePrint = nullptr;
}
#endif
