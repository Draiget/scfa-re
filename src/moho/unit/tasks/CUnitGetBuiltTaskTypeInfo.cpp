// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/tasks/CUnitGetBuiltTaskTypeInfo.h"

#include <new>
#include <typeinfo>

#include "moho/unit/tasks/CUnitGetBuiltTask.h"

#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using TypeInfo = moho::CUnitGetBuiltTaskTypeInfo;

  [[nodiscard]] TypeInfo& AcquireTypeInfo()
  {
    static TypeInfo sInstance;
    return sInstance;
  }

} // namespace

namespace moho
{
  /**
   * Preregisters `CUnitGetBuiltTask` RTTI into the reflection lookup table.
   */
  CUnitGetBuiltTaskTypeInfo::CUnitGetBuiltTaskTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(CUnitGetBuiltTask), this);
  }

  CUnitGetBuiltTaskTypeInfo::~CUnitGetBuiltTaskTypeInfo() = default;

  const char* CUnitGetBuiltTaskTypeInfo::GetName() const
  {
    return "CUnitGetBuiltTask";
  }

  /**
   * Sets the reflected size (0x30) and wires base/allocator callbacks.
   */
  void CUnitGetBuiltTaskTypeInfo::Init()
  {
    size_ = sizeof(CUnitGetBuiltTask);
    (void)gpg::BindRTypeLifecycleCallbacks(
      this,
      &CUnitGetBuiltTaskTypeInfo::NewRef,
      &CUnitGetBuiltTaskTypeInfo::CtrRef,
      &CUnitGetBuiltTaskTypeInfo::Delete,
      &CUnitGetBuiltTaskTypeInfo::Destruct
    );
    gpg::RType::Init();
    AddBase_CCommandTask(this);
    Finish();
  }

  /**
   * Registers `CCommandTask` as reflection base for `CUnitGetBuiltTask`.
   */
  void __stdcall CUnitGetBuiltTaskTypeInfo::AddBase_CCommandTask(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBase<moho::CCommandTask>(typeInfo);
  }

  /**
   * Allocates one `CUnitGetBuiltTask` and tags it with the reflected runtime
   * type descriptor.
   */
  gpg::RRef CUnitGetBuiltTaskTypeInfo::NewRef()
  {
    auto* const task = new (std::nothrow) CUnitGetBuiltTask();
    return gpg::RRef{task, gpg::RTypeOf<moho::CUnitGetBuiltTask>()};
  }

  /**
   * Constructs one `CUnitGetBuiltTask` in caller-provided storage and tags it
   * with the reflected runtime type descriptor.
   */
  gpg::RRef CUnitGetBuiltTaskTypeInfo::CtrRef(
    void* const objectStorage
  )
  {
    auto* const task = gpg::ConstructInStorage<CUnitGetBuiltTask>(objectStorage);
    return gpg::RRef{task, gpg::RTypeOf<moho::CUnitGetBuiltTask>()};
  }

  /**
   * Deletes a `CUnitGetBuiltTask` through its deleting-destructor path.
   */
  void CUnitGetBuiltTaskTypeInfo::Delete(
    void* const objectStorage
  )
  {
    delete static_cast<CUnitGetBuiltTask*>(objectStorage);
  }

  /**
   * Runs the non-deleting `CUnitGetBuiltTask` destructor body on placement
   * storage.
   */
  void CUnitGetBuiltTaskTypeInfo::Destruct(
    void* const objectStorage
  )
  {
    static_cast<CUnitGetBuiltTask*>(objectStorage)->~CUnitGetBuiltTask();
  }

  void register_CUnitGetBuiltTaskTypeInfo()
  {
    (void)AcquireTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CUnitGetBuiltTaskTypeInfo_9f28d3,
  moho::register_CUnitGetBuiltTaskTypeInfo
)
