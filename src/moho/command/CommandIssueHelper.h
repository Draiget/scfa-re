// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "scfa/core/containers/FastVector.h"
#include "legacy/containers/Deque.h"
#include "moho/command/CmdDefs.h"
#include "moho/command/SSTICommandConstantData.h"
#include "moho/command/SSTICommandVariableData.h"
#include "moho/command/UserTarget.h"
#include "moho/sim/SOCellPos.h"
#include "moho/misc/WeakObject.h"
#include "moho/misc/WeakSet.h"

namespace moho
{

  /**
   * Kind of one local command-issue event. The values are the literals the
   * queueing bodies pass to the event constructor: 0, 1, 2, 3, 4, 5.
   */
  enum class ECommandIssueEvent : std::uint32_t
  {
    SelectUnit = 0,
    IncreaseCount = 1,
    DecreaseCount = 2,
    DeselectUnit = 3,
    SetTarget = 4,
    SetCommandType = 5,
  };

  /**
   * One edit the UI made to a command before the sim confirmed it: the helper
   * keeps these in `mLocalQueue` and replays them over the last replicated
   * command state until the sim's beat catches up
   * (`UserCommandIssueHelper::AdvanceLocalEventsToBeat`).
   */
  struct UserCommandIssueLocalEvent
  {
    CmdId mCmdId;                           // +0x00: the sim beat the edit is due on
    ECommandIssueEvent mType;               // +0x04
    WeakSet<UserUnit> mUnits;               // +0x08: SelectUnit / DeselectUnit
    std::int32_t mCount;                    // +0x14: IncreaseCount / DecreaseCount
    UserTarget mTarget;                     // +0x18: SetTarget
    EUnitCommandType mCommandType;          // +0x30: SetCommandType
    std::uint8_t mPad34[0x04];              // +0x34
    scfa::fastvector_n<SOCellPos, 2> mCells; // +0x38

    /**
     * Stores the beat and kind, brings the unit set up empty, zeroes the count and the target's type and weak link, and
     * points the cell vector at its inline storage.
     */
    UserCommandIssueLocalEvent(CmdId cmdId, ECommandIssueEvent type);
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(UserCommandIssueLocalEvent, mType) == 0x04,
    "UserCommandIssueLocalEvent::mType offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UserCommandIssueLocalEvent, mUnits) == 0x08,
    "UserCommandIssueLocalEvent::mUnits offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UserCommandIssueLocalEvent, mCount) == 0x14,
    "UserCommandIssueLocalEvent::mCount offset must be 0x14"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UserCommandIssueLocalEvent, mTarget) == 0x18,
    "UserCommandIssueLocalEvent::mTarget offset must be 0x18"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UserCommandIssueLocalEvent, mCommandType) == 0x30,
    "UserCommandIssueLocalEvent::mCommandType offset must be 0x30"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UserCommandIssueLocalEvent, mCells) == 0x38,
    "UserCommandIssueLocalEvent::mCells offset must be 0x38"
  );
  SCFA_LAYOUT_ASSERT(sizeof(UserCommandIssueLocalEvent) == 0x50, "UserCommandIssueLocalEvent size must be 0x50");

  /**
   * The UI's record of one issued command. It can be weakly referenced: the
   * command queues' link runs and the command graph's draw nodes hold
   * `WeakPtr<UserCommandIssueHelper>`s, whose owner slot is the helper itself
   * (`WeakObject` at +0x00, so the decode is `slot - 0`). The destructor
   * detaches them last, after every member.
   */
  struct UserCommandIssueHelper : WeakObject
  {
    SSTICommandConstantData mConstantData; // +0x004
    SSTICommandVariableData mVariableData; // +0x040 (0x70 with its tail padding)
    std::uint8_t mReservedB0;              // +0x0B0
    std::uint8_t mDeleteWhenDue;           // +0x0B1
    std::uint8_t mVariableDataDirty;       // +0x0B2
    std::uint8_t mReservedB3;              // +0x0B3
    std::int32_t mDueSeqNo;                // +0x0B4
    /// Local edits not yet confirmed by the sim, oldest first. Block size 1
    /// (0x50-byte element), so each map slot owns one event.
    fa::deque<UserCommandIssueLocalEvent> mLocalQueue; // +0x0B8
    /// Units the command applies to, rebuilt from `mVariableData.mEntIds` plus
    /// the queued select/deselect edits (`GetEntitiesUnderCursor`).
    WeakSet<UserUnit> mCursorEntitySet; // +0x0CC

    /**
     * Copies command constant data, initializes variable command payload
     * state and local queue lanes, and creates an empty cursor weak-set.
     */
    UserCommandIssueHelper(
      const SSTICommandConstantData& constantData,
      std::uint8_t deleteWhenDue,
      std::int32_t dueSeqNo
    );

    /**
     * Retires this helper once its due sequence is reached, otherwise drains
     * due local command-issue events and marks variable data dirty.
     */
    void AdvanceLocalEventsToBeat(std::int32_t beat) noexcept;

    /**
     * Removes this helper from the active session command map, releases its cursor weak-set and local event queue, then
     * lets typed command payload members destroy in source order.
     */
    ~UserCommandIssueHelper() noexcept;
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(UserCommandIssueHelper, mConstantData) == 0x004,
    "UserCommandIssueHelper::mConstantData offset must be 0x004"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UserCommandIssueHelper, mVariableData) == 0x040,
    "UserCommandIssueHelper::mVariableData offset must be 0x040"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UserCommandIssueHelper, mReservedB0) == 0x0B0,
    "UserCommandIssueHelper::mReservedB0 offset must be 0x0B0"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UserCommandIssueHelper, mDeleteWhenDue) == 0x0B1,
    "UserCommandIssueHelper::mDeleteWhenDue offset must be 0x0B1"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UserCommandIssueHelper, mVariableDataDirty) == 0x0B2,
    "UserCommandIssueHelper::mVariableDataDirty offset must be 0x0B2"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UserCommandIssueHelper, mDueSeqNo) == 0x0B4,
    "UserCommandIssueHelper::mDueSeqNo offset must be 0x0B4"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UserCommandIssueHelper, mLocalQueue) == 0x0B8,
    "UserCommandIssueHelper::mLocalQueue offset must be 0x0B8"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UserCommandIssueHelper, mCursorEntitySet) == 0x0CC,
    "UserCommandIssueHelper::mCursorEntitySet offset must be 0x0CC"
  );
  SCFA_LAYOUT_ASSERT(sizeof(UserCommandIssueHelper) == 0x0D8, "UserCommandIssueHelper size must be 0x0D8");
} // namespace moho
