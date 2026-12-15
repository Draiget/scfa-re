// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/tasks/CUnitReclaimTaskTypeInfo.h"

#include <new>
#include <typeinfo>

#include "moho/task/CCommandTask.h"
#include "moho/unit/tasks/CUnitReclaimTask.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  [[nodiscard]] moho::CUnitReclaimTaskTypeInfo* AcquireCUnitReclaimTaskTypeInfo()
  {
    static moho::CUnitReclaimTaskTypeInfo sInstance;
    gpg::PreRegisterRType(typeid(moho::CUnitReclaimTask), &sInstance);
    return &sInstance;
  }

  [[nodiscard]] gpg::RRef MakeCUnitReclaimTaskRef(
    moho::CUnitReclaimTask* const object
  )
  {
    gpg::RRef out{};
    out.mObj = object;
    out.mType = gpg::RTypeOf<moho::CUnitReclaimTask>();
    gpg::RRef_CUnitReclaimTask(&out, object);
    return out;
  }
} // namespace

namespace moho
{
  const char* CUnitReclaimTaskTypeInfo::GetName() const
  {
    return "CUnitReclaimTask";
  }

  /**
   * Sets reclaim-task reflected size/callback lanes, registers reflected base
   * slices, and finalizes type-info initialization.
   */
  void CUnitReclaimTaskTypeInfo::Init()
  {
    size_ = sizeof(CUnitReclaimTask);
    AssignAllLifecycleCallbacks(this);
    gpg::RType::Init();
    AddBase_CCommandTask(this);
    AddBase_Listener_ECommandEvent(this);
    Finish();
  }

  /**
   * Assigns all lifecycle callbacks (`NewRef`, `CtrRef`, delete, destruct)
   * to one reclaim-task type descriptor.
   */
  gpg::RType* CUnitReclaimTaskTypeInfo::AssignAllLifecycleCallbacks(
    gpg::RType* const typeInfo
  )
  {
    AssignCtorCallbacks(typeInfo);
    AssignDtorCallbacks(typeInfo);
    return typeInfo;
  }

  /**
   * Assigns constructor-lane callbacks (`NewRef`, `CtrRef`) to one reclaim-task
   * type descriptor.
   */
  gpg::RType* CUnitReclaimTaskTypeInfo::AssignCtorCallbacks(
    gpg::RType* const typeInfo
  )
  {
    typeInfo->newRefFunc_ = &CUnitReclaimTaskTypeInfo::NewRef;
    typeInfo->ctorRefFunc_ = &CUnitReclaimTaskTypeInfo::CtrRef;
    return typeInfo;
  }

  /**
   * Assigns destructor-lane callbacks (delete + in-place destruct) to one
   * reclaim-task type descriptor.
   */
  gpg::RType* CUnitReclaimTaskTypeInfo::AssignDtorCallbacks(
    gpg::RType* const typeInfo
  )
  {
    typeInfo->deleteFunc_ = &CUnitReclaimTaskTypeInfo::Delete;
    typeInfo->dtrFunc_ = &CUnitReclaimTaskTypeInfo::Destruct;
    return typeInfo;
  }

  void __stdcall CUnitReclaimTaskTypeInfo::AddBase_CCommandTask(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBase<moho::CCommandTask>(typeInfo);
  }

  void __stdcall CUnitReclaimTaskTypeInfo::AddBase_Listener_ECommandEvent(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBase<moho::Listener<moho::ECommandEvent>>(
      typeInfo, gpg::BaseSubobjectOffset<CUnitReclaimTask, Listener<ECommandEvent>>()
    );
  }

  gpg::RRef CUnitReclaimTaskTypeInfo::NewRef()
  {
    auto* const object = new (std::nothrow) moho::CUnitReclaimTask();
    return MakeCUnitReclaimTaskRef(static_cast<CUnitReclaimTask*>(object));
  }

  gpg::RRef CUnitReclaimTaskTypeInfo::CtrRef(
    void* const objectStorage
  )
  {
    auto* const object = gpg::ConstructInStorage<moho::CUnitReclaimTask>(objectStorage);

    return MakeCUnitReclaimTaskRef(static_cast<CUnitReclaimTask*>(object));
  }

  void CUnitReclaimTaskTypeInfo::Delete(
    void* const objectStorage
  )
  {
    delete static_cast<moho::CUnitReclaimTask*>(objectStorage);
  }

  void CUnitReclaimTaskTypeInfo::Destruct(
    void* const objectStorage
  )
  {
    auto* const object = static_cast<moho::CUnitReclaimTask*>(objectStorage);
    if (!object) {
      return;
    }

    object->~CUnitReclaimTask();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  AcquireCUnitReclaimTaskTypeInfo_13dd41,
  AcquireCUnitReclaimTaskTypeInfo
)
