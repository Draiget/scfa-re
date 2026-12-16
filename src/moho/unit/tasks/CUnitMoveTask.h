// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "moho/core/TypePool.h"
#include "platform/FieldOrder.h"
#include <cstddef>
#include <cstdint>

#include "moho/misc/Listener.h"
#include "moho/misc/WeakPtr.h"
#include "moho/path/SNavGoal.h"
#include "moho/task/CCommandTask.h"
#include "moho/unit/Broadcaster.h"
#include "moho/unit/ECommandEvent.h"

namespace scfa
{
  class ReadArchive;
  class RRef;
  class RType;
  class WriteArchive;
} // namespace scfa

namespace moho
{
  class CUnitCommand;
  enum class EUnitCommandType : std::int32_t;
  enum EAiNavigatorEvent : std::int32_t;
  enum EFormationdStatus : std::int32_t;
  struct SOCellPos;

  class CUnitMoveTask :
    public CCommandTask,
    public Listener<EAiNavigatorEvent>,
    public Listener<EFormationdStatus>,
    public Listener<ECommandEvent>
  {
  public:
    SCFA_TYPE_POOLED(
      CUnitMoveTask
    ) // Added in our engine implementation (sim_TypePools): its own dense pool

    static scfa::RType* sType;

    /**
     * Deserializes move-task runtime state (base command-task lane, dispatch
     * command pointer, move goal, command weak-link lane, and state flags).
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Serializes move-task runtime state (base command-task lane, dispatch
     * command pointer, move goal, command weak-link lane, and state flags).
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    /**
     * Initializes one detached move-task with self-linked listener nodes and
     * empty dispatch/goal/command lanes.
     */
    CUnitMoveTask();

    /**
     * Initializes move-task dispatch state, links navigator-listener lane, and
     * seeds one initial movement goal from command/target context.
     */
    CUnitMoveTask(
      CCommandTask* dispatchTask,
      const SNavGoal& moveGoal,
      std::uint8_t requiresTransportCategoryCheck,
      CUnitCommand* sourceCommand,
      std::uint8_t moveVariant
    );

    /**
     * Complete-object destructor. Detaches all three intrusive listener lanes (command-event, formation-status,
     * navigator), splices the ferry-transport weak link and the command weak reference out of their owner chains.
     */
    ~CUnitMoveTask() override;

    /**
     * Returns true when the unit is in a single-command lane suitable for
     * dynamic target-position move-goal derivation.
     */
    [[nodiscard]] bool ShouldUseCurrentCommandTargetPosition() const;

    /**
     * Issues a follow-up call-transport task once for the owning unit when ferry-assigned transport context is valid,
     * and unlinks the navigator listener lane before dispatching.
     */
    int Execute() override;

    /**
     * Applies navigator-event result transitions, clears instant-command lane,
     * and resumes owner-thread execution immediately.
     */
    void OnEvent(EAiNavigatorEvent event) override;

    /**
     * Intentional no-op; `CUnitMoveTask` does not react to formation-status
     * events (unlike sibling command tasks such as `CUnitPatrolTask`).
     */
    void OnEvent(EFormationdStatus event) override;

    /**
     * Rebuilds `mMoveGoal` from the bound command whenever this task is not itself a ferry-transport move variant
     * (`mMoveVariant == 0`), the unit still has a navigator, and the command weak reference still resolves.
     */
    void OnEvent(ECommandEvent event) override;

  public:
    SCFA_PACKED_PLACE(WeakPtr<CUnitCommand> mCommandRef); // 0x88
    CCommandTask* mDispatchTask;                  // 0x60
    SNavGoal mMoveGoal;                           // 0x64
    SCFA_RETAIL_PLACE(WeakPtr<CUnitCommand> mCommandRef); // 0x88
    std::uint8_t mNextCmdIsInstant;               // 0x90
    std::uint8_t mRequiresTransportCategoryCheck; // 0x91
    std::uint8_t mIsOccupying;                    // 0x92
    std::uint8_t mTransportDispatchIssued;        // 0x93
    std::uint8_t mMoveVariant;                    // 0x94
    std::uint8_t mHasPreparedDynamicGoal;         // 0x95
    std::uint8_t mPad_0096_0098[2];               // 0x96
  };

  SCFA_LAYOUT_ASSERT(sizeof(CUnitMoveTask) == 0x98, "CUnitMoveTask size must be 0x98");
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitMoveTask, mDispatchTask) == 0x60,
    "CUnitMoveTask::mDispatchTask offset must be 0x60"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CUnitMoveTask, mMoveGoal) == 0x64, "CUnitMoveTask::mMoveGoal offset must be 0x64");
  SCFA_LAYOUT_ASSERT(offsetof(CUnitMoveTask, mCommandRef) == 0x88, "CUnitMoveTask::mCommandRef offset must be 0x88");
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitMoveTask, mNextCmdIsInstant) == 0x90,
    "CUnitMoveTask::mNextCmdIsInstant offset must be 0x90"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitMoveTask, mRequiresTransportCategoryCheck) == 0x91,
    "CUnitMoveTask::mRequiresTransportCategoryCheck offset must be 0x91"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CUnitMoveTask, mIsOccupying) == 0x92, "CUnitMoveTask::mIsOccupying offset must be 0x92");
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitMoveTask, mTransportDispatchIssued) == 0x93,
    "CUnitMoveTask::mTransportDispatchIssued offset must be 0x93"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CUnitMoveTask, mMoveVariant) == 0x94, "CUnitMoveTask::mMoveVariant offset must be 0x94");
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitMoveTask, mHasPreparedDynamicGoal) == 0x95,
    "CUnitMoveTask::mHasPreparedDynamicGoal offset must be 0x95"
  );

  /**
   * Returns whether one unit command type is treated as an instant command lane
   * by move-task teardown/relink logic.
   */
  [[nodiscard]] bool CommandIsInstant(EUnitCommandType commandType) noexcept;

  /**
   * Sets one navigator goal for `dispatchTask->mUnit`, then allocates and
   * constructs one `CUnitMoveTask` when navigator state is available.
   */
  void NewMoveTask(
    const SNavGoal& goal,
    CCommandTask* dispatchTask,
    std::uint8_t requiresTransportCategoryCheck,
    CUnitCommand* sourceCommand,
    std::uint8_t moveVariant
  );

} // namespace moho

namespace scfa
{

} // namespace scfa
