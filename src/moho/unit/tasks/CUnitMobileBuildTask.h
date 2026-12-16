// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "moho/core/TypePool.h"
#include <cstddef>
#include <cstdint>

#include "scfa/core/containers/Rect2.h"
#include "moho/misc/Listener.h"
#include "moho/misc/WeakPtr.h"
#include "moho/task/CCommandTask.h"
#include "moho/unit/ECommandEvent.h"
#include "moho/unit/tasks/CBuildTaskHelper.h"
#include "moho/math/Quaternion.h"
#include "moho/math/Vector3.h"

namespace moho
{
  class CCommandTask;
  class CUnitCommand;
  class Entity;
  struct RUnitBlueprint;
  class Unit;

  /**
   * Runtime owner for mobile-build task command/listener lanes.
   *
   * The listener base sits at +0x34, four bytes past the end of `CCommandTask`;
   * `CCommandTask` carries the gap.
   */
  class CUnitMobileBuildTask : public CCommandTask, public Listener<ECommandEvent>
  {
  public:
    SCFA_TYPE_POOLED(
      CUnitMobileBuildTask
    ) // Added in our engine implementation (sim_TypePools): its own dense pool

    /**
     * Initializes detached mobile-build-task storage for reflection lanes: command/listener subobjects, build-helper
     * defaults, and build target placement/runtime weak-link state.
     */
    CUnitMobileBuildTask();

    /**
     * Initializes one dispatch-bound mobile-build task, binds command-listener lanes, resolves build placement from
     * footprint/cell coordinates, and primes runtime build-area/skirt caches.
     */
    CUnitMobileBuildTask(
      CCommandTask* dispatchTask,
      const RUnitBlueprint* blueprint,
      const moho::math::Vector3f& buildPosition,
      const moho::math::Quaternionf& buildOrientation,
      const moho::math::Vector3f& buildDirection
    );

    /**
     * Clears owner/build-unit state bits, commits dispatch result lane for
     * failed/interrupted completion, and tears down helper + weak-link lanes.
     */
    ~CUnitMobileBuildTask() override;

    /**
     * Allocates one mobile-build task object and forwards arguments into
     * dispatch-bound in-place construction.
     */
    [[nodiscard]] static CUnitMobileBuildTask* Create(
      CCommandTask* dispatchTask,
      const RUnitBlueprint* blueprint,
      const moho::math::Vector3f& buildPosition,
      const moho::math::Quaternionf& buildOrientation,
      const moho::math::Vector3f& buildDirection
    );

    // `CUnitMobileBuildTaskSerializer::Init`; see
    // `moho/unit/tasks/CUnitMobileBuildTaskSerializer.cpp`.
    static scfa::RType* sType;

    /**
     * Loads mobile-build-task state from an archive in binary lane order: the base `CCommandTask` sub-object and the
     * embedded `CBuildTaskHelper` by reflected type.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * MemberDeserialize` over the identical field set and order: the base sub-object and the build helper via reflected
     * `Write`; the command / blueprint pointer lanes via `RRef_*` + `WriteRawPointer(...
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    /**
     * Mobile engineer build-task state machine (Preparing/Waiting/Starting/ Processing/Complete): clears obstructing
     * props, moves the builder into range, faces the target, spawns/adopts the seed unit.
     */
    int Execute() override;

    /** Re-seats the build order after the owning command was edited. */
    void OnEvent(ECommandEvent event) override;

  private:
    /**
     * Sphere-queries units on the build site for a live, being-built unit of the
     * target blueprint coincident with the build position (the "seed").
     */
    [[nodiscard]] Unit* FindExistingSeedUnitOnSite() const;

    /**
     * Box-queries OBSTRUCTSBUILDING props over the footprint; on a RebuildBonus id match binds the pending-build entity
     * (returns null), else returns the nearest obstructing prop to reclaim.
     */
    [[nodiscard]] Entity* FindObstructingPropToReclaim();

  public:
    CBuildTaskHelper mBuildHelper;       // 0x40
    CUnitCommand* mCommand;              // 0x84
    const RUnitBlueprint* mBlueprint;    // 0x88
    moho::math::Vector3f mBuildPosition; // 0x8C
    moho::math::Quaternionf mBuildOrientation; // 0x98
    moho::math::Vector3f mBuildDirection;      // 0xA8
    std::int32_t mPlacementRetryCount;   // 0xB4
    WeakPtr<Unit> mBuildUnit;            // 0xB8
    WeakPtr<Entity> mPendingBuildEntity; // 0xC0
    scfa::Rect2i mBuildRect;             // 0xC8
    scfa::Rect2f mBuildSkirt;            // 0xD8
  };

  SCFA_LAYOUT_ASSERT(sizeof(CUnitMobileBuildTask) == 0xE8, "CUnitMobileBuildTask size must be 0xE8");
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitMobileBuildTask, mBuildHelper) == 0x40,
    "CUnitMobileBuildTask::mBuildHelper offset must be 0x40"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitMobileBuildTask, mCommand) == 0x84,
    "CUnitMobileBuildTask::mCommand offset must be 0x84"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitMobileBuildTask, mBlueprint) == 0x88,
    "CUnitMobileBuildTask::mBlueprint offset must be 0x88"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitMobileBuildTask, mBuildPosition) == 0x8C,
    "CUnitMobileBuildTask::mBuildPosition offset must be 0x8C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitMobileBuildTask, mBuildOrientation) == 0x98,
    "CUnitMobileBuildTask::mBuildOrientation offset must be 0x98"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitMobileBuildTask, mBuildDirection) == 0xA8,
    "CUnitMobileBuildTask::mBuildDirection offset must be 0xA8"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitMobileBuildTask, mPlacementRetryCount) == 0xB4,
    "CUnitMobileBuildTask::mPlacementRetryCount offset must be 0xB4"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitMobileBuildTask, mBuildUnit) == 0xB8,
    "CUnitMobileBuildTask::mBuildUnit offset must be 0xB8"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitMobileBuildTask, mPendingBuildEntity) == 0xC0,
    "CUnitMobileBuildTask::mPendingBuildEntity offset must be 0xC0"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitMobileBuildTask, mBuildRect) == 0xC8,
    "CUnitMobileBuildTask::mBuildRect offset must be 0xC8"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitMobileBuildTask, mBuildSkirt) == 0xD8,
    "CUnitMobileBuildTask::mBuildSkirt offset must be 0xD8"
  );
} // namespace moho
