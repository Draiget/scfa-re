// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "platform/FieldOrder.h"
#include <cstddef>
#include <cstdint>

#include "moho/misc/Listener.h"
#include "moho/misc/WeakPtr.h"
#include "moho/task/CCommandTask.h"
#include "moho/unit/ECommandEvent.h"
#include "moho/unit/tasks/CBuildTaskHelper.h"

namespace scfa
{
  class ReadArchive;
  class WriteArchive;
} // namespace scfa

namespace moho
{
  class IAiCommandDispatchImpl;
  class CUnitCommand;
  class Unit;

  /**
   * Builds the repair-task command/listener subobjects, initializes the shared
   * build helper, binds the target weak lane, and primes the repair mode flags.
   */
  class CUnitRepairTask : public CCommandTask, public Listener<ECommandEvent>
  {
  public:
    static scfa::RType* sType;

    /**
     * Deserializes repair-task runtime state in binary lane order: command-task
     * base, helper lane, command pointer lane, weak target lanes, then flags.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Serializes repair-task runtime state (base command-task lane, build
     * helper, bound command pointer, weak target lanes, and state flags).
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    /**
     * Builds the repair-task command/listener subobjects, initializes the shared build helper, binds the target weak
     * lane, and primes the repair mode flags.
     */
    CUnitRepairTask(CCommandTask* parentTask, Unit* targetUnit, bool isSiloBuild);

    CUnitRepairTask();

    /**
     * Allocates one repair task and constructs it in place, returning null if
     * the allocation failed.
     */
    static CUnitRepairTask* Allocate(CCommandTask* parentTask, Unit* targetUnit, bool isSiloBuild);

    /**
     * Runs the "ClearWork" unit script, detaches the embedded command-event listener, clears the owner unit's repairing
     * state bit, zeros its work progress and builder aim target.
     */
    ~CUnitRepairTask() override;

    /**
     * Repair/assist build-task state machine (Preparing/Waiting/Starting/ Processing/Complete): bails when the target
     * is gone, is the owner, or is fully healed and CanRepair() clears it.
     */
    int Execute() override;

    /**
     * Command-event handler: cancels the active repair (clears the build-target's NoReclaim bit, zeros owner work
     * progress, stops the build helper, unlinks the build-target lane).
     */
    void OnEvent(ECommandEvent event) override;

  private:
    /**
     * Returns whether the target may currently be repaired: false when the target needs refuel (fuel-using blueprint
     * with fuel ratio below full) or is a SHIELD whose shielded focus is itself damaged; true otherwise.
     */
    [[nodiscard]] bool CanRepair();

  public:
    SCFA_PACKED_PLACE(CBuildTaskHelper mBuildHelper);  // 0x40
    SCFA_PACKED_PLACE(WeakPtr<Unit> mTargetUnit);      // 0x88
    SCFA_PACKED_PLACE(WeakPtr<Unit> mBuildTargetUnit); // 0x90
    SCFA_PACKED_PLACE(bool mInPosition);               // 0x98
    SCFA_PACKED_PLACE(bool mIsSilo);                   // 0x99
    SCFA_PACKED_PLACE(bool mGuardAssistMode);          // 0x9A
    SCFA_PACKED_PLACE(bool mInheritingWork);           // 0x9B
    SCFA_RETAIL_PLACE(CBuildTaskHelper mBuildHelper);  // 0x40
    CUnitCommand* mCommand;         // 0x84
    SCFA_RETAIL_PLACE(WeakPtr<Unit> mTargetUnit);      // 0x88
    SCFA_RETAIL_PLACE(WeakPtr<Unit> mBuildTargetUnit); // 0x90
    SCFA_RETAIL_PLACE(bool mInPosition);               // 0x98
    SCFA_RETAIL_PLACE(bool mIsSilo);                   // 0x99
    SCFA_RETAIL_PLACE(bool mGuardAssistMode);          // 0x9A
    SCFA_RETAIL_PLACE(bool mInheritingWork);           // 0x9B
  };

  SCFA_LAYOUT_ASSERT(sizeof(CUnitRepairTask) == 0x9C, "CUnitRepairTask size must be 0x9C");
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitRepairTask, mBuildHelper) == 0x40,
    "CUnitRepairTask::mBuildHelper offset must be 0x40"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CUnitRepairTask, mCommand) == 0x84, "CUnitRepairTask::mCommand offset must be 0x84");
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitRepairTask, mTargetUnit) == 0x88,
    "CUnitRepairTask::mTargetUnit offset must be 0x88"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitRepairTask, mBuildTargetUnit) == 0x90,
    "CUnitRepairTask::mBuildTargetUnit offset must be 0x90"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitRepairTask, mInPosition) == 0x98,
    "CUnitRepairTask::mInPosition offset must be 0x98"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CUnitRepairTask, mIsSilo) == 0x99, "CUnitRepairTask::mIsSilo offset must be 0x99");
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitRepairTask, mGuardAssistMode) == 0x9A,
    "CUnitRepairTask::mGuardAssistMode offset must be 0x9A"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitRepairTask, mInheritingWork) == 0x9B,
    "CUnitRepairTask::mInheritingWork offset must be 0x9B"
  );
} // namespace moho
