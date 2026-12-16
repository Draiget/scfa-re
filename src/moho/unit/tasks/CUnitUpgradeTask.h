// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "moho/core/TypePool.h"
#include "platform/FieldOrder.h"
#include <cstddef>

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
  struct RUnitBlueprint;

  class CUnitUpgradeTask : public CCommandTask
  {
  public:
    SCFA_TYPE_POOLED(
      CUnitUpgradeTask
    ) // Added in our engine implementation (sim_TypePools): its own dense pool

    /**
     * Deserializes upgrade-task runtime state (base command-task lane, target
     * blueprint pointer, build-helper lane, and upgraded-unit weak pointer).
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Serializes upgrade-task runtime state (base command-task lane, target
     * blueprint pointer, build-helper lane, and upgraded-unit weak pointer).
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    /**
     * Initializes detached upgrade-task storage with empty build-helper/focus
     * state for serializer/typeinfo constructor lanes.
     */
    CUnitUpgradeTask();

    /**
     * Initializes one dispatch-bound upgrade task and marks owner unit
     * upgrading/work-progress lanes.
     */
    CUnitUpgradeTask(CCommandTask* dispatchTask, const RUnitBlueprint* toBlueprint);

    /**
     * Stops upgrade build lanes, restores owner state bits, and commits
     * dispatch result codes for interrupt/complete paths.
     */
    ~CUnitUpgradeTask() override;

    /**
     * Runs the upgrade task state machine: spawns target unit, links build
     * focus, and advances helper work-progress.
     */
    [[nodiscard]] int TaskTick();

    int Execute() override;

    /**
     * Allocates one `CUnitUpgradeTask` and runs dispatch-bound construction.
     */
    [[nodiscard]] static CUnitUpgradeTask* Create(CCommandTask* dispatchTask, const RUnitBlueprint* toBlueprint);

  public:
    SCFA_PACKED_PLACE(CBuildTaskHelper mBuildHelper); // 0x34
    const RUnitBlueprint* mToBlueprint; // 0x30
    SCFA_RETAIL_PLACE(CBuildTaskHelper mBuildHelper); // 0x34
    WeakPtr<Unit> mUpgradedUnit;        // 0x78
  };

  SCFA_LAYOUT_ASSERT(sizeof(CUnitUpgradeTask) == 0x80, "CUnitUpgradeTask size must be 0x80");
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitUpgradeTask, mToBlueprint) == 0x30,
    "CUnitUpgradeTask::mToBlueprint offset must be 0x30"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitUpgradeTask, mBuildHelper) == 0x34,
    "CUnitUpgradeTask::mBuildHelper offset must be 0x34"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitUpgradeTask, mUpgradedUnit) == 0x78,
    "CUnitUpgradeTask::mUpgradedUnit offset must be 0x78"
  );
} // namespace moho
