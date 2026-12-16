// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>
#include <exception>

#include <memory>
#include "scfa/core/utils/Sync.h"
#include "legacy/containers/String.h"
#include "moho/containers/TDatList.h"
#include "legacy/thread/Thread.h"

namespace LuaPlus
{
  class LuaState;
}

namespace moho
{
  class CWldMap;
  struct CBackgroundTaskControl;
  class IClientManager;
  class LaunchInfoBase;
  class RRuleGameRules;
  struct SWldScenarioInfo;

  /**
   * Address evidence:
   * - ctor use (CWldSession::CWldSession)
   *
   * Session bootstrap payload passed into world-session creation.
   */
  struct SWldSessionInfo
  {
    fa::string mMapName;                           // 0x00
    std::shared_ptr<LaunchInfoBase> mLaunchInfo;   // 0x1C
    bool mIsBeingRecorded;                         // 0x24
    bool mIsReplay;                                // 0x25
    bool mIsMultiplayer;                           // 0x26
    std::uint8_t pad_27{};                         // 0x27
    IClientManager* mClientManager;                // 0x28
    std::uint32_t mSourceId;                       // 0x2C

    /**
     * Releases owned client-manager bootstrap object, then tears down launch
     * info and map-name lanes via normal member destruction.
     */
    ~SWldSessionInfo();
  };

  SCFA_LAYOUT_ASSERT(sizeof(SWldSessionInfo) == 0x30, "SWldSessionInfo size must be 0x30");
  SCFA_LAYOUT_ASSERT(offsetof(SWldSessionInfo, mMapName) == 0x00, "SWldSessionInfo::mMapName offset must be 0x00");
  SCFA_LAYOUT_ASSERT(
    offsetof(SWldSessionInfo, mLaunchInfo) == 0x1C,
    "SWldSessionInfo::mLaunchInfo offset must be 0x1C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SWldSessionInfo, mIsBeingRecorded) == 0x24,
    "SWldSessionInfo::mIsBeingRecorded offset must be 0x24"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SWldSessionInfo, mIsReplay) == 0x25, "SWldSessionInfo::mIsReplay offset must be 0x25");
  SCFA_LAYOUT_ASSERT(
    offsetof(SWldSessionInfo, mIsMultiplayer) == 0x26,
    "SWldSessionInfo::mIsMultiplayer offset must be 0x26"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SWldSessionInfo, mClientManager) == 0x28,
    "SWldSessionInfo::mClientManager offset must be 0x28"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SWldSessionInfo, mSourceId) == 0x2C, "SWldSessionInfo::mSourceId offset must be 0x2C");

  /**
   * Address evidence:
   * - extracted by CWldSessionLoaderImpl path
   *
   * Transient loaded game objects transferred into CWldSession creation.
   */
  struct SWldGameData
  {
    LuaPlus::LuaState* mState;  // 0x00
    RRuleGameRules* mGameRules; // 0x04
    CWldMap* mWldMap;           // 0x08
  };

  SCFA_LAYOUT_ASSERT(sizeof(SWldGameData) == 0x0C, "SWldGameData size must be 0x0C");
  SCFA_LAYOUT_ASSERT(offsetof(SWldGameData, mState) == 0x00, "SWldGameData::mState offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(SWldGameData, mGameRules) == 0x04, "SWldGameData::mGameRules offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(SWldGameData, mWldMap) == 0x08, "SWldGameData::mWldMap offset must be 0x08");

  /**
   * Releases the three owned handles carried by one transient `SWldGameData` holder in the exact binary order (map,
   * rules, lua state) so that `LoadGameData`'s SEH unwinder and `func_DoLoading`'s post-use cleanup see identical.
   */
  void ReleaseWldGameDataHandles(SWldGameData* gameData);

  enum class EWldScenarioLoadControlState : std::uint32_t
  {
    kNotStarted = 0,
    kPaused = 1,
    kRunning = 2,
    kReadyForDestroy = 3,
    kCompleted = 4,
  };

  class XBackgroundTaskAborted : public std::exception
  {
  public:
    XBackgroundTaskAborted() noexcept = default;

    /**
     * Copy-constructs background-task-aborted exception state.
     */
    XBackgroundTaskAborted(const XBackgroundTaskAborted& other) noexcept;

    /**
     * Destroys background-task-aborted exception instance.
     */
    ~XBackgroundTaskAborted() noexcept override;
  };

  // The worker hands the entry point a control whose `mHandle` is the load
  // control driving it, so progress reported from deep inside a load finds its
  // way back.
  using WldScenarioLoadEntryFn = void (*)(SWldScenarioInfo*, CBackgroundTaskControl*);

  /**
   * Address evidence:
   *
   * Legacy wake/signal primitive block embedded inside scenario load control.
   */
  struct SWldScenarioLoadWakeSet
  {
    void* mWakeEvent;            // 0x00
    void* mQueueSemaphore;       // 0x04
    void* mCountersMutex;        // 0x08
    std::uint32_t mGoneCount;    // 0x0C
    std::uint32_t mBlockedCount; // 0x10
    std::uint32_t mWaitingCount; // 0x14

    SWldScenarioLoadWakeSet();
    ~SWldScenarioLoadWakeSet();

    void SignalOne() const;
    void WaitOne() const;
  };

  SCFA_LAYOUT_ASSERT(sizeof(SWldScenarioLoadWakeSet) == 0x18, "SWldScenarioLoadWakeSet size must be 0x18");
  SCFA_LAYOUT_ASSERT(
    offsetof(SWldScenarioLoadWakeSet, mWakeEvent) == 0x00,
    "SWldScenarioLoadWakeSet::mWakeEvent offset must be 0x00"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SWldScenarioLoadWakeSet, mQueueSemaphore) == 0x04,
    "SWldScenarioLoadWakeSet::mQueueSemaphore offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SWldScenarioLoadWakeSet, mCountersMutex) == 0x08,
    "SWldScenarioLoadWakeSet::mCountersMutex offset must be 0x08"
  );

  /**
   * Address evidence:
   * - callback object placement (+0x28..+0x47)
   * - bind helper.
   *
   * Stores loader worker entry callback and bound scenario owner.
   */
  struct SWldScenarioLoadCallbackStorage
  {
    void* mDispatchOwner;               // 0x00
    std::uint32_t mReserved04;          // 0x04
    WldScenarioLoadEntryFn mEntryPoint; // 0x08
    SWldScenarioInfo* mScenario;        // 0x0C
    std::uint8_t mReserved10[0x14];     // 0x10

    void Bind(WldScenarioLoadEntryFn entryPoint, SWldScenarioInfo* scenario);
    void Invoke(CBackgroundTaskControl* loadControl) const;
  };

  SCFA_LAYOUT_ASSERT(
    sizeof(SWldScenarioLoadCallbackStorage) == 0x24,
    "SWldScenarioLoadCallbackStorage size must be 0x24"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SWldScenarioLoadCallbackStorage, mEntryPoint) == 0x08,
    "SWldScenarioLoadCallbackStorage::mEntryPoint offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SWldScenarioLoadCallbackStorage, mScenario) == 0x0C,
    "SWldScenarioLoadCallbackStorage::mScenario offset must be 0x0C"
  );

  struct SWldScenarioLoadTask;

  /**
   * Address evidence:
   * - ctor alloc/construct (alloc size 0x70).
   *
   * Per-scenario async load control object: thread state, stop/pause flags,
   * wake primitives, and bound worker callback payload.
   */
  struct SWldScenarioLoadControl
  {
    scfa::core::Mutex mMutex;                  // 0x00
    fa::string mThreadName;                    // 0x08
    SWldScenarioLoadCallbackStorage mCallback; // 0x24
    EWldScenarioLoadControlState mState;       // 0x48
    std::uint32_t mProgressToken;              // 0x4C
    bool mPauseRequested;                      // 0x50
    bool mStopRequested;                       // 0x51
    std::uint8_t pad_52[2];                    // 0x52
    SWldScenarioLoadWakeSet mWakeSet;          // 0x54
    bool mDisposeAfterWorkerExit;              // 0x6C
    std::uint8_t pad_6D[3];                    // 0x6D

    SWldScenarioLoadControl(const char* workerName, SWldScenarioInfo* owner, WldScenarioLoadEntryFn entryPoint);

    ~SWldScenarioLoadControl();

    void RequestPause();

    void RequestStop();

    void StartOrResume(SWldScenarioLoadTask& ownerTask);

    void RunWorkerThread();

    /**
     * Updates loader progress state, waits while pause is requested, and throws
     * `XBackgroundTaskAborted` when stop is requested.
     */
    void UpdateLoadingProgress();
  };

  SCFA_LAYOUT_ASSERT(sizeof(SWldScenarioLoadControl) == 0x70, "SWldScenarioLoadControl size must be 0x70");
  SCFA_LAYOUT_ASSERT(
    offsetof(SWldScenarioLoadControl, mThreadName) == 0x08,
    "SWldScenarioLoadControl::mThreadName offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SWldScenarioLoadControl, mCallback) == 0x24,
    "SWldScenarioLoadControl::mCallback offset must be 0x24"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SWldScenarioLoadControl, mState) == 0x48,
    "SWldScenarioLoadControl::mState offset must be 0x48"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SWldScenarioLoadControl, mWakeSet) == 0x54,
    "SWldScenarioLoadControl::mWakeSet offset must be 0x54"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SWldScenarioLoadControl, mDisposeAfterWorkerExit) == 0x6C,
    "SWldScenarioLoadControl::mDisposeAfterWorkerExit offset must be 0x6C"
  );

  /**
   * Address evidence:
   *
   * Runtime async-load task pair attached to SWldScenarioInfo.
   */
  struct SWldScenarioLoadTask
  {
    SWldScenarioLoadControl* mControl; // 0x00
    fa::thread* mWorkerThread;         // 0x04

    static SWldScenarioLoadTask*
    Create(const char* workerName, SWldScenarioInfo* owner, WldScenarioLoadEntryFn entryPoint);

    static void AssignWithRelease(SWldScenarioLoadTask*& slot, SWldScenarioLoadTask* replacement);

    void ReleaseOwnedResources();
  };

  SCFA_LAYOUT_ASSERT(sizeof(SWldScenarioLoadTask) == 0x08, "SWldScenarioLoadTask size must be 0x08");
  SCFA_LAYOUT_ASSERT(
    offsetof(SWldScenarioLoadTask, mControl) == 0x00,
    "SWldScenarioLoadTask::mControl offset must be 0x00"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SWldScenarioLoadTask, mWorkerThread) == 0x04,
    "SWldScenarioLoadTask::mWorkerThread offset must be 0x04"
  );

  /**
   * Address evidence:
   * - ctor (alloc size 0x54)
   * - cleanup path
   *
   * Per-scenario loader entry tracked by CWldSessionLoaderImpl intrusive list.
   */
  struct SWldScenarioInfo : TDatListItem<SWldScenarioInfo, void>
  {
    fa::string mMapName;  // 0x08
    fa::string mGameMods; // 0x24
    union
    {
      bool mUnloadRequested; // 0x40
      bool mRequested;       // 0x40 (compat alias)
    };
    bool mLoaded;                    // 0x41
    std::uint16_t mLoadFlags{};      // 0x42
    SWldScenarioLoadTask* mLoadTask; // 0x44
    CWldMap* mWldMap;                // 0x48
    LuaPlus::LuaState* mState;       // 0x4C
    RRuleGameRules* mGameRules;      // 0x50

    /**
     * Initializes list links, lower-cases map name, copies game-mods, and clears runtime owners.
     */
    SWldScenarioInfo(const char* mapName, const fa::string& gameMods);

    /**
     * Releases owned runtime objects (rules/lua/map/load-task) and unlinks this node.
     */
    void ResetAndUnlink();
  };

  SCFA_LAYOUT_ASSERT(sizeof(SWldScenarioInfo) == 0x54, "SWldScenarioInfo size must be 0x54");
  SCFA_LAYOUT_ASSERT(offsetof(SWldScenarioInfo, mMapName) == 0x08, "SWldScenarioInfo::mMapName offset must be 0x08");
  SCFA_LAYOUT_ASSERT(offsetof(SWldScenarioInfo, mGameMods) == 0x24, "SWldScenarioInfo::mGameMods offset must be 0x24");
  SCFA_LAYOUT_ASSERT(
    offsetof(SWldScenarioInfo, mUnloadRequested) == 0x40,
    "SWldScenarioInfo::mUnloadRequested offset must be 0x40"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SWldScenarioInfo, mLoaded) == 0x41, "SWldScenarioInfo::mLoaded offset must be 0x41");
  SCFA_LAYOUT_ASSERT(offsetof(SWldScenarioInfo, mLoadTask) == 0x44, "SWldScenarioInfo::mLoadTask offset must be 0x44");
  SCFA_LAYOUT_ASSERT(offsetof(SWldScenarioInfo, mWldMap) == 0x48, "SWldScenarioInfo::mWldMap offset must be 0x48");
  SCFA_LAYOUT_ASSERT(offsetof(SWldScenarioInfo, mState) == 0x4C, "SWldScenarioInfo::mState offset must be 0x4C");
  SCFA_LAYOUT_ASSERT(
    offsetof(SWldScenarioInfo, mGameRules) == 0x50,
    "SWldScenarioInfo::mGameRules offset must be 0x50"
  );

  using SGameData = SWldGameData;
  using SScenarioInfo = SWldScenarioInfo;
} // namespace moho
