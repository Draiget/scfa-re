// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "platform/FieldOrder.h"
#include <cstddef>
#include <cstdint>

#include "CTask.h"
#include "scfa/core/reflection/Reflection.h"
#include "moho/ai/EAiResult.h"

namespace moho
{
  class Unit;
  class Sim;

  class MOHO_CLANG_EMPTY_BASE_LAYOUT CCommandTask : public CTask, public InstanceCounter<CCommandTask>
  {
  public:
    /**
     * Saves this object's members.
     */
    void MemberSerialize(scfa::WriteArchive* archive, int version, const scfa::RRef& ownerRef);

    /**
     * Loads this object's members.
     */
    void MemberDeserialize(scfa::ReadArchive* archive, int version, const scfa::RRef& ownerRef);

    /**
     * Base teardown only: `InstanceCounter<CCommandTask>`'s -1, then `CTask`.
     */
    ~CCommandTask() override;

    /**
     * Default body for the `CCommandTask` vtable slot. Concrete task subclasses (e.g. `CUnitMeleeAttackTargetTask`)
     * override this with real per-tick logic.
     */
    int Execute() override;

    /**
     * Initializes a detached command task with explicit unit/sim context.
     */
    CCommandTask(Unit* unit, Sim* sim);

    /**
     * Initializes a detached command task with null context.
     */
    CCommandTask();

    /**
     * Initializes one child command task from `parent` task context, inheriting
     * task-thread/unit/sim lanes and chaining dispatch-result storage.
     */
    explicit CCommandTask(CCommandTask* parent);

    /**
     * Returns the bound command-task unit lane pointer.
     */
    [[nodiscard]] Unit* GetUnit() const noexcept;

  public:
    static scfa::RType* sType;

    // 0x18: reserved/unknown dword (all observed constructors clear it to zero).
    SCFA_PACKED_PLACE(Unit* mUnit);
    SCFA_PACKED_PLACE(ETaskState mTaskState);
    std::uint32_t mReserved18;
    SCFA_RETAIL_PLACE(Unit* mUnit);
    Sim* mSim;
    SCFA_RETAIL_PLACE(ETaskState mTaskState);
    EAiResult* mDispatchResult;
    EAiResult mLinkResult;
  };

  class CCommandTaskTypeInfo : public scfa::RType
  {
  public:
    ~CCommandTaskTypeInfo() override;

    /**
     * Registers `CTask` as the primary base at offset 0.
     */
    static void AddBase_CTask(scfa::RType* typeInfo);

    [[nodiscard]]
    const char* GetName() const override;

    void Init() override;
  };

  // Six command tasks register their `Listener<ECommandEvent>` at +0x34, not
  // +0x30 where `CCommandTask` ends (CUnitCaptureTask, CUnitGuardTask,
  // CUnitMobileBuildTask, CUnitReclaimTask, CUnitRepairTask,
  // CUnitSacrificeTask). The compiler puts it there: `CCommandTask` ends with
  // an empty base (`InstanceCounter<CCommandTask>`, followed only by scalar
  // members) and `Listener`'s node starts with `boost::noncopyable`, and MSVC
  // pads between two such bases. `IAiCommandDispatchImpl` and
  // `CUnitScriptTask` put a vptr-led base there instead, with no gap.
} // namespace moho

namespace scfa
{
  /**
   * Builds one typed reflection reference for `moho::CCommandTask*`,
   * preserving dynamic-derived ownership and base-offset adjustment.
   */
  scfa::RRef* RRef_CCommandTask(scfa::RRef* outRef, moho::CCommandTask* value);
} // namespace scfa
