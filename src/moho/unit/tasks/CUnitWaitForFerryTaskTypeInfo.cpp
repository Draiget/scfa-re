// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/tasks/CUnitWaitForFerryTaskTypeInfo.h"

#include <cstddef>
#include <cstdint>
#include <memory>
#include <new>
#include <typeinfo>

#include "moho/task/CCommandTask.h"
#include "moho/unit/tasks/CUnitWaitForFerryTask.h"

#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using TypeInfo = moho::CUnitWaitForFerryTaskTypeInfo;

  [[nodiscard]] TypeInfo& AcquireTypeInfo()
  {
    static TypeInfo sInstance;
    return sInstance;
  }

  [[nodiscard]] gpg::RRef MakeCUnitWaitForFerryTaskRef(
    moho::CUnitWaitForFerryTask* const object
  )
  {
    return gpg::RRef{object, gpg::RTypeOf<moho::CUnitWaitForFerryTask>()};
  }
} // namespace

namespace moho
{
  CUnitWaitForFerryTaskTypeInfo::CUnitWaitForFerryTaskTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(moho::CUnitWaitForFerryTask), this);
  }

  CUnitWaitForFerryTaskTypeInfo::~CUnitWaitForFerryTaskTypeInfo() = default;

  const char* CUnitWaitForFerryTaskTypeInfo::GetName() const
  {
    return "CUnitWaitForFerryTask";
  }

  void CUnitWaitForFerryTaskTypeInfo::Init()
  {
    size_ = sizeof(moho::CUnitWaitForFerryTask);
    (void)gpg::BindRTypeLifecycleCallbacks(
      this,
      &CUnitWaitForFerryTaskTypeInfo::NewRef,
      &CUnitWaitForFerryTaskTypeInfo::CtrRef,
      &CUnitWaitForFerryTaskTypeInfo::Delete,
      &CUnitWaitForFerryTaskTypeInfo::Destruct
    );
    gpg::RType::Init();
    AddBase_CCommandTask(this);
    Finish();
  }

  void __stdcall CUnitWaitForFerryTaskTypeInfo::AddBase_CCommandTask(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBase<moho::CCommandTask>(typeInfo);
  }

  gpg::RRef CUnitWaitForFerryTaskTypeInfo::NewRef()
  {
    auto* const object = new (std::nothrow) moho::CUnitWaitForFerryTask();
    return MakeCUnitWaitForFerryTaskRef(object);
  }

  /**
   * Placement-constructs one wait-for-ferry task runtime lane in caller
   * storage and returns typed reflection reference.
   */
  gpg::RRef CUnitWaitForFerryTaskTypeInfo::CtrRef(
    void* const objectStorage
  )
  {
    auto* const object = gpg::ConstructInStorage<moho::CUnitWaitForFerryTask>(objectStorage);
    return MakeCUnitWaitForFerryTaskRef(object);
  }

  void CUnitWaitForFerryTaskTypeInfo::Delete(
    void* const objectStorage
  )
  {
    delete static_cast<moho::CUnitWaitForFerryTask*>(objectStorage);
  }

  void CUnitWaitForFerryTaskTypeInfo::Destruct(
    void* const objectStorage
  )
  {
    auto* const object = static_cast<moho::CUnitWaitForFerryTask*>(objectStorage);
    if (!object) {
      return;
    }

    std::destroy_at(object);
  }

  void register_CUnitWaitForFerryTaskTypeInfo()
  {
    (void)AcquireTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CUnitWaitForFerryTaskTypeInfo_a0b296,
  moho::register_CUnitWaitForFerryTaskTypeInfo
)
