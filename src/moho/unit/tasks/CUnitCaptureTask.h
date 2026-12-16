// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "moho/core/TypePool.h"
#include <cstddef>
#include <cstdint>

#include "moho/misc/CEconomyEvent.h"
#include "moho/misc/Listener.h"
#include "moho/misc/WeakPtr.h"
#include "moho/task/CCommandTask.h"
#include "moho/unit/ECommandEvent.h"

namespace moho
{
  class CAiTarget;
  class CUnitCommand;
  class Entity;
  class Unit;

  /**
   * Runtime owner for unit-capture command task state.
   */
  class CUnitCaptureTask : public CCommandTask, public Listener<ECommandEvent>
  {
  public:
    SCFA_TYPE_POOLED(
      CUnitCaptureTask
    ) // Added in our engine implementation (sim_TypePools): its own dense pool

    /**
     * Initializes capture-task command/listener slices and zeroes capture
     * bookkeeping/economy lanes.
     */
    CUnitCaptureTask();

    /**
     * Initializes one capture-task lane from parent dispatch context, binds
     * target/listener ownership links, and seeds owner focus/target blip state.
     */
    CUnitCaptureTask(CCommandTask* parentTask, Entity* targetEntity);

    /**
     * Unlinks command/listener lanes, clears capture state from owner/target,
     * flushes economy request ownership, and tears down weak-target links.
     */
    ~CUnitCaptureTask() override;

    /**
     * Resolves one capture target from command payload, writes dispatch failure
     * result when absent, and allocates/constructs one capture-task object.
     */
    [[nodiscard]] static CUnitCaptureTask* Create(CCommandTask* parentTask, CAiTarget* commandTarget);

    /**
     * Runs capture-task state transitions from range/setup through capture-cost
     * budgeting, economy-consumption progress, and final capture callbacks.
     */
    [[nodiscard]] int TaskTick();

    int Execute() override;

    /**
     * Saves base command-task state plus capture-task command/target/economy
     * ownership lanes and capture progress/rate values.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    /**
     * Loads base command-task state plus capture-task command/target/economy ownership lanes and capture progress/rate
     * values, replacing the owned economy request and unlinking the prior one from its intrusive lane.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Refreshes target/focus links from current command payload, resets capture
     * progress/economy lanes, and wakes owner task thread for immediate retick.
     */
    void OnEvent(ECommandEvent event) override;

  private:
    /**
     * Toggles target capture-state/captor-count bookkeeping and dispatches
     * start/failed capture script callbacks on owner and target lanes.
     */
    void DoCallback(bool start);

  public:
    CUnitCommand* mCommand;         // +0x40
    WeakPtr<Entity> mTargetEntity;  // +0x44
    bool mHasStarted;               // +0x4C
    std::uint8_t mPad4D[0x03];      // +0x4D
    std::int32_t mCaptureProgress;  // +0x50
    std::int32_t mCaptureTime;      // +0x54
    CEconRequest* mConsumptionData; // +0x58
    SEconValue mCaptureRate;        // +0x5C
  };

  SCFA_LAYOUT_ASSERT(sizeof(CUnitCaptureTask) == 0x64, "CUnitCaptureTask size must be 0x64");
  SCFA_LAYOUT_ASSERT(offsetof(CUnitCaptureTask, mCommand) == 0x40, "CUnitCaptureTask::mCommand offset must be 0x40");
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitCaptureTask, mTargetEntity) == 0x44,
    "CUnitCaptureTask::mTargetEntity offset must be 0x44"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitCaptureTask, mHasStarted) == 0x4C,
    "CUnitCaptureTask::mHasStarted offset must be 0x4C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitCaptureTask, mCaptureProgress) == 0x50,
    "CUnitCaptureTask::mCaptureProgress offset must be 0x50"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitCaptureTask, mCaptureTime) == 0x54,
    "CUnitCaptureTask::mCaptureTime offset must be 0x54"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitCaptureTask, mConsumptionData) == 0x58,
    "CUnitCaptureTask::mConsumptionData offset must be 0x58"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitCaptureTask, mCaptureRate) == 0x5C,
    "CUnitCaptureTask::mCaptureRate offset must be 0x5C"
  );
} // namespace moho
