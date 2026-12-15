// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/tasks/CUnitMobileBuildTaskTypeInfo.h"

#include <new>
#include <typeinfo>

#include "moho/misc/Listener.h"
#include "moho/task/CCommandTask.h"
#include "moho/unit/ECommandEvent.h"
#include "moho/unit/tasks/CUnitMobileBuildTask.h"

#include "gpg/core/reflection/Reflection.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using TypeInfo = moho::CUnitMobileBuildTaskTypeInfo;

  [[nodiscard]] TypeInfo& AcquireTypeInfo()
  {
    static TypeInfo sInstance;
    return sInstance;
  }

} // namespace

namespace moho
{
  /**
   * Preregisters `CUnitMobileBuildTask` RTTI into the reflection lookup table.
   */
  CUnitMobileBuildTaskTypeInfo::CUnitMobileBuildTaskTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(CUnitMobileBuildTask), this);
  }

  CUnitMobileBuildTaskTypeInfo::~CUnitMobileBuildTaskTypeInfo() = default;

  const char* CUnitMobileBuildTaskTypeInfo::GetName() const
  {
    return "CUnitMobileBuildTask";
  }

  /**
   * Sets the reflected size (0xE8) and wires base/allocator callbacks.
   */
  void CUnitMobileBuildTaskTypeInfo::Init()
  {
    SCFA_LAYOUT_ASSERT(sizeof(moho::CUnitMobileBuildTask) == 0xE8, "moho::CUnitMobileBuildTask is 0xE8 bytes on x86");
    size_ = sizeof(moho::CUnitMobileBuildTask);
    (void)gpg::BindRTypeLifecycleCallbacks(
      this,
      &CUnitMobileBuildTaskTypeInfo::NewRef,
      &CUnitMobileBuildTaskTypeInfo::CtrRef,
      &CUnitMobileBuildTaskTypeInfo::Delete,
      &CUnitMobileBuildTaskTypeInfo::Destruct
    );
    gpg::RType::Init();
    AddBase_CCommandTask(this);
    AddBase_Listener_ECommandEvent(this);
    Finish();
  }

  /**
   * Registers `CCommandTask` as the primary reflection base.
   */
  void __stdcall CUnitMobileBuildTaskTypeInfo::AddBase_CCommandTask(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBase<moho::CCommandTask>(typeInfo);
  }

  /**
   * Registers `Listener<ECommandEvent>` as the secondary reflection base at
   * offset `0x34`.
   */
  void __stdcall CUnitMobileBuildTaskTypeInfo::AddBase_Listener_ECommandEvent(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBase<moho::Listener<moho::ECommandEvent>>(
      typeInfo, gpg::BaseSubobjectOffset<CUnitMobileBuildTask, Listener<ECommandEvent>>()
    );
  }

  /**
   * Allocates one `CUnitMobileBuildTask` and returns its typed reflection
   * reference.
   */
  gpg::RRef CUnitMobileBuildTaskTypeInfo::NewRef()
  {
    auto* const task = new (std::nothrow) CUnitMobileBuildTask();
    gpg::RRef ref{};
    ref = gpg::MakeRRef<moho::CUnitMobileBuildTask>(task);
    return ref;
  }

  /**
   * Constructs one `CUnitMobileBuildTask` in caller-provided storage and
   * returns its typed reflection reference.
   */
  gpg::RRef CUnitMobileBuildTaskTypeInfo::CtrRef(
    void* const objectStorage
  )
  {
    auto* const task = gpg::ConstructInStorage<CUnitMobileBuildTask>(objectStorage);
    gpg::RRef ref{};
    ref = gpg::MakeRRef<moho::CUnitMobileBuildTask>(task);
    return ref;
  }

  /**
   * Deletes one heap-owned `CUnitMobileBuildTask`.
   */
  void CUnitMobileBuildTaskTypeInfo::Delete(
    void* const objectStorage
  )
  {
    delete static_cast<CUnitMobileBuildTask*>(objectStorage);
  }

  /**
   * Runs the non-deleting `CUnitMobileBuildTask` destructor body on placement
   * storage.
   */
  void CUnitMobileBuildTaskTypeInfo::Destruct(
    void* const objectStorage
  )
  {
    static_cast<CUnitMobileBuildTask*>(objectStorage)->~CUnitMobileBuildTask();
  }

  void register_CUnitMobileBuildTaskTypeInfo()
  {
    (void)AcquireTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CUnitMobileBuildTaskTypeInfo_bffe0b,
  moho::register_CUnitMobileBuildTaskTypeInfo
)
