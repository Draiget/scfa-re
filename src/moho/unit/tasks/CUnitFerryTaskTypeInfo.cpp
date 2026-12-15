// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/tasks/CUnitFerryTaskTypeInfo.h"

#include <cstdint>
#include <new>
#include <typeinfo>

#include "moho/task/CCommandTask.h"
#include "moho/unit/tasks/CUnitFerryTask.h"

#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using TypeInfo = moho::CUnitFerryTaskTypeInfo;

  [[nodiscard]] TypeInfo& AcquireTypeInfo()
  {
    static TypeInfo sInstance;
    return sInstance;
  }

  [[nodiscard]] gpg::RRef MakeCUnitFerryTaskRef(
    moho::CUnitFerryTask* const object
  )
  {
    return gpg::RRef{object, gpg::RTypeOf<moho::CUnitFerryTask>()};
  }

  /**
   * Binds lifecycle callback lanes (`new/ctor/delete/destruct`) for one
   * `CUnitFerryTaskTypeInfo` descriptor.
   */
  gpg::RType* BindCUnitFerryTaskTypeLifecycleCallbacks(
    gpg::RType* const typeInfo
  ) noexcept
  {
    typeInfo->newRefFunc_ = &moho::CUnitFerryTaskTypeInfo::NewRef;
    typeInfo->ctorRefFunc_ = &moho::CUnitFerryTaskTypeInfo::CtrRef;
    typeInfo->deleteFunc_ = &moho::CUnitFerryTaskTypeInfo::Delete;
    typeInfo->dtrFunc_ = &moho::CUnitFerryTaskTypeInfo::Destruct;
    return typeInfo;
  }
} // namespace

namespace moho
{
  CUnitFerryTaskTypeInfo::CUnitFerryTaskTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(CUnitFerryTask), this);
  }

  CUnitFerryTaskTypeInfo::~CUnitFerryTaskTypeInfo() = default;

  const char* CUnitFerryTaskTypeInfo::GetName() const
  {
    return "CUnitFerryTask";
  }

  void CUnitFerryTaskTypeInfo::Init()
  {
    size_ = sizeof(CUnitFerryTask);
    (void)BindCUnitFerryTaskTypeLifecycleCallbacks(this);
    gpg::RType::Init();
    AddBase_CCommandTask(this);
    Finish();
  }

  void __stdcall CUnitFerryTaskTypeInfo::AddBase_CCommandTask(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBase<moho::CCommandTask>(typeInfo);
  }

  gpg::RRef CUnitFerryTaskTypeInfo::NewRef()
  {
    auto* const object = new (std::nothrow) CUnitFerryTask();
    return MakeCUnitFerryTaskRef(object);
  }

  gpg::RRef CUnitFerryTaskTypeInfo::CtrRef(
    void* const objectStorage
  )
  {
    auto* const object = gpg::ConstructInStorage<CUnitFerryTask>(objectStorage);
    return MakeCUnitFerryTaskRef(object);
  }

  void CUnitFerryTaskTypeInfo::Delete(
    void* const objectStorage
  )
  {
    delete static_cast<CUnitFerryTask*>(objectStorage);
  }

  void CUnitFerryTaskTypeInfo::Destruct(
    void* const objectStorage
  )
  {
    auto* const object = static_cast<CUnitFerryTask*>(objectStorage);
    if (!object) {
      return;
    }

    object->~CUnitFerryTask();
  }

  void register_CUnitFerryTaskTypeInfo()
  {
    (void)AcquireTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CUnitFerryTaskTypeInfo_71ac00,
  moho::register_CUnitFerryTaskTypeInfo
)
