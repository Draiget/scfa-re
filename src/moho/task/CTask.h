// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "platform/FieldOrder.h"
#include <cstddef>
#include <cstdint>

#include "scfa/core/reflection/Reflection.h"
#include "scfa/core/utils/NonCopyable.h"
#include "moho/app/WinApp.h"
#include "moho/misc/InstanceCounter.h"
#include "platform/Platform.h"

namespace moho
{
  enum ETaskState
  {
    TASKSTATE_Preparing = 0x0,
    TASKSTATE_Waiting = 0x1,
    TASKSTATE_Starting = 0x2,
    TASKSTATE_Processing = 0x3,
    TASKSTATE_Complete = 0x4,
    TASKSTATE_5 = 0x5,
    TASKSTATE_6 = 0x6,
    TASKSTATE_7 = 0x7,
    TASKSTATE_8 = 0x8,
  };

  class CTaskThread;
  class CTaskStage;

  class MOHO_EMPTY_BASES CTask : public scfa::NonCopyable, public InstanceCounter<CTask>
  {
#if !defined(MOHO_ABI_MSVC8_COMPAT)
    // Preserve legacy base-subobject slot at +0x04 when empty-bases are collapsed.
    MOHO_EBO_PADDING_FIELD(1);
#endif

  public:
    /**
     * Saves this object's members. Inlined into
     * `scfa::SerSaveLoadHelper<CTask>::Serialize`.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    /**
     * Loads this object's members. Inlined into
     * `scfa::SerSaveLoadHelper<CTask>::Deserialize`.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    static scfa::RType* sType;
    [[nodiscard]] static scfa::RType* StaticGetClass();

    virtual ~CTask();

    virtual int Execute() = 0;

    CTask(CTaskThread* thread, bool owning);

    /**
     * Removes and optionally deletes all subtasks above `this` in the owning thread stack.
     */
    void TaskInterruptSubtasks();

    /**
     * Sets thread pending counter, unstages thread when needed, and optionally
     * interrupts subtasks recursively.
     */
    void TaskResume(bool recursiveInterrupt, int pendingFrames);

    /**
     * Allocates one `CTaskThread` on `stage` and pushes `dispatch` onto that thread's task stack, preserving the
     * previous top in `dispatch->mSubtask`.
     */
    static CTaskThread* CreateTaskThread(CTask* dispatch, CTaskStage* stage, bool own);

  public:
    SCFA_PACKED_PLACE(CTaskThread* mOwnerThread{nullptr}); // 0x0C
    SCFA_PACKED_PLACE(bool mAutoDelete{false});            // 0x14
    SCFA_PACKED_PLACE(std::uint8_t mAlignmentPad15[3]{});
    bool* mDestroyFlag{nullptr};        // 0x08
    SCFA_RETAIL_PLACE(CTaskThread* mOwnerThread{nullptr}); // 0x0C
    CTask* mSubtask{nullptr};           // 0x10 (task stack link)
    SCFA_RETAIL_PLACE(bool mAutoDelete{false}); // 0x14
    // 0x15..0x17: layout alignment bytes.
    SCFA_RETAIL_PLACE(std::uint8_t mAlignmentPad15[3]{});
  };

  SCFA_LAYOUT_ASSERT(sizeof(CTask) == 0x18, "size of CTask must be 0x18");
  SCFA_LAYOUT_ASSERT(offsetof(CTask, mDestroyFlag) == 0x08, "CTask::mDestroyFlag offset must be 0x08");
  SCFA_LAYOUT_ASSERT(offsetof(CTask, mOwnerThread) == 0x0C, "CTask::mOwnerThread offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(offsetof(CTask, mSubtask) == 0x10, "CTask::mSubtask offset must be 0x10");
  SCFA_LAYOUT_ASSERT(offsetof(CTask, mAutoDelete) == 0x14, "CTask::mAutoDelete offset must be 0x14");

  /**
   * Loads one `CTask` base lane through reflected type metadata.
   */
  void ReadCTaskBase(scfa::ReadArchive* archive, void* object, const scfa::RRef& ownerRef);

  /**
   * Saves one `CTask` base lane through reflected type metadata.
   */
  void WriteCTaskBase(scfa::WriteArchive* archive, const void* object, const scfa::RRef& ownerRef);

  class CTaskTypeInfo : public scfa::RType
  {
  public:
    ~CTaskTypeInfo() override;

    [[nodiscard]]
    const char* GetName() const override;

    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(CTaskTypeInfo) == 0x64, "CTaskTypeInfo size must be 0x64");

  template <class T>
  class MOHO_EMPTY_BASES CPushTask : public CTask
  {
  public:
    /**
     * constructor path shared by `CPushTask<T>` instantiations.
     */
    CPushTask();

    /**
     * The before-wait stage's task body: the owner's push phase, then stay scheduled. A class with both a push and a
     * pull task gets one `Execute` per task.
     */
    int Execute() override
    {
      static_cast<T*>(this)->PushTask();
      return 1;
    }

  private:
    int32_t padding0_;
  };
  // Sizes are asserted next to each owner (CMatchLobby.h, CLauncherLink.h):
  // `Execute` calls into the owner, so `CPushTask<void>` no longer compiles.

  template <class T>
  /**
   * Builds a `CTaskThread` on the before-wait stage and links this task as the
   * thread top, preserving existing subtask chaining.
   */
  CPushTask<T>::CPushTask()
    : CTask(new CTaskThread(&WIN_GetBeforeWaitStage()), false)
  {}

  template <class T>
  class MOHO_EMPTY_BASES CPullTask : public CTask
  {
  public:
    /**
     * constructor path shared by `CPullTask<T>` instantiations.
     */
    CPullTask();

    /**
     * The before-events stage's task body: the owner's pull phase, then stay
     * scheduled.
     */
    int Execute() override
    {
      static_cast<T*>(this)->PullTask();
      return 1;
    }
  };

  template <class T>
  /**
   * Builds a `CTaskThread` on the before-events stage and links this task as the
   * thread top, preserving existing subtask chaining.
   */
  CPullTask<T>::CPullTask()
    : CTask(new CTaskThread(&WIN_GetBeforeEventsStage()), false)
  {}

  /**
   * Materializes the startup `CTaskTypeInfo` descriptor.
   */
  void register_CTaskTypeInfo();
} // namespace moho
