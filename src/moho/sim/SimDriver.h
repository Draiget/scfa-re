// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <new>

#include "legacy/thread/Condition.h"
#include "legacy/thread/Thread.h"
#include <memory>
#include <memory>
#include "scfa/core/containers/FastVector.h"
#include "scfa/core/containers/Rect2.h"
#include "scfa/core/streams/Stream.h"
#include "scfa/core/time/Timer.h"
#include "ISTIDriver.h"
#include "legacy/containers/AutoPtr.h"
#include "legacy/containers/Deque.h"
#include "legacy/containers/String.h"
#include "legacy/containers/Vector.h"
#include "moho/command/CmdDefs.h"
#include "moho/command/SSTICommandConstantData.h"
#include "moho/command/SSTICommandVariableData.h"
#include "moho/entity/SSTIEntityVariableData.h"
#include "moho/misc/ISaveRequest.h"
#include "moho/audio/SAudioRequest.h"
#include "moho/net/Common.h"
#include "platform/Platform.h"
#include "SSyncFilter.h"
#include "moho/sim/SimSharedField.h"

#ifndef SCFA_ENFORCE_STRICT_LAYOUT_ASSERTS
#define SCFA_ENFORCE_STRICT_LAYOUT_ASSERTS 0
#endif

#ifndef SCFA_RUNTIME_LAYOUT_ASSERT
#if SCFA_ENFORCE_STRICT_LAYOUT_ASSERTS
#define SCFA_RUNTIME_LAYOUT_ASSERT(...) static_assert(__VA_ARGS__)
#else
#define SCFA_RUNTIME_LAYOUT_ASSERT(...)
#endif
#endif
namespace moho
{
  template <class T>
  class Stats;

  class LaunchInfoBase;
  class CMarshaller;
  class CDecoder;
  struct REntityBlueprint;
  class StatItem;
  class CSimResources;
  class CDebugCanvas;

  /**
   * One replicated unit-variable update record queued by the `Unit` / `ReconBlip`
   * overrides of `SyncInterface` onto `SSyncData::mUnitUpdates` (+0x158).
   *
   * The record embeds a full `SSTIUnitVariableData` payload, so its complete
   * definition (and that of `QueueUnitVariableUpdate`) lives in SimDriver.cpp,
   * where `moho/unit/core/Unit.h` is includable. Here it is only forward-declared
   * and stored behind the pointer-only `fa::vector<T>` lane, which does not
   * require a complete `T` because `SSyncData`'s ctor/dtor are out-of-line.
   */
  struct SUnitVariableUpdateEntry;
  struct SUnitHotUpdateEntry;
  struct SSTIUnitVariableData;
  struct RMeshBlueprint;
  struct SSTIArmyConstantData;
  struct SSTIArmyVariableData;
  struct SCamShakeParams;
  struct SDecalInfo;
  class CDebugCanvas;
  class CHeightField;
  class CSimResources;
  struct SCamFollowParams;
  struct SDesyncInfo;
  class CAniPose;
  struct SExtraUnitData;

  /**
   * One replicated pose hand-off: `CWldSession::DoBeat` looks the entity up and
   * passes the shared pose to `UserEntity::SetPose`. The 12-byte stride comes
   * from the drain loop.
   */
  /**
   * One pending pose-copy request: the destination entity id plus a retained
   * handle on the source pose to apply.
   *
   * This is the single owning definition. `Sim.h` queues these into
   * `Sim::mPendingPoseCopies` (`+0x09E8`) from `cfunc_TryCopyPoseL` and aliases
   * this type as `SPendingPoseCopy`; the two were separate byte-identical
   * declarations until `Sim::Sync`'s swap proved they are one struct -- a
   * three-pointer vector swap is only well-formed between identical types.
   */
  struct SEntityPoseUpdateEntry
  {
    EntId mEntityId = 0;               // +0x00
    std::shared_ptr<CAniPose> mPose;   // +0x04
  };

  /**
   * One pending allied-upgrade notification: the pre-upgrade (source) and
   * post-upgrade (destination) unit ids. Accumulated into
   * `Sim::mAllyUpgradeNotifications` (`+0x09D8`) by the `NotifyUpgrade` Lua
   * binding when the destination army is an ally, and drained into the lane
   * below by `Sim::Sync`.
   *
   * Defined here rather than in `Sim.h` for the same reason as the pose entry:
   * the swap needs both sides to name one type.
   */
  struct SUpgradeNotifyPair
  {
    std::int32_t mSourceId = 0; // +0x00
    std::int32_t mDestId = 0;   // +0x04
  };
  SCFA_LAYOUT_ASSERT(sizeof(SUpgradeNotifyPair) == 0x08, "SUpgradeNotifyPair size must be 0x08");

  struct SSyncPublishedCommandPacket
  {
    CmdId commandId = 0;                    // +0x00
    std::int32_t reserved = 0;              // +0x04
    SSTICommandVariableData variableData{}; // +0x08
  };
  SCFA_RUNTIME_LAYOUT_ASSERT(
    sizeof(SSyncPublishedCommandPacket) == 0x78,
    "SSyncPublishedCommandPacket size must be 0x78"
  );
  SCFA_RUNTIME_LAYOUT_ASSERT(
    offsetof(SSyncPublishedCommandPacket, variableData) == 0x08,
    "SSyncPublishedCommandPacket::variableData offset must be 0x08"
  );

  /**
   * Unit-create constant payload mirrored into `SSyncData::mNewUnits`.
   */
  struct SCreateUnitConstantData
  {
    std::uint8_t mBuildStateTag = 0;               // +0x00
    std::uint8_t pad_01_03[0x03]{};                // +0x01
    std::shared_ptr<Stats<StatItem>> mStatsRoot;   // +0x04
    std::uint8_t mFake = 0;                        // +0x0C
    std::uint8_t pad_0D_0F[0x03]{};                // +0x0D
  };
  SCFA_RUNTIME_LAYOUT_ASSERT(sizeof(SCreateUnitConstantData) == 0x10, "SCreateUnitConstantData size must be 0x10");
  SCFA_RUNTIME_LAYOUT_ASSERT(
    offsetof(SCreateUnitConstantData, mStatsRoot) == 0x04,
    "SCreateUnitConstantData::mStatsRoot offset must be 0x04"
  );
  SCFA_RUNTIME_LAYOUT_ASSERT(
    offsetof(SCreateUnitConstantData, mFake) == 0x0C,
    "SCreateUnitConstantData::mFake offset must be 0x0C"
  );

  /**
   * One unit/recon create packet queued by `Entity::CreateInterface` overrides.
   */
  struct SCreateUnitParams : SCreateEntityParams
  {
    SCreateUnitConstantData mConstDat{}; // +0x0C
  };
  SCFA_RUNTIME_LAYOUT_ASSERT(sizeof(SCreateUnitParams) == 0x1C, "SCreateUnitParams size must be 0x1C");
  SCFA_RUNTIME_LAYOUT_ASSERT(
    offsetof(SCreateUnitParams, mConstDat) == 0x0C,
    "SCreateUnitParams::mConstDat offset must be 0x0C"
  );

  /**
   * One replicated entity-variable update record queued by
   * `Entity::SyncInterface` onto `SSyncData::mEntityUpdates`.
   */
  struct SEntityVariableUpdateEntry
  {
    SEntityVariableUpdateEntry() = default;

    /// Added in our engine implementation (`sim_SyncBuildOnce`): what a default record holds after
    /// `mVariableData = data`.
    SEntityVariableUpdateEntry(
      const EntId entityId,
      const SSTIEntityVariableData& data
    )
      : mEntityId(entityId)
      , mVariableData(data)
    {
      // the copy constructor zeroes these four bytes, the assignment copies them
      SIM_SharedWrite(mVariableData.mUsingAltFootprintSecondary, data.mUsingAltFootprintSecondary);
      mVariableData.pad_00A6_00A7[0] = data.pad_00A6_00A7[0];
      mVariableData.pad_00A6_00A7[1] = data.pad_00A6_00A7[1];
    }

    /// Added in our engine implementation (`sim_SyncBuildOnce`): the record of `entityId` whose
    /// payload is assigned later.
    SEntityVariableUpdateEntry(
      const EntId entityId,
      const SSTIEntityVariableData::SUnfilled unfilled
    )
      : mEntityId(entityId)
      , mVariableData(unfilled)
    {}

    EntId mEntityId = static_cast<EntId>(0xF0000000u); // +0x00, EEntityIdSentinel::Invalid
    std::uint32_t mReserved04 = 0;                     // +0x04
    SSTIEntityVariableData mVariableData{};            // +0x08
  };
  SCFA_RUNTIME_LAYOUT_ASSERT(
    offsetof(SEntityVariableUpdateEntry, mVariableData) == 0x08,
    "SEntityVariableUpdateEntry::mVariableData offset must be 0x08"
  );
  SCFA_RUNTIME_LAYOUT_ASSERT(
    sizeof(SEntityVariableUpdateEntry) == 0xD8,
    "SEntityVariableUpdateEntry size must be 0xD8"
  );

#if SCFA_ARCH_64BIT
  /// Added in our engine implementation (sim_SyncEntityDelta, 64-bit): one record of
  /// `SSyncData::mEntityHotUpdates`, 124 bytes where a whole `SEntityVariableUpdateEntry` is 272.
  struct SEntityHotUpdateEntry
  {
    EntId mEntityId = 0;
    SSTIEntityHotData mData;
  };
#endif

  /**
   * How many elements the last beat's packet carried in each of its five large
   * lanes. `Sim` keeps one (`mSyncSizes`, +0xA70) and pre-sizes the next packet
   * from it.
   */
  struct SSyncSizes
  {
    std::int32_t mAudioRequests = 0;  // +0x00
    std::int32_t mArmyUpdates = 0;    // +0x04
    std::int32_t mEntityUpdates = 0;  // +0x08
    std::int32_t mUnitUpdates = 0;    // +0x0C
    std::int32_t mCommandPackets = 0; // +0x10
  };
  SCFA_LAYOUT_ASSERT(sizeof(SSyncSizes) == 0x14, "SSyncSizes size must be 0x14");

  /**
   * Sync publication payload exchanged from sim thread to driver consumers.
   *
   * size/layout from FA `SSyncData` usage in publish/remove paths.
   */
  struct SSyncData
  {
    int32_t mCurBeat = 0;               // +0x000
    int32_t mFocusArmy = -1;            // +0x004
    int32_t mCurTick = 0;               // +0x008
    bool mAdvanced = false;             // +0x00C
    std::uint8_t pad_000D_0010[0x03]{}; // +0x00D
    scfa::Stream* mStream = nullptr;    // +0x010
    std::uint8_t pad_0014_0018[0x04]{}; // +0x014
    /// Inline audio-request queue handed straight to
    /// `IUserSoundManager::UpdateSoundRequests`. 0x10 of vector head plus
    /// eight inline 0x1C-byte requests is the whole 0xF0.
    scfa::core::FastVectorN<SAudioRequest, 8> mAudioRequests; // +0x018
    fa::vector<SSTIArmyConstantData> mNewGrids;              // +0x108
    fa::vector<SSTIArmyVariableData> mArmyUpdates;           // +0x118
    fa::vector<SCreateEntityParams> mNewEntities;            // +0x128
    fa::vector<SCreateUnitParams> mNewUnits;                 // +0x138
    fa::vector<SEntityVariableUpdateEntry> mEntityUpdates;   // +0x148
    fa::vector<SUnitVariableUpdateEntry> mUnitUpdates;       // +0x158
    fa::vector<EntId> mDeleteIds;                            // +0x168
    fa::vector<EntId> mEraseIds;                             // +0x178
    /// Consumed by `CWldSession::DoBeat` as the new-command run (60-byte records).
    fa::vector<SSTICommandConstantData> mPublishedCommandDescriptors; // +0x188
    /// Consumed by `CWldSession::DoBeat` as the command-update run (120-byte records).
    fa::vector<SSyncPublishedCommandPacket> mPublishedCommandPackets; // +0x198
    /// Consumed by `CWldSession::DoBeat` as the delete-command id run.
    fa::vector<CmdId> mPendingCommandEventRemovals; // +0x1A8
    /// Consumed by `CWldSession::DoBeat` as the erase-command id run.
    fa::vector<CmdId> mPendingReleasedCommandIds; // +0x1B8
    std::shared_ptr<void> mParticleBuffer;        // +0x1C8
    /// Handed straight to `CDecalManager::AddDecals` / `RemoveDecals` by
    /// `CWldSession::DoBeat`; the removal run carries decal handles, not
    /// entity ids.
    fa::vector<SDecalInfo> mAddDecals;           // +0x1D0
    fa::vector<std::uint32_t> mRemoveDecals;     // +0x1E0
    fa::vector<SCamShakeParams> mCamShakeParams; // +0x1F0
    fa::vector<SCamFollowParams> mFollowCameras; // +0x200
    /// Allied-upgrade notifications for this beat. `Sim::Sync` swaps
    /// `Sim::mAllyUpgradeNotifications` (`Sim+0x09D8`) into this lane.
    /// Previously declared `fa::vector<std::byte> mAuxiliaryVector17` and
    /// described as "untouched by `CWldSession::DoBeat`"; the element type is
    /// pinned by the swap's source, which is a
    /// `fa::vector<SUpgradeNotifyPair>`.
    fa::vector<SUpgradeNotifyPair> mAllyUpgradeNotifications; // +0x210
    fa::vector<SEntityPoseUpdateEntry> mPoseUpdates;          // +0x220
    fa::vector<scfa::Rect2i> mPlayableRectUpdates;            // +0x230
    fa::vector<SDesyncInfo> mDesyncs;                         // +0x240
    int32_t mPausedBy = -1;                                   // +0x250
    fa::string mSubmitArmyStats;                              // +0x254
    bool mGameOver = false;                                   // +0x270
    bool mFogOfWar = false;                                   // +0x271
    std::uint8_t pad_0272_0274[0x02]{};                       // +0x272
    std::shared_ptr<CHeightField> mTerrainUpdate;             // +0x274
    std::shared_ptr<CSimResources> mSimResources;             // +0x27C
    fa::vector<fa::string> mPrintField;                       // +0x284
    /// Copied wholesale onto `CWldSession::mSyncExtraUnitData` by
    /// `CWldSession::DoBeat` via `fa::vector<SExtraUnitData>::operator=`
    /// (`legacy/containers/Vector.h`). Previously mistyped
    /// `fa::vector<SyncInlineVector>`; see the field-level note on
    /// `CWldSession::mSyncExtraUnitData` (`CWldSession.h`) for the full
    /// citation-correction evidence.
    fa::vector<SExtraUnitData> mSyncExtraUnitData;      // +0x294
    std::shared_ptr<CDebugCanvas> mTickDebugCanvas;     // +0x2A4
    std::shared_ptr<CDebugCanvas> mBeatDebugCanvas;     // +0x2AC
    std::uint8_t pad_02B4_02B8[0x04]{};                 // +0x2B4
#if SCFA_ARCH_64BIT
    /// Added in our engine implementation (sim_SyncUnitDelta): unit records that carry only what
    /// changes from beat to beat (SUnitHotUpdateEntry, Unit.h); the client applies them after
    /// mUnitUpdates.
    fa::vector<SUnitHotUpdateEntry> mUnitHotUpdates;
    /// Added in our engine implementation (sim_SyncEntityDelta): entity records that leave out the
    /// members that change rarely (SEntityHotUpdateEntry); the client applies them after mEntityUpdates.
    fa::vector<SEntityHotUpdateEntry> mEntityHotUpdates;
#endif

    /**
     * Initializes one sync-packet payload with zeroed scalar lanes and empty
     * legacy vector containers.
     */
    SSyncData();

    /**
     * Releases every owned sync-packet lane, including hidden publication vectors, shared debug/terrain handles, the
     * inline audio request queue, and the owned stream pointer.
     */
    ~SSyncData();

    /**
     * Returns the element counts of the five large lanes: the audio request fastvector (+0x18, 0x1C stride) and the
     * army (0x160), entity (0xD8), unit (0x238) and published command-packet (0x78) vectors.
     */
    [[nodiscard]] SSyncSizes GetSizes() const;

    /**
     * Reserves each of those five lanes to the given counts. `Sim::Sync` calls
     * it on the fresh packet with the previous beat's sizes.
     */
    void ReserveSizes(const SSyncSizes& sizes);

    void QueuePendingCommandEventRemoval(CmdId commandId);
  };
  SCFA_RUNTIME_LAYOUT_ASSERT(sizeof(SSTICommandConstantData) == 0x3C, "SSTICommandConstantData size must be 0x3C");
  SCFA_RUNTIME_LAYOUT_ASSERT(
    offsetof(SSTICommandConstantData, unk2) == 0x20,
    "SSTICommandConstantData::unk2 offset must be 0x20"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SSyncData, mFocusArmy) == 0x004, "SSyncData::mFocusArmy offset must be 0x004");
  SCFA_LAYOUT_ASSERT(offsetof(SSyncData, mCurTick) == 0x008, "SSyncData::mCurTick offset must be 0x008");
  SCFA_LAYOUT_ASSERT(offsetof(SSyncData, mAdvanced) == 0x00C, "SSyncData::mAdvanced offset must be 0x00C");
  SCFA_LAYOUT_ASSERT(offsetof(SSyncData, mStream) == 0x010, "SSyncData::mStream offset must be 0x010");
  SCFA_LAYOUT_ASSERT(offsetof(SSyncData, mAudioRequests) == 0x018, "SSyncData::mAudioRequests offset must be 0x018");
  SCFA_LAYOUT_ASSERT(offsetof(SSyncData, mNewGrids) == 0x108, "SSyncData::mNewGrids offset must be 0x108");
  SCFA_LAYOUT_ASSERT(offsetof(SSyncData, mArmyUpdates) == 0x118, "SSyncData::mArmyUpdates offset must be 0x118");
  SCFA_LAYOUT_ASSERT(offsetof(SSyncData, mNewEntities) == 0x128, "SSyncData::mNewEntities offset must be 0x128");
  SCFA_LAYOUT_ASSERT(offsetof(SSyncData, mNewUnits) == 0x138, "SSyncData::mNewUnits offset must be 0x138");
  SCFA_LAYOUT_ASSERT(offsetof(SSyncData, mEntityUpdates) == 0x148, "SSyncData::mEntityUpdates offset must be 0x148");
  SCFA_LAYOUT_ASSERT(offsetof(SSyncData, mUnitUpdates) == 0x158, "SSyncData::mUnitUpdates offset must be 0x158");
  SCFA_LAYOUT_ASSERT(offsetof(SSyncData, mDeleteIds) == 0x168, "SSyncData::mDeleteIds offset must be 0x168");
  SCFA_LAYOUT_ASSERT(offsetof(SSyncData, mEraseIds) == 0x178, "SSyncData::mEraseIds offset must be 0x178");
  SCFA_LAYOUT_ASSERT(
    offsetof(SSyncData, mPublishedCommandDescriptors) == 0x188,
    "SSyncData::mPublishedCommandDescriptors offset must be 0x188"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSyncData, mPublishedCommandPackets) == 0x198,
    "SSyncData::mPublishedCommandPackets offset must be 0x198"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSyncData, mPendingCommandEventRemovals) == 0x1A8,
    "SSyncData::mPendingCommandEventRemovals offset must be 0x1A8"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSyncData, mPendingReleasedCommandIds) == 0x1B8,
    "SSyncData::mPendingReleasedCommandIds offset must be 0x1B8"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SSyncData, mParticleBuffer) == 0x1C8, "SSyncData::mParticleBuffer offset must be 0x1C8");
  SCFA_LAYOUT_ASSERT(offsetof(SSyncData, mAddDecals) == 0x1D0, "SSyncData::mAddDecals offset must be 0x1D0");
  SCFA_LAYOUT_ASSERT(offsetof(SSyncData, mRemoveDecals) == 0x1E0, "SSyncData::mRemoveDecals offset must be 0x1E0");
  SCFA_LAYOUT_ASSERT(offsetof(SSyncData, mCamShakeParams) == 0x1F0, "SSyncData::mCamShakeParams offset must be 0x1F0");
  SCFA_LAYOUT_ASSERT(offsetof(SSyncData, mFollowCameras) == 0x200, "SSyncData::mFollowCameras offset must be 0x200");
  SCFA_LAYOUT_ASSERT(offsetof(SSyncData, mPoseUpdates) == 0x220, "SSyncData::mPoseUpdates offset must be 0x220");
  SCFA_LAYOUT_ASSERT(
    offsetof(SSyncData, mPlayableRectUpdates) == 0x230,
    "SSyncData::mPlayableRectUpdates offset must be 0x230"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SSyncData, mDesyncs) == 0x240, "SSyncData::mDesyncs offset must be 0x240");
  SCFA_LAYOUT_ASSERT(offsetof(SSyncData, mPausedBy) == 0x250, "SSyncData::mPausedBy offset must be 0x250");
  SCFA_LAYOUT_ASSERT(
    offsetof(SSyncData, mSubmitArmyStats) == 0x254,
    "SSyncData::mSubmitArmyStats offset must be 0x254"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SSyncData, mGameOver) == 0x270, "SSyncData::mGameOver offset must be 0x270");
  SCFA_LAYOUT_ASSERT(offsetof(SSyncData, mFogOfWar) == 0x271, "SSyncData::mFogOfWar offset must be 0x271");
  SCFA_LAYOUT_ASSERT(offsetof(SSyncData, mTerrainUpdate) == 0x274, "SSyncData::mTerrainUpdate offset must be 0x274");
  SCFA_LAYOUT_ASSERT(offsetof(SSyncData, mSimResources) == 0x27C, "SSyncData::mSimResources offset must be 0x27C");
  SCFA_LAYOUT_ASSERT(offsetof(SSyncData, mPrintField) == 0x284, "SSyncData::mPrintField offset must be 0x284");
  SCFA_LAYOUT_ASSERT(
    offsetof(SSyncData, mTickDebugCanvas) == 0x2A4,
    "SSyncData::mTickDebugCanvas offset must be 0x2A4"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSyncData, mBeatDebugCanvas) == 0x2AC,
    "SSyncData::mBeatDebugCanvas offset must be 0x2AC"
  );
  SCFA_LAYOUT_ASSERT(sizeof(SSyncData) == 0x2B8, "SSyncData size must be 0x2B8");
  SCFA_RUNTIME_LAYOUT_ASSERT(
    offsetof(SSyncData, mEntityUpdates) == 0x148,
    "SSyncData::mEntityUpdates offset must be 0x148"
  );
  SCFA_RUNTIME_LAYOUT_ASSERT(
    offsetof(SSyncData, mUnitUpdates) == 0x158,
    "SSyncData::mUnitUpdates offset must be 0x158"
  );
  SCFA_RUNTIME_LAYOUT_ASSERT(offsetof(SSyncData, mDeleteIds) == 0x168, "SSyncData::mDeleteIds offset must be 0x168");
  SCFA_RUNTIME_LAYOUT_ASSERT(offsetof(SSyncData, mEraseIds) == 0x178, "SSyncData::mEraseIds offset must be 0x178");
  SCFA_RUNTIME_LAYOUT_ASSERT(
    offsetof(SSyncData, mPublishedCommandDescriptors) == 0x188,
    "SSyncData::mPublishedCommandDescriptors offset must be 0x188"
  );
  SCFA_RUNTIME_LAYOUT_ASSERT(
    offsetof(SSyncData, mPublishedCommandPackets) == 0x198,
    "SSyncData::mPublishedCommandPackets offset must be 0x198"
  );
  SCFA_RUNTIME_LAYOUT_ASSERT(
    offsetof(SSyncData, mPendingCommandEventRemovals) == 0x1A8,
    "SSyncData::mPendingCommandEventRemovals offset must be 0x1A8"
  );
  SCFA_RUNTIME_LAYOUT_ASSERT(
    offsetof(SSyncData, mPendingReleasedCommandIds) == 0x1B8,
    "SSyncData::mPendingReleasedCommandIds offset must be 0x1B8"
  );
  SCFA_RUNTIME_LAYOUT_ASSERT(offsetof(SSyncData, mPausedBy) == 0x250, "SSyncData::mPausedBy offset must be 0x250");
  SCFA_RUNTIME_LAYOUT_ASSERT(
    offsetof(SSyncData, mSubmitArmyStats) == 0x254,
    "SSyncData::mSubmitArmyStats offset must be 0x254"
  );
  SCFA_RUNTIME_LAYOUT_ASSERT(offsetof(SSyncData, mGameOver) == 0x270, "SSyncData::mGameOver offset must be 0x270");
  SCFA_RUNTIME_LAYOUT_ASSERT(sizeof(SSyncData) == 0x2B8, "SSyncData size must be 0x2B8");

  /**
   * Appends one unit-create sync packet to `syncData->mNewUnits` and returns
   * a pointer to the stored element.
   */
  SCreateUnitParams* QueueCreateUnitParams(SSyncData* syncData, const SCreateUnitParams& params);

  /**
   * Appends one default `SEntityVariableUpdateEntry` to `syncData->mEntityUpdates`, then overwrites the record's entity
   * id and assignment-copies the supplied variable payload into it, returning a pointer to the stored element.
   */
  SEntityVariableUpdateEntry*
  QueueEntityVariableUpdate(SSyncData* syncData, EntId entityId, const SSTIEntityVariableData& variableData);

  /**
   * Appends one default `SUnitVariableUpdateEntry` to `syncData->mUnitUpdates` (header word 0xF0000000 in `mEntityId` +
   * default-constructed `SSTIUnitVariableData`).
   */
  SUnitVariableUpdateEntry*
  QueueUnitVariableUpdate(SSyncData* syncData, EntId entityId, const SSTIUnitVariableData& variableData);

  /**
   * Sets the trailing recon-flag word (`SUnitVariableUpdateEntry::mReconFlags`, +0x230) on a queued unit-update record.
   */
  void SetUnitUpdateReconFlags(SUnitVariableUpdateEntry* entry, std::int32_t reconFlags) noexcept;

  /**
   * 8-byte lock cell used by CSimDriver (matches +0x30..+0x37 layout).
   */
  /**
   * Paged deque of pending sync-data payload pointers, matching a
   * `boost::ptr_deque<SSyncData>` binding over `std::deque<SSyncData*>`.
   *
   * Field layout is exactly `fa::deque<SSyncData*>`'s 0x14-byte ABI
   * (`_Myproxy`/`_Map`/`_Mapsize`/`_Myoff`/`_Mysize`). This is NOT a flat
   * single-array ring buffer; every live element sits behind a `_Map`
   * page-pointer lookup, exactly like every other `fa::deque<T>` user in this
   * codebase.
   */
  struct SSyncDataQueue
  {
    fa::deque<SSyncData*> mSyncdat; // +0x00, binary field name

    ~SSyncDataQueue();

    bool Empty() const;
    [[nodiscard]] uint32_t Size() const noexcept
    {
      return static_cast<uint32_t>(mSyncdat.size());
    }
    void PushBack(SSyncData* data);
    SSyncData* PopFront();

    /**
     * Destroys and null-clears every live payload currently queued, walking the deque's real page/lane storage via its
     * iterators.
     */
    void DrainLiveRingBufferRange() noexcept;

    void ClearAndDelete();
  };
  SCFA_RUNTIME_LAYOUT_ASSERT(sizeof(SSyncDataQueue) == 0x14, "SSyncDataQueue size must be 0x14");

  /**
   * Pops the front element off the sync-data queue, transfers ownership to the caller, and throws
   * `boost::bad_ptr_container_operation` with the message "'pop_front()' on empty container" when the queue is empty.
   */
  [[nodiscard]] SSyncData* PopFrontSSyncDataPtrDeque(SSyncDataQueue& queue);

  enum class EDriverState : int32_t
  {
    Startup = 0,
    Ready = 1,
    Dispatching = 2,
    WaitingForMainThread = 3,
    Stopped = 4,
    Failed = 5,
  };

  /**
   * Concrete simulation-thread driver.
   *
   * Size:    0x230
   */
  class CSimDriver final : public ISTIDriver
  {
    friend struct CSimDriverLayoutAssertions;

  public:
    /**
     * Initializes driver state, synchronization primitives, marshaller, and startup thread state.
     */
    CSimDriver(
      fa::auto_ptr<scfa::Stream> stream,
      fa::auto_ptr<CClientManagerImpl> clientManager,
      const std::shared_ptr<LaunchInfoBase>& launchInfo,
      uint32_t commandSourceId
    );

    /**
     * Performs full shutdown and releases all owned resources.
     */
    ~CSimDriver() override;

    /// Added in our engine implementation (issue #575): the launch the driver was made with, kept after the driver
    /// drops its own once the sim is built.
    [[nodiscard]] std::shared_ptr<LaunchInfoBase> GetLaunchInfo() const;

    // Slot order matches ISTIDriver; addresses here are CSimDriver override entrypoints.
    void DisconnectClients() override;
    void ShutDown() override;
    CClientManagerImpl* GetClientManager() override;
    void NoOp() override;
    void Dispatch() override;
    void IncrementOutstandingRequests() override;
    void DecrementOutstandingRequestsAndSignal() override;
    bool HasSyncData() override;
    void GetSyncData(SSyncData*& outSyncData) override;
    HANDLE GetSyncDataAvailableEvent() override;
    double GetSimSpeed() override;
    void SetArmyIndex(int armyIndex) override;
    /**
     * Updates pending focus army without lock/event side effects.
     */
    void SetPendingFocusArmyRaw(std::int32_t focusArmy) noexcept;
    void SetGeomCams(const fa::vector<GeomCamera3>& geoCams) override;
    void SetSyncFilterMaskA(const SSyncFilterMaskBlock& block) override;
    void SetSyncFilterMaskB(const SSyncFilterMaskBlock& block) override;
    void SetSyncFilterOptionFlag(bool value) override;
    void RequestPause(std::int32_t* outCommandCookie = nullptr) override;
    void Resume(std::int32_t* outCommandCookie = nullptr) override;
    CmdId SingleStep() override;
    CmdId CreateUnit(uint32_t armyIndex, const RResId& id, const SCoordsVec2& pos, float heading) override;
    CmdId CreateProp(const char* id, const moho::math::Vector3f& loc) override;
    CmdId DestroyEntity(EntId entityId) override;
    CmdId WarpEntity(EntId entityId, const VTransform& transform) override;
    CmdId ProcessInfoPair(EntId entityId, scfa::StrArg key, scfa::StrArg val) override;
    CmdId
    IssueCommand(const BVSet<EntId, EntIdUniverse>& entities, const SSTICommandIssueData& data, bool clear) override;
    CmdId IssueFactoryCommand(
      const BVSet<EntId, EntIdUniverse>& entities,
      const SSTICommandIssueData& data,
      bool clear
    ) override;
    CmdId IncreaseCommandCount(CmdId id, int count) override;
    CmdId DecreaseCommandCount(CmdId id, int count) override;
    CmdId SetCommandTarget(CmdId id, const SSTITarget& target) override;
    CmdId SetCommandType(CmdId id, EUnitCommandType type) override;
    CmdId SetCommandCells(
      CmdId id,
      const scfa::core::FastVector<SOCellPos>& cells,
      const moho::math::Vector3<float>& target
    ) override;
    CmdId RemoveCommandFromUnitQueue(CmdId id, EntId unitId) override;
    CmdId ExecuteLuaInSim(const char* lua, const LuaPlus::LuaObject& args) override;
    CmdId LuaSimCallback(
      const char* fnName,
      const LuaPlus::LuaObject& args,
      const BVSet<EntId, EntIdUniverse>& entities
    ) override;
    CmdId ExecuteDebugCommand(
      const char* command,
      const moho::math::Vector3<float>& worldPos,
      uint32_t focusArmy,
      const BVSet<EntId, EntIdUniverse>& entities
    ) override;
    Sim* ProcessEvents() override;
    void ReleaseInterlockRef() override;
    void RequestSaveGame(ISaveRequest* request) override;
    void DrawNetworkStats(CD3DPrimBatcher* batcher, float anchorX, float anchorY, float scaleX, float scaleY) override;

    /**
     * Added in our engine implementation (dedicated-server plan WPL.4): the body of DrawNetworkStats, defined with the
     * client's drawing code in moho/sim/SimDriverNetworkStats.cpp.
     */
    void DrawNetworkStatsPanel(CD3DPrimBatcher* batcher, float anchorX, float anchorY, float scaleX, float scaleY);

    DWORD PerformNextEvent();

    // ---- diagnostics-only readouts (crash report section; no behaviour) ----
    [[nodiscard]] int32_t DiagDispatchBeat() const
    {
      return mDispatchBeat;
    }
    [[nodiscard]] int32_t DiagNextIssueBeat() const
    {
      return mNextIssueBeat;
    }
    [[nodiscard]] EDriverState DiagDriverState() const
    {
      return mState;
    }

    /// Added in our engine implementation (headless, plan WPR.12): the sim, read-only. headless reads a beat's checksum
    /// from `Sim::mSimHashes` after taking that beat's packet off the queue.
    [[nodiscard]] const Sim* GetSimForReplayCheck() const noexcept
    {
      return mSim.get();
    }

    /**
     * Added in our engine implementation (multiplayer saves, issue #575): saves the sim once exactly `dispatchBeat`
     * beats have run (`mDispatchBeat`), the same count on every player's machine.
     */
    void RequestSaveGameAtBeat(ISaveRequest* request, int32_t dispatchBeat);

    /**
     * Added in our engine implementation (issue #580): as `RequestSaveGameAtBeat`, but saved before the first dispatch
     * for which `when(mDispatchBeat)` says yes; asked under `mLock` before each dispatch.
     */
    void RequestSaveGameWhen(ISaveRequest* request, std::function<bool(int32_t dispatchBeat)> when);

    /**
     * Added in our engine implementation (issue #575): calls `fn` with the next beat this client will issue, under
     * the lock the issue thread holds while it sends beats, so whatever `fn` sends leaves before any later beat.
     */
    template <class Fn>
    void WithIssueBeat(
      Fn&& fn
    )
    {
      fa::mutex::scoped_lock lock(mLock);
      fn(mNextIssueBeat, mDispatchBeat);
    }

  private:
    /**
     * Runs one dispatch beat, then executes sync publication and sim-rate sampling.
     */
    void ExecuteDispatchStepLocked(fa::mutex::scoped_lock& lock);
    /**
     * Unlocks the driver mutex, runs one `Sim::Sync` publish pass, relocks,
     * verifies historical checksums when available, and enqueues the sync packet.
     */
    void FinalizeSyncDispatchLocked(fa::mutex::scoped_lock& lock);

    /**
     * Body of the driver's "Issue" thread. Beats the client manager, works out how far ahead of the executed beat it
     * may issue - from the negotiated sim rate, or from what the other clients have queued when the sim is blocked.
     */
    void ThreadRun();

    /**
     * Body of the bootstrap thread. Builds the simulation from the launch info, wires the command stream through a
     * fresh decoder, starts the issue thread, publishes the opening sync the frame machine waits on.
     */
    void ThreadCreateSim();

    void MarkFirstConnectionActivityLocked();
    /**
     * Queries the client-manager available beat lane and promotes `mState` to `Dispatching` when the available beat has
     * reached `mDispatchBeat`.
     */
    void PromoteToDispatchingWhenBeatAvailable(int beatQuerySeed);
    /**
     * Stores one driver-state lane and notifies all waiters on `mStateChanged`.
     */
    void SetStateAndNotify(EDriverState state);
    void PreparePendingSaveRequestLocked(fa::mutex::scoped_lock& lock);

    /// Added in our engine implementation (issue #575): queues a `RequestSaveGameAtBeat` request once its beat has
    /// come. Under `mLock`.
    void PromoteBeatSaveLocked();
    // Local source-side adapter for removed out-param command-cookie returns.
    static void JoinAndDeleteThread(fa::thread*& thread);

  private:
    // The five owners below are smart pointers, not raw ones. `~CSimDriver`'s
    // body ends after the two `CloseHandle`s. The constructor's unwind funclets
    // destroy the same members through their smart-pointer destructors when a
    // later initialiser throws.
    std::unique_ptr<Sim> mSim;                       // +0x04
    fa::auto_ptr<CClientManagerImpl> mClientManager; // +0x08
    fa::auto_ptr<scfa::Stream> mStream;              // +0x0C
    std::shared_ptr<LaunchInfoBase> mLaunchInfo;     // +0x10
    uint32_t mCommandSourceId = 0;                   // +0x18
    int32_t mLastDequeuedBeat = -1;                  // +0x1C
    int32_t mDispatchBeat = 1;                       // +0x20
    // The next beat the issue thread will hand to the marshaller. The command
    // methods hand this same number back to their caller as the "cookie" for
    // the command they just issued - it is the beat that command lands on.
    int32_t mNextIssueBeat = 1;                 // +0x24
    std::unique_ptr<CMarshaller> mMarshaller;   // +0x28
    std::unique_ptr<CDecoder> mDecoder;         // +0x2C
    // Constructed and destroyed in place: `boost::mutex::mutex`, `~mutex`, both
    // on `this+0x30`.
    fa::mutex mLock;                     // +0x30
    fa::thread* mSimThread = nullptr;    // +0x38
    int32_t mOutstandingRequests = 1;    // +0x3C
    scfa::time::Timer mTimer;            // +0x40
    HANDLE mConnectionEvent = nullptr;   // +0x48
    // +0x4C..+0x4F: compiler-inserted alignment before 8-byte cycle timestamp.
    int64_t mLastSyncCycleTime = 0; // +0x50
    bool mStopSimThread = false;    // +0x58
    // +0x59..+0x5F: compiler-inserted alignment before 8-byte cycle timestamp.
    int64_t mFirstCommandCycleTime = 0; // +0x60
    bool mSimBusy = false;              // +0x68
    // +0x69..+0x6B: compiler-inserted alignment before pointer.
    fa::thread* mCreateSimThread = nullptr;    // +0x6C
    bool mStopCreateSimThread = false;         // +0x70
    // +0x71..+0x73: compiler-inserted alignment before boost::condition.
    fa::condition mStateChanged;                 // +0x74
    EDriverState mState = EDriverState::Startup; // +0x8C
    SSyncDataQueue mSyncDataQueue;               // +0x90
    HANDLE mSyncDataAvailableEvent = nullptr;    // +0xA4
    bool mInterlockedMode = false;               // +0xA8
    // +0xA9..+0xAB: compiler-inserted alignment before int32.
    int32_t mInterlockRefCount = 0;           // +0xAC
    SSyncFilter mPendingSyncFilter;           // +0xB0
    SSyncFilter mActiveSyncFilter;            // +0x120
    ISaveRequest* mSaveGameRequest = nullptr; // +0x190
    bool mWantsToSave = false;                // +0x194
    // +0x195..+0x197: compiler-inserted alignment before 4-byte aligned flag group.
    alignas(4) bool mSaveRequestUsesSuggestedName = false; // +0x198
    // +0x199..+0x19B: compiler-inserted alignment before string.
    fa::string mPendingSaveName;  // +0x19C
    NetSpeeds mSimSpeedSamples;   // +0x1B8
    int32_t mCurrentSimRate = 10; // +0x228
  };

  struct CSimDriverLayoutAssertions
  {
    SCFA_RUNTIME_LAYOUT_ASSERT(sizeof(CSimDriver) == 0x230, "CSimDriver size must be 0x230");
    SCFA_RUNTIME_LAYOUT_ASSERT(offsetof(CSimDriver, mClientManager) == 0x8, "mClientManager offset mismatch");
    SCFA_RUNTIME_LAYOUT_ASSERT(offsetof(CSimDriver, mMarshaller) == 0x28, "mMarshaller offset mismatch");
    SCFA_RUNTIME_LAYOUT_ASSERT(offsetof(CSimDriver, mLastSyncCycleTime) == 0x50, "mLastSyncCycleTime offset mismatch");
    SCFA_RUNTIME_LAYOUT_ASSERT(offsetof(CSimDriver, mStopSimThread) == 0x58, "mStopSimThread offset mismatch");
    SCFA_RUNTIME_LAYOUT_ASSERT(
      offsetof(CSimDriver, mFirstCommandCycleTime) == 0x60,
      "mFirstCommandCycleTime offset mismatch"
    );
    SCFA_RUNTIME_LAYOUT_ASSERT(offsetof(CSimDriver, mSimBusy) == 0x68, "mSimBusy offset mismatch");
    SCFA_RUNTIME_LAYOUT_ASSERT(offsetof(CSimDriver, mCreateSimThread) == 0x6C, "mCreateSimThread offset mismatch");
    SCFA_RUNTIME_LAYOUT_ASSERT(
      offsetof(CSimDriver, mStopCreateSimThread) == 0x70,
      "mStopCreateSimThread offset mismatch"
    );
    SCFA_RUNTIME_LAYOUT_ASSERT(offsetof(CSimDriver, mState) == 0x8C, "mState offset mismatch");
    SCFA_RUNTIME_LAYOUT_ASSERT(
      offsetof(CSimDriver, mSyncDataAvailableEvent) == 0xA4,
      "mSyncDataAvailableEvent offset mismatch"
    );
    SCFA_RUNTIME_LAYOUT_ASSERT(offsetof(CSimDriver, mInterlockedMode) == 0xA8, "mInterlockedMode offset mismatch");
    SCFA_RUNTIME_LAYOUT_ASSERT(offsetof(CSimDriver, mInterlockRefCount) == 0xAC, "mInterlockRefCount offset mismatch");
    SCFA_RUNTIME_LAYOUT_ASSERT(offsetof(CSimDriver, mPendingSyncFilter) == 0xB0, "mPendingSyncFilter offset mismatch");
    SCFA_RUNTIME_LAYOUT_ASSERT(offsetof(CSimDriver, mActiveSyncFilter) == 0x120, "mActiveSyncFilter offset mismatch");
    SCFA_RUNTIME_LAYOUT_ASSERT(offsetof(CSimDriver, mSaveGameRequest) == 0x190, "mSaveGameRequest offset mismatch");
    SCFA_RUNTIME_LAYOUT_ASSERT(offsetof(CSimDriver, mWantsToSave) == 0x194, "mWantsToSave offset mismatch");
    SCFA_RUNTIME_LAYOUT_ASSERT(
      offsetof(CSimDriver, mSaveRequestUsesSuggestedName) == 0x198,
      "mSaveRequestUsesSuggestedName offset mismatch"
    );
    SCFA_RUNTIME_LAYOUT_ASSERT(offsetof(CSimDriver, mPendingSaveName) == 0x19C, "mPendingSaveName offset mismatch");
    SCFA_RUNTIME_LAYOUT_ASSERT(offsetof(CSimDriver, mSimSpeedSamples) == 0x1B8, "mSimSpeedSamples offset mismatch");
    SCFA_RUNTIME_LAYOUT_ASSERT(offsetof(CSimDriver, mCurrentSimRate) == 0x228, "mCurrentSimRate offset mismatch");
  };

  /**
   * Factory that transfers stream/client ownership and returns a new `CSimDriver`.
   */
  ISTIDriver* SIM_CreateDriver(
    CClientManagerImpl* clientManager,
    scfa::Stream* stream,
    const std::shared_ptr<LaunchInfoBase>& launchInfo,
    uint32_t commandSourceId
  );

  /**
   * Added in our engine implementation: how the issue thread of the driver created next paces
   * beats. Set by the session right before `SIM_CreateDriver`.
   * - Network: the original pacing, for every session with network peers (players or observers).
   * - Replay: a replay; `sim_ReplayLead` applies.
   * - Local: one human client and no network connector (a single-player skirmish or campaign);
   *   `sim_LocalLead` applies.
   */
  enum class ESimSessionPacing : std::uint8_t
  {
    Network,
    Replay,
    Local,
  };

  void SIM_SetSessionPacing(ESimSessionPacing pacing) noexcept;

  /**
   * Added in our engine implementation (game server): keep issuing beats while the sim is paused. A lockstep client
   * waits for some player's beat there, as any command of a player comes with one.
   */
  void SIM_SetIssueWhilePaused(bool issue) noexcept;

  /// Added in our engine implementation: the pacing `SIM_SetSessionPacing` last
  /// set.
  [[nodiscard]] ESimSessionPacing SIM_GetSessionPacing() noexcept;

  /**
   * Added in our engine implementation: the rate the sim last measured it can hold, from its median
   * beat time, whatever the pacing. 1.0 is speed +0 (100 ms a beat); 0 before its first measure.
   */
  [[nodiscard]] float SIM_GetMeasuredGameRate() noexcept;

  /**
   * Added in our engine implementation: user-side console variables. Outside network sessions the
   * issue thread keeps this many beats issued beyond the last one the main thread has taken off
   * the sync queue (on top of the original rate schedule, see `sim_LeadOnSchedule`), so the sim
   * computes the next beats while the frame renders. The requested speed still holds: the main
   * thread drains the queue on its own clock. 0 restores the original pacing.
   * - `sim_ReplayLead` (replays, default 10): a replay issues no commands, so the lead only
   *   changes how fast it plays, never what it computes.
   * - `sim_LocalLead` (single player, default 2): a command still lands on the next issued beat,
   *   so a larger lead would delay the player's orders by that many beats; keep it small.
   */
  extern int sim_ReplayLead;
  extern int sim_LocalLead;

  /**
   * Added in our engine implementation: user-side console variable, used while a lead applies. 1
   * (default): the issue thread keeps the original rate schedule, run that many beats ahead, so
   * beats keep coming at the requested rate between frames. 0: only the fixed lead past the last
   * dequeued beat, which lets a frame take at most about that many beats and caps the session at
   * lead x frame rate.
   */
  extern int sim_LeadOnSchedule;

  /**
   * Added in our engine implementation: user-side console variables for the display-clock skew correction.
   * - `wld_SkewCorrection` (default 0): 1 announces it to the other players (`net_PeerFeatures`); in
   *   a network game where all of them announce it, `GetSimSpeed` returns how many beats the beat on
   *   screen is ahead of real time (negative when behind), measured tick by tick from the first
   *   tick on screen with paused time left out. `WLD_GetSimRate` then runs the display clock at
   *   `wld_SkewRateAdjustBase^-skew`, within [1 / `wld_SkewRateAdjustMax`, `wld_SkewRateAdjustMax`].
   *   It changes when beats are issued, never what the sim computes.
   * - `wld_SkewMaxLag` (default 2 s): the skew is clamped to this much real time either way.
   * - `wld_SkewLog` (default 0): log the drift every this many seconds.
   * - `wld_PreciseSharedStart` (default 1): in a network session the count is measured against the
   *   moment the last player's ready message left its sender (`CClientManagerImpl::EstimateSharedStartUs`),
   *   which every player times alike, so every player's screen keeps to one schedule; 0 counts
   *   from this client's own first tick on screen, as outside network sessions.
   * - `wld_ReadyAfterFirstFrame` (default 1): this client's ready message waits for the first frame of
   *   the game interface to be drawn; 0 sends it before that frame.
   */
  extern int wld_SkewCorrection;
  extern float wld_SkewMaxLag;
  extern int wld_SkewLog;
  extern int wld_PreciseSharedStart;
  extern int wld_ReadyAfterFirstFrame;

  /**
   * Added in our engine implementation: while a lead paces the session (see above), the sim's measured speed (game time
   * per real time, from its median beat cost) before it is rounded down to a whole rate step; 0 otherwise.
   */
  [[nodiscard]] float SIM_GetLeadSimSpeedEstimate() noexcept;

  /**
   * Added in our engine implementation (dedicated-server plan WPL.4):
   * CSimDriver::DrawNetworkStatsPanel for CSimDriver::DrawNetworkStats.
   * moho/sim/SimDriverNetworkStats.cpp (client) sets it during static initialisation;
   * without a client there is nothing to draw on.
   */
  using SimDriverNetworkStatsDrawHook =
    void (*)(CSimDriver& driver, CD3DPrimBatcher* batcher, float anchorX, float anchorY, float scaleX, float scaleY);
  extern SimDriverNetworkStatsDrawHook sSimDriverNetworkStatsDraw;

} // namespace moho
