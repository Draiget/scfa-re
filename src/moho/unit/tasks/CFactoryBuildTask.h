// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "moho/core/TypePool.h"
#include "platform/FieldOrder.h"
#include <cstddef>
#include <cstdint>

#include "moho/misc/WeakPtr.h"
#include "moho/task/CCommandTask.h"
#include "moho/unit/tasks/CBuildTaskHelper.h"

namespace scfa
{
  class ReadArchive;
  class WriteArchive;
} // namespace scfa

namespace moho
{
  class CUnitCommand;
  class Entity;
  class IAiCommandDispatchImpl;
  struct RUnitBlueprint;
  class Unit;

  /**
   * Source hint: c:\work\rts\main\code\src\sim\AiUnitBuild.cpp
   *
   * Factory build task: drives factory-style unit construction from a command
   * queue dispatch, tracking blueprint, build helper, rally point, and originating
   * command state.
   */
  class CFactoryBuildTask : public CCommandTask
  {
  public:
    SCFA_TYPE_POOLED(
      CFactoryBuildTask
    ) // Added in our engine implementation (sim_TypePools): its own dense pool

    /**
     * Initializes one detached factory-build task with empty dispatch, blueprint,
     * helper, rally-point, and command lanes.
     */
    CFactoryBuildTask();

    /**
     * Initializes one dispatch-bound factory build task, linking blueprint,
     * rally point unit weak pointer, and originating command weak pointer.
     */
    CFactoryBuildTask(
      CCommandTask* dispatchTask,
      const RUnitBlueprint* blueprint,
      CUnitCommand* command,
      Unit* rallyPointUnit
    );

    ~CFactoryBuildTask() override;

    /**
     * Drives the factory build task state machine: spawns target unit,
     * links build focus, and advances helper work-progress.
     */
    int Execute() override;

    /**
     * Deserializes the factory-build task lanes in binary order: command-task base, dispatch pointer, blueprint
     * pointer, helper, rally unit, counters, and command weak lane.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Serializes the factory-build task lanes in binary order: command-task base, dispatch pointer, blueprint pointer,
     * helper, rally unit, counters, and command weak lane.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    /**
     * Allocates one `CFactoryBuildTask` and runs dispatch-bound construction.
     */
    [[nodiscard]] static CFactoryBuildTask*
    Create(CCommandTask* dispatchTask, const RUnitBlueprint* blueprint, CUnitCommand* command, Unit* rallyPointUnit);

    /**
     * Transfers pending build commands from factory to the newly built unit.
     */
    void InheritCommandsTo(Unit* builtUnit);

    /**
     * Transfers the factory's queued build commands to the newly built unit without the leading-Move suppression of
     * InheritCommandsTo (the no-transport-guard path).
     */
    void InheritQueuedCommandsTo(Entity* builtUnit);

  public:
    SCFA_PACKED_PLACE(CBuildTaskHelper mBuildHelper);  // 0x38  (0x44 bytes, ends at 0x7C)
    SCFA_PACKED_PLACE(std::int32_t mBuildCount);       // 0x84
    SCFA_PACKED_PLACE(bool mHasCommand);               // 0x88
    SCFA_PACKED_PLACE(std::uint8_t mPad89[3]);         // 0x89
    SCFA_PACKED_PLACE(WeakPtr<CUnitCommand> mCommand); // 0x8C  (0x08 bytes)
    IAiCommandDispatchImpl* mDispatch; // 0x30
    const RUnitBlueprint* mBlueprint;  // 0x34
    SCFA_RETAIL_PLACE(CBuildTaskHelper mBuildHelper); // 0x38  (0x44 bytes, ends at 0x7C)
    WeakPtr<Unit> mRallyPointUnit;     // 0x7C  (0x08 bytes)
    SCFA_RETAIL_PLACE(std::int32_t mBuildCount);       // 0x84
    SCFA_RETAIL_PLACE(bool mHasCommand);               // 0x88
    SCFA_RETAIL_PLACE(std::uint8_t mPad89[3]);         // 0x89
    SCFA_RETAIL_PLACE(WeakPtr<CUnitCommand> mCommand); // 0x8C  (0x08 bytes)
  };

  SCFA_LAYOUT_ASSERT(sizeof(CFactoryBuildTask) == 0x94, "CFactoryBuildTask size must be 0x94");
  SCFA_LAYOUT_ASSERT(
    offsetof(CFactoryBuildTask, mDispatch) == 0x30,
    "CFactoryBuildTask::mDispatch offset must be 0x30"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CFactoryBuildTask, mBlueprint) == 0x34,
    "CFactoryBuildTask::mBlueprint offset must be 0x34"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CFactoryBuildTask, mBuildHelper) == 0x38,
    "CFactoryBuildTask::mBuildHelper offset must be 0x38"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CFactoryBuildTask, mRallyPointUnit) == 0x7C,
    "CFactoryBuildTask::mRallyPointUnit offset must be 0x7C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CFactoryBuildTask, mBuildCount) == 0x84,
    "CFactoryBuildTask::mBuildCount offset must be 0x84"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CFactoryBuildTask, mHasCommand) == 0x88,
    "CFactoryBuildTask::mHasCommand offset must be 0x88"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CFactoryBuildTask, mCommand) == 0x8C, "CFactoryBuildTask::mCommand offset must be 0x8C");
} // namespace moho
