// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Where a building may be placed over another unit (USERUNIT_CanBeBuiltAt, src/moho/unit/core/UserUnitCore.cpp): the
// check behind the build preview, the click, templates, dragged lines, dragged orders and the touch controls. A session
// with a flat map and units of its own, with no window, no simulation and no game files.

#include <gtest/gtest.h>

#include <cstdint>
#include <memory>

#include "lua/LuaObject.h"
#include "moho/command/CommandIssueHelper.h"
#include "moho/command/CommandManager.h"
#include "moho/command/SSTICommandConstantData.h"
#include "moho/command/SSTICommandIssueData.h"
#include "moho/containers/BVSet.h"
#include "moho/misc/Stats.h"
#include "moho/net/CClientManagerImpl.h"
#include "moho/net/CMessage.h"
#include "moho/net/CMessageStream.h"
#include "moho/net/CNetClient.h"
#include "moho/net/EClientMsg.h"
#include "moho/net/INetConnection.h"
#include "moho/net/NetConVars.h"
#include "moho/net/PeerFeatures.h"
#include "moho/resource/CSimResources.h"
#include "moho/resource/blueprints/RUnitBlueprint.h"
#include "moho/sim/CWldMap.h"
#include "moho/sim/CWldSession.h"
#include "moho/sim/ISTIDriver.h"
#include "moho/sim/RRuleGameRules.h"
#include "moho/sim/SOCellPos.h"
#include "moho/sim/STIMap.h"
#include "moho/sim/SimDriver.h"
#include "moho/sim/WldSessionInfo.h"
#include "moho/sim/WldSessionState.h"
#include "moho/terrain/CWldTerrainRes.h"
#include "moho/unit/core/UserUnit.h"

namespace
{
  using namespace moho;
  using Vec3 = moho::math::Vector3f;
  using Entities = BVSet<EntId, EntIdUniverse>;

  /// The driver of a game whose clients are `mClients`; the placement check asks it for nothing else.
  class CClientsDriver final : public ISTIDriver
  {
  public:
    std::unique_ptr<CClientManagerImpl> mClients;

    CClientManagerImpl* GetClientManager() override
    {
      return mClients.get();
    }

    // clang-format off
    void DisconnectClients() override {}
    void ShutDown() override {}
    void NoOp() override {}
    void Dispatch() override {}
    void IncrementOutstandingRequests() override {}
    void DecrementOutstandingRequestsAndSignal() override {}
    bool HasSyncData() override { return false; }
    void GetSyncData(SSyncData*& data) override { data = nullptr; }
    HANDLE GetSyncDataAvailableEvent() override { return {}; }
    double GetSimSpeed() override { return 1.0; }
    void SetArmyIndex(int) override {}
    void SetGeomCams(const fa::vector<GeomCamera3>&) override {}
    void SetSyncFilterMaskA(const SSyncFilterMaskBlock&) override {}
    void SetSyncFilterMaskB(const SSyncFilterMaskBlock&) override {}
    void SetSyncFilterOptionFlag(bool) override {}
    void RequestPause(std::int32_t*) override {}
    void Resume(std::int32_t*) override {}
    CmdId SingleStep() override { return 0; }
    CmdId CreateUnit(std::uint32_t, const RResId&, const SCoordsVec2&, float) override { return 0; }
    CmdId CreateProp(const char*, const Vec3&) override { return 0; }
    CmdId DestroyEntity(EntId) override { return 0; }
    CmdId WarpEntity(EntId, const VTransform&) override { return 0; }
    CmdId ProcessInfoPair(EntId, scfa::StrArg, scfa::StrArg) override { return 0; }
    CmdId IssueCommand(const Entities&, const SSTICommandIssueData&, bool) override { return 0; }
    CmdId IssueFactoryCommand(const Entities&, const SSTICommandIssueData&, bool) override { return 0; }
    CmdId IncreaseCommandCount(CmdId, int) override { return 0; }
    CmdId DecreaseCommandCount(CmdId, int) override { return 0; }
    CmdId SetCommandTarget(CmdId, const SSTITarget&) override { return 0; }
    CmdId SetCommandType(CmdId, EUnitCommandType) override { return 0; }
    CmdId SetCommandCells(CmdId, const scfa::core::FastVector<SOCellPos>&, const Vec3&) override { return 0; }
    CmdId RemoveCommandFromUnitQueue(CmdId, EntId) override { return 0; }
    CmdId ExecuteLuaInSim(const char*, const LuaPlus::LuaObject&) override { return 0; }
    CmdId LuaSimCallback(const char*, const LuaPlus::LuaObject&, const Entities&) override { return 0; }
    CmdId ExecuteDebugCommand(const char*, const Vec3&, std::uint32_t, const Entities&) override { return 0; }
    Sim* ProcessEvents() override { return nullptr; }
    void ReleaseInterlockRef() override {}
    void RequestSaveGame(ISaveRequest*) override {}
    void DrawNetworkStats(CD3DPrimBatcher*, float, float, float, float) override {}
    // clang-format on
  };

  /// The link to another player, who hears nothing: the tests put what that one says into `CPeerFeatures` themselves.
  class CDeafLink final : public INetConnection
  {
  public:
    // clang-format off
    u_long GetAddr() override { return 0; }
    u_short GetPort() override { return 0; }
    float GetPing() override { return 0.0f; }
    float GetTime() override { return 0.0f; }
    void Write(NetDataSpan*) override {}
    void Close() override {}
    fa::string ToString() override { return "deaf"; }
    void ScheduleDestroy() override {}
    // clang-format on
  };

  CClientsDriver* sDriver = nullptr;

  constexpr std::int32_t kMapSize = 128;
  /// Where the building goes, and the one that stands there.
  constexpr SCoordsVec2 kPlace{64.0f, 64.0f};

  class BuildPlacement : public ::testing::Test
  {
  protected:
    /// Outlives the clients of `mDriver`, which unlink from it.
    CDeafLink mLink;
    CClientsDriver mDriver;
    SessionSimDriverHook mGameDriver{sSessionSimDriver};
    std::unique_ptr<CWldSession> mSession;
    std::unique_ptr<RUnitBlueprint> mStructure;
    std::unique_ptr<RUnitBlueprint> mTank;
    std::uint32_t mNextId{1};

    void SetUp() override
    {
      sDriver = &mDriver;
      sSessionSimDriver = [] -> ISTIDriver* {
        return sDriver;
      };
      PlayAlone();

      fa::auto_ptr<LuaPlus::LuaState> state(new LuaPlus::LuaState(LuaPlus::LuaState::LIB_BASE));
      fa::auto_ptr<RRuleGameRules> rules;
      fa::auto_ptr<CWldMap> map(new CWldMap{});
      map->mTerrainRes = new CWldTerrainRes{};
      map->mTerrainRes->mMap = new STIMap(kMapSize, kMapSize);
      SWldSessionInfo info{};
      mSession = std::make_unique<CWldSession>(state, rules, map, info);
      mSession->mSimResources = std::make_shared<CSimResources>();

      mStructure = NewBlueprint("structure", RULEUMT_None);
      mTank = NewBlueprint("tank", RULEUMT_Land);
    }

    void TearDown() override
    {
      ui_QueueOverDying = false;
      ui_QueueOverReclaim = false;
      net_PeerFeatures = 0;
      mSession.reset();
      sSessionSimDriver = mGameDriver;
      sDriver = nullptr;
    }

    [[nodiscard]] static std::unique_ptr<RUnitBlueprint> NewBlueprint(
      const char* const name,
      const ERuleBPUnitMovementType motion
    )
    {
      RResId id{};
      id.name = name;
      auto blueprint = std::make_unique<RUnitBlueprint>(nullptr, id);
      blueprint->mFootprint.mSizeX = 4;
      blueprint->mFootprint.mSizeZ = 4;
      blueprint->mFootprint.mOccupancyCaps = static_cast<EOccupancyCaps>(LAYER_Land);
      blueprint->Physics.SkirtSizeX = 4.0f;
      blueprint->Physics.SkirtSizeZ = 4.0f;
      blueprint->Physics.MotionType = motion;
      blueprint->Physics.BuildOnLayerCapsMask = LAYER_Land;
      return blueprint;
    }

    void PlayAlone()
    {
      mDriver.mClients.reset(CLIENT_CreateClientManager(1, nullptr, 0, true));
      mDriver.mClients->CreateLocalClient("local", 0, 1, 0);
    }

    /// With a player who announces nothing, as one on FAF's own exe.
    void PlayWithARetailPlayer()
    {
      mDriver.mClients.reset(CLIENT_CreateClientManager(2, nullptr, 0, true));
      mDriver.mClients->CreateLocalClient("local", 0, 1, 0);
      mDriver.mClients->CreateNullClient("retail", 1, 2, 1);
    }

    /// With a player who announces `feature` alone; this client announces all it has.
    void PlayWithAPlayerWhoHas(
      const EPeerFeature feature
    )
    {
      mDriver.mClients.reset(CLIENT_CreateClientManager(2, nullptr, 0, true));
      CClientManagerImpl& clients = *mDriver.mClients;
      clients.CreateLocalClient("local", 0, 1, 0);
      auto* const other = static_cast<CNetClient*>(clients.CreateNetClient("other", 1, 2, 1, &mLink));
      net_PeerFeatures = 1;
      clients.mPeerFeatures->Announce(clients);

      CMessage message(EClientMsg::CLIMSG_PeerFeatures);
      CMessageStream stream(message);
      WritePeerAnnouncement(stream, PeerFeatureBit(feature));
      clients.mPeerFeatures->Receive(clients, *other, message);
    }

    /// A server game's client manager has no lockstep clients.
    void PlayOnAServer()
    {
      mDriver.mClients.reset(CLIENT_CreateClientManager(0, nullptr, 0, false));
    }

    /// A unit in sight, alive and finished; the session owns it.
    UserUnit& Put(
      const RUnitBlueprint& blueprint,
      const SCoordsVec2 at
    )
    {
      SCreateUnitParams params{};
      params.mEntityId = mNextId++;
      params.mBlueprint = &blueprint;
      auto* const unit = new UserUnit(mSession.get(), params);
      const Vec3 pos{at.x, 0.0f, at.z};
      unit->mVariableData.mCurTransform.pos_ = pos;
      unit->mSpatialDbEntry.UpdateBounds({{pos.x - 2.0f, -1.0f, pos.z - 2.0f}, {pos.x + 2.0f, 4.0f, pos.z + 2.0f}});
      unit->mIntelStateFlags = 0x08u;
      mSession->AddEntity(unit);
      return *unit;
    }

    static void Kill(
      UserUnit& unit
    )
    {
      unit.mVariableData.mIsDead = 1u;
    }

    static void Unfinish(
      UserUnit& unit
    )
    {
      unit.mVariableData.mIsBeingBuilt = 1u;
    }

    [[nodiscard]] bool CanBuildAt(
      const SCoordsVec2 place = kPlace
    )
    {
      SOccupationResult occupation{};
      return USERUNIT_CanBeBuiltAt(*mSession, mStructure.get(), place, false, &occupation, nullptr);
    }
  };
} // namespace

// The original's check: every structure in sight whose skirt overlaps, a dead one too.
TEST_F(
  BuildPlacement,
  ADyingStructureBlocksItsPlaceWithTheSwitchOff
)
{
  EXPECT_TRUE(CanBuildAt());
  UserUnit& structure = Put(*mStructure, kPlace);
  EXPECT_FALSE(CanBuildAt());
  Kill(structure);
  EXPECT_FALSE(CanBuildAt());
  // Its neighbour's switch is another matter.
  ui_QueueOverReclaim = true;
  EXPECT_FALSE(CanBuildAt());
}

TEST_F(
  BuildPlacement,
  ADyingStructureLeavesItsPlaceWithTheSwitchOnAndALivingOneDoesNot
)
{
  ui_QueueOverDying = true;
  UserUnit& structure = Put(*mStructure, kPlace);
  EXPECT_FALSE(CanBuildAt());
  Kill(structure);
  EXPECT_TRUE(CanBuildAt());
  // One corner of it is enough for the check, dead or alive.
  EXPECT_TRUE(CanBuildAt({kPlace.x + 3.0f, kPlace.z + 3.0f}));

  // Beside the dying one stands another: only where that one isn't.
  Put(*mStructure, {kPlace.x + 4.0f, kPlace.z});
  EXPECT_TRUE(CanBuildAt());
  EXPECT_FALSE(CanBuildAt({kPlace.x + 1.0f, kPlace.z}));
}

// Only in a lockstep game whose every player announces it, so nobody on FAF's own exe is at a disadvantage.
TEST_F(
  BuildPlacement,
  ADyingStructureLeavesItsPlaceOnlyWhereEveryPlayerHasTheFeature
)
{
  ui_QueueOverDying = true;
  Kill(Put(*mStructure, kPlace));
  EXPECT_TRUE(CanBuildAt());
  PlayWithARetailPlayer();
  EXPECT_FALSE(CanBuildAt());
  PlayOnAServer();
  EXPECT_FALSE(CanBuildAt());
  mDriver.mClients.reset();
  EXPECT_FALSE(CanBuildAt());
  PlayAlone();
  EXPECT_TRUE(CanBuildAt());

  // A build that has Queue Over Reclaim but not this yet announces only that one.
  PlayWithAPlayerWhoHas(EPeerFeature::QueueOverReclaim);
  EXPECT_FALSE(CanBuildAt());
  PlayWithAPlayerWhoHas(EPeerFeature::QueueOverDying);
  EXPECT_TRUE(CanBuildAt());
}

TEST_F(
  BuildPlacement,
  AnUnfinishedUnitBlocksUntilItDies
)
{
  ui_QueueOverDying = true;
  UserUnit& structure = Put(*mStructure, kPlace);
  Unfinish(structure);
  EXPECT_FALSE(CanBuildAt());
  Kill(structure);
  EXPECT_TRUE(CanBuildAt());

  // A finished mobile unit never blocks (it steps aside); one still being built does.
  UserUnit& tank = Put(*mTank, kPlace);
  EXPECT_TRUE(CanBuildAt());
  Unfinish(tank);
  EXPECT_FALSE(CanBuildAt());
  Kill(tank);
  EXPECT_TRUE(CanBuildAt());
}

// As in the original, dead or alive: nothing beside the place, and nothing the player doesn't see now (a structure
// remembered under the fog of war), blocks it.
TEST_F(
  BuildPlacement,
  AStructureBesideThePlaceOrOutOfSightNeverBlocks
)
{
  UserUnit& beside = Put(*mStructure, {kPlace.x + 4.0f, kPlace.z});
  UserUnit& remembered = Put(*mStructure, kPlace);
  remembered.mIntelStateFlags = 0x10u;
  for (const bool on : {false, true}) {
    ui_QueueOverDying = on;
    EXPECT_TRUE(CanBuildAt());
  }
  Kill(beside);
  Kill(remembered);
  for (const bool on : {false, true}) {
    ui_QueueOverDying = on;
    EXPECT_TRUE(CanBuildAt());
  }
}

// The place of a dying structure is free for one order: a building already queued there blocks the next.
TEST_F(
  BuildPlacement,
  ABuildingAlreadyQueuedOverADyingStructureBlocksTheNext
)
{
  ui_QueueOverDying = true;
  Kill(Put(*mStructure, kPlace));
  EXPECT_TRUE(CanBuildAt());

  SSTICommandConstantData order{};
  order.cmd = 1;
  order.blueprint = mStructure.get();
  UserCommandIssueHelper* const queued = FindOrCreateCommandIssueHelper(*mSession->mCommandManager, order, 0, 0);
  ASSERT_NE(queued, nullptr);
  queued->mVariableData.mCmdType = EUnitCommandType::UNITCOMMAND_BuildMobile;
  queued->mVariableData.mTarget1.mType = EAiTargetType::AITARGET_Ground;
  queued->mVariableData.mTarget1.mPos = {kPlace.x, 0.0f, kPlace.z};
  EXPECT_FALSE(CanBuildAt());
  EXPECT_FALSE(CanBuildAt({kPlace.x + 3.0f, kPlace.z}));
  EXPECT_TRUE(CanBuildAt({kPlace.x + 4.0f, kPlace.z}));
}
