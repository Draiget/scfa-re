// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "moho/core/TypePool.h"
#include "platform/FieldOrder.h"
#include <cstddef>
#include <cstdint>

#include "scfa/core/reflection/Reflection.h"
#include "moho/ai/CAiTarget.h"
#include "moho/task/CCommandTask.h"

namespace scfa
{
  class ReadArchive;
  class RRef;
  class RType;
  class WriteArchive;
} // namespace scfa

namespace moho
{
  class IAiCommandDispatchImpl;
  class UnitWeapon;

  class CUnitFireAtTask : public CCommandTask
  {
  public:
    SCFA_TYPE_POOLED(
      CUnitFireAtTask
    ) // Added in our engine implementation (sim_TypePools): its own dense pool

    /**
     * `CUnitFireAtTaskTypeInfo::NewRef` and its `CtrRef` sibling: dispatch lane and target cleared, target point -1,
     * not mobile, weapon and nuclear flag cleared.
     */
    CUnitFireAtTask();
    static scfa::RType* sType;

    /**
     * Clears the owner-unit busy bit, unlinks the embedded fire-target weak
     * lane, and then lets the inherited command-task teardown continue.
     */
    ~CUnitFireAtTask() override;

    /**
     * Allocates one fire-at task object and forwards constructor arguments into
     * in-place task construction.
     */
    [[nodiscard]] static CUnitFireAtTask*
    Create(IAiCommandDispatchImpl* dispatchTask, CAiTarget* target, std::int32_t isNuclear);

    /**
     * Initializes one fire-at task from dispatch context and picks the first
     * matching manual-fire weapon lane for the requested nuke/non-nuke mode.
     */
    CUnitFireAtTask(CCommandTask* dispatchTask, CAiTarget* target, std::int32_t isNuclear);

    /**
     * Manual-fire state machine. Moves the unit into the chosen weapon's firing band (backing off to 110% of the
     * minimum range when too close), loads a silo round if one is needed, fires once.
     */
    int Execute() override;

    /**
     * Loads fire-at-task state from an archive in binary lane order: 1. base `CCommandTask` subobject (by reflected
     * type). 2. `IAiCommandDispatchImpl* mDispatch` at +0x30, read as a tracked 3.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Writes fire-at-task state to an archive in the same binary lane order as `MemberDeserialize`: base `CCommandTask`
     * subobject, `mDispatch` (as an unowned tracked `CCommandTask*` pointer), `mTarget` (by reflected type).
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

  public:
    SCFA_PACKED_PLACE(CAiTarget mTarget);   // +0x34
    SCFA_PACKED_PLACE(UnitWeapon* mWeapon); // +0x54
    IAiCommandDispatchImpl* mDispatch; // +0x30
    SCFA_RETAIL_PLACE(CAiTarget mTarget);   // +0x34
    SCFA_RETAIL_PLACE(UnitWeapon* mWeapon); // +0x54
    std::int32_t mIsNuclear;           // +0x58
  };

  SCFA_LAYOUT_ASSERT(offsetof(CUnitFireAtTask, mDispatch) == 0x30, "CUnitFireAtTask::mDispatch offset must be 0x30");
  SCFA_LAYOUT_ASSERT(offsetof(CUnitFireAtTask, mTarget) == 0x34, "CUnitFireAtTask::mTarget offset must be 0x34");
  SCFA_LAYOUT_ASSERT(offsetof(CUnitFireAtTask, mWeapon) == 0x54, "CUnitFireAtTask::mWeapon offset must be 0x54");
  SCFA_LAYOUT_ASSERT(offsetof(CUnitFireAtTask, mIsNuclear) == 0x58, "CUnitFireAtTask::mIsNuclear offset must be 0x58");
  SCFA_LAYOUT_ASSERT(sizeof(CUnitFireAtTask) == 0x5C, "CUnitFireAtTask size must be 0x5C");

  /**
   * Confirmed via RTTI (`dumps/rtti_dump_all.hpp`) as a genuinely distinct,
   * single-inheritance derived class of `scfa::SerSaveLoadHelper<CUnitFireAtTask>`
   * (`HierarchyAttribs: 0x0`, `mdisp=0`) -- not a bare template instantiation.
   * Same two-adjacent-vtable shape already established for
   * `CUnitTeleportTaskSerializer` (see CUnitCallTeleport.h) and for this
   * codebase's other `SerSaveLoadHelper<T>` instantiations: the base
   * subobject's own vtable write is elided in the ctor below since it is
   * immediately overwritten by this derived level's.
   */
  class CUnitFireAtTaskSerializer final : public scfa::SerSaveLoadHelper<CUnitFireAtTask>
  {};

  /**
   * Forces this translation unit's global `CUnitFireAtTaskSerializer` instance
   * to link into the reflection bootstrap sequence.
   */
  void register_CUnitFireAtTaskSerializer();
} // namespace moho

namespace scfa
{

} // namespace scfa
