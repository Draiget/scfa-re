// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/tasks/CUnitAssistMoveTaskTypeInfo.h"

#include "moho/unit/tasks/CUnitAssistMoveTask.h"

#include <new>
#include <typeinfo>

#include "moho/task/CCommandTask.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using TypeInfo = moho::CUnitAssistMoveTaskTypeInfo;

  [[nodiscard]] TypeInfo& AcquireTypeInfo()
  {
    static TypeInfo sInstance;
    return sInstance;
  }

  [[nodiscard]] gpg::RRef MakeAssistMoveTaskRef(
    moho::CUnitAssistMoveTask* const task
  )
  {
    return gpg::RRef{task, gpg::RTypeOf<moho::CUnitAssistMoveTask>()};
  }
} // namespace

namespace moho
{
  /**
   * Preregisters `CUnitAssistMoveTask` RTTI into the reflection lookup table.
   */
  CUnitAssistMoveTaskTypeInfo::CUnitAssistMoveTaskTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(CUnitAssistMoveTask), this);
  }

  CUnitAssistMoveTaskTypeInfo::~CUnitAssistMoveTaskTypeInfo() = default;

  const char* CUnitAssistMoveTaskTypeInfo::GetName() const
  {
    return "CUnitAssistMoveTask";
  }

  /**
   * Sets the reflected size (0x68) and wires base/allocator callbacks.
   */
  void CUnitAssistMoveTaskTypeInfo::Init()
  {
    SCFA_LAYOUT_ASSERT(sizeof(moho::CUnitAssistMoveTask) == 0x68, "moho::CUnitAssistMoveTask is 0x68 bytes on x86");
    size_ = sizeof(moho::CUnitAssistMoveTask);
    (void)gpg::BindRTypeLifecycleCallbacks(
      this,
      &CUnitAssistMoveTaskTypeInfo::NewRef,
      &CUnitAssistMoveTaskTypeInfo::CtrRef,
      &CUnitAssistMoveTaskTypeInfo::Delete,
      &CUnitAssistMoveTaskTypeInfo::Destruct
    );
    gpg::RType::Init();
    AddBase_CCommandTask(this);
    Finish();
  }

  /**
   * Registers `CCommandTask` as reflection base for `CUnitAssistMoveTask`.
   */
  void CUnitAssistMoveTaskTypeInfo::AddBase_CCommandTask(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBase<moho::CCommandTask>(typeInfo);
  }

  /**
   * Allocates one `CUnitAssistMoveTask` and returns a typed reflection
   * reference to it.
   */
  gpg::RRef CUnitAssistMoveTaskTypeInfo::NewRef()
  {
    auto* const task = new (std::nothrow) CUnitAssistMoveTask();
    return MakeAssistMoveTaskRef(static_cast<CUnitAssistMoveTask*>(task));
  }

  /**
   * Placement-constructs one `CUnitAssistMoveTask` in caller storage and
   * returns a typed reflection reference to it.
   */
  gpg::RRef CUnitAssistMoveTaskTypeInfo::CtrRef(
    void* const objectStorage
  )
  {
    auto* const task = gpg::ConstructInStorage<CUnitAssistMoveTask>(objectStorage);
    return MakeAssistMoveTaskRef(static_cast<CUnitAssistMoveTask*>(task));
  }

  /**
   * Deletes one heap-owned `CUnitAssistMoveTask`.
   */
  void CUnitAssistMoveTaskTypeInfo::Delete(
    void* const objectStorage
  )
  {
    delete static_cast<CUnitAssistMoveTask*>(objectStorage);
  }

  /**
   * Runs in-place destructor for one `CUnitAssistMoveTask` without
   * deallocating storage.
   */
  void CUnitAssistMoveTaskTypeInfo::Destruct(
    void* const objectStorage
  )
  {
    gpg::DestructInStorage<CUnitAssistMoveTask>(objectStorage);
  }

  void register_CUnitAssistMoveTaskTypeInfo()
  {
    (void)AcquireTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CUnitAssistMoveTaskTypeInfo_aa59cd,
  moho::register_CUnitAssistMoveTaskTypeInfo
)
