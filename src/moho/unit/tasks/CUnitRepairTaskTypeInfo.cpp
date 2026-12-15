// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/tasks/CUnitRepairTaskTypeInfo.h"

#include "moho/unit/tasks/CUnitRepairTask.h"

#include <new>
#include <typeinfo>

#include "gpg/core/reflection/Reflection.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using TypeInfo = moho::CUnitRepairTaskTypeInfo;

  [[nodiscard]] TypeInfo& AcquireTypeInfo()
  {
    static TypeInfo sInstance;
    return sInstance;
  }

} // namespace

namespace moho
{
  /**
   * Preregisters `CUnitRepairTask` RTTI into the reflection lookup table.
   */
  CUnitRepairTaskTypeInfo::CUnitRepairTaskTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(CUnitRepairTask), this);
  }

  CUnitRepairTaskTypeInfo::~CUnitRepairTaskTypeInfo() = default;

  const char* CUnitRepairTaskTypeInfo::GetName() const
  {
    return "CUnitRepairTask";
  }

  /**
   * Sets the reflected size (0x9C) and wires base / allocator callbacks.
   */
  void CUnitRepairTaskTypeInfo::Init()
  {
    SCFA_LAYOUT_ASSERT(sizeof(moho::CUnitRepairTask) == 0x9C, "moho::CUnitRepairTask is 0x9C bytes on x86");
    size_ = sizeof(moho::CUnitRepairTask);
    (void)gpg::BindRTypeLifecycleCallbacks(
      this,
      &CUnitRepairTaskTypeInfo::NewRef,
      &CUnitRepairTaskTypeInfo::CtrRef,
      &CUnitRepairTaskTypeInfo::Delete,
      &CUnitRepairTaskTypeInfo::Destruct
    );
    gpg::RType::Init();
    AddBase_CCommandTask(this);
    AddBase_Listener_ECommandEvent(this);
    Finish();
  }

  /**
   * Registers `CCommandTask` as the primary reflection base at offset 0.
   */
  void __stdcall CUnitRepairTaskTypeInfo::AddBase_CCommandTask(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBase<moho::CCommandTask>(typeInfo);
  }

  /**
   * Registers `Listener<ECommandEvent>` as the secondary reflection base at
   * offset `0x34`.
   */
  void __stdcall CUnitRepairTaskTypeInfo::AddBase_Listener_ECommandEvent(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBase<moho::Listener<moho::ECommandEvent>>(
      typeInfo, gpg::BaseSubobjectOffset<CUnitRepairTask, Listener<ECommandEvent>>()
    );
  }

  /**
   * Allocates one repair-task reflection object and returns its typed
   * reflection reference.
   */
  gpg::RRef CUnitRepairTaskTypeInfo::NewRef()
  {
    auto* const task = new (std::nothrow) CUnitRepairTask();

    gpg::RRef ref{};
    ref = gpg::MakeRRef<moho::CUnitRepairTask>(task);
    return ref;
  }

  /**
   * Placement-constructs one repair-task reflection object in caller-provided
   * storage and returns its typed reflection reference.
   */
  gpg::RRef CUnitRepairTaskTypeInfo::CtrRef(
    void* const objectStorage
  )
  {
    auto* const task = gpg::ConstructInStorage<CUnitRepairTask>(objectStorage);

    gpg::RRef ref{};
    ref = gpg::MakeRRef<moho::CUnitRepairTask>(task);
    return ref;
  }

  /**
   * Deletes one heap-owned repair-task reflection object through the deleting
   * destructor lane.
   */
  void CUnitRepairTaskTypeInfo::Delete(
    void* const objectStorage
  )
  {
    delete static_cast<CUnitRepairTask*>(objectStorage);
  }

  /**
   * Runs the non-deleting destructor lane for one repair-task reflection
   * object.
   */
  void CUnitRepairTaskTypeInfo::Destruct(
    void* const objectStorage
  )
  {
    auto* const task = static_cast<CUnitRepairTask*>(objectStorage);
    if (!task) {
      return;
    }

    task->~CUnitRepairTask();
  }

  /**
   * Constructs the global type-info owner.
   */
  void register_CUnitRepairTaskTypeInfo()
  {
    (void)AcquireTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CUnitRepairTaskTypeInfo_348fbb,
  moho::register_CUnitRepairTaskTypeInfo
)
