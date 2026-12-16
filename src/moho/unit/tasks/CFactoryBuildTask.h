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
    SCFA_PACKED_PLACE(CBuildTaskHelper mBuildHelper);
    SCFA_PACKED_PLACE(std::int32_t mBuildCount);
    SCFA_PACKED_PLACE(bool mHasCommand);
    SCFA_PACKED_PLACE(std::uint8_t mPad89[3]);
    SCFA_PACKED_PLACE(WeakPtr<CUnitCommand> mCommand);
    IAiCommandDispatchImpl* mDispatch;
    const RUnitBlueprint* mBlueprint;
    SCFA_RETAIL_PLACE(CBuildTaskHelper mBuildHelper);
    WeakPtr<Unit> mRallyPointUnit;
    SCFA_RETAIL_PLACE(std::int32_t mBuildCount);
    SCFA_RETAIL_PLACE(bool mHasCommand);
    SCFA_RETAIL_PLACE(std::uint8_t mPad89[3]);
    SCFA_RETAIL_PLACE(WeakPtr<CUnitCommand> mCommand);
  };
} // namespace moho
