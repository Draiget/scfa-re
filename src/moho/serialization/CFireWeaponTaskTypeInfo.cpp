// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/serialization/CFireWeaponTaskTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "gpg/core/utils/Global.h"
#include "moho/task/CTask.h"
#include "moho/unit/tasks/CFireWeaponTask.h"

#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using TypeInfo = moho::CFireWeaponTaskTypeInfo;

  [[nodiscard]] TypeInfo& AcquireTypeInfo()
  {
    static TypeInfo sInstance;
    return sInstance;
  }
} // namespace

namespace moho
{
  CFireWeaponTaskTypeInfo::CFireWeaponTaskTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(CFireWeaponTask), this);
  }

  CFireWeaponTaskTypeInfo::~CFireWeaponTaskTypeInfo() = default;

  const char* CFireWeaponTaskTypeInfo::GetName() const
  {
    return "CFireWeaponTask";
  }

  void CFireWeaponTaskTypeInfo::Init()
  {
    size_ = sizeof(CFireWeaponTask);
    (void)gpg::BindRTypeLifecycleCallbacks(
      this,
      &CFireWeaponTaskTypeInfo::NewRef,
      &CFireWeaponTaskTypeInfo::CtrRef,
      &CFireWeaponTaskTypeInfo::Delete,
      &CFireWeaponTaskTypeInfo::Destruct
    );
    gpg::RType::Init();
    AddBase_CTask(this);
    Finish();
  }

  void __stdcall CFireWeaponTaskTypeInfo::AddBase_CTask(
    gpg::RType* const typeInfo
  )
  {
    gpg::RType* taskType = CTask::sType;
    if (!taskType) {
      taskType = gpg::LookupRType(typeid(CTask));
      CTask::sType = taskType;
    }

    GPG_ASSERT(taskType != nullptr);
    gpg::AddReflectedBaseType(typeInfo, taskType);
  }

  gpg::RRef CFireWeaponTaskTypeInfo::NewRef()
  {
    auto* const task = new (std::nothrow) CFireWeaponTask();
    return gpg::RRef{task, gpg::LookupRType(typeid(CFireWeaponTask))};
  }

  gpg::RRef CFireWeaponTaskTypeInfo::CtrRef(
    void* const objectStorage
  )
  {
    auto* const task = gpg::ConstructInStorage<CFireWeaponTask>(objectStorage);
    return gpg::RRef{task, gpg::LookupRType(typeid(CFireWeaponTask))};
  }

  void CFireWeaponTaskTypeInfo::Delete(
    void* const objectStorage
  )
  {
    delete static_cast<CFireWeaponTask*>(objectStorage);
  }

  void CFireWeaponTaskTypeInfo::Destruct(
    void* const objectStorage
  )
  {
    auto* const task = static_cast<CFireWeaponTask*>(objectStorage);
    if (!task) {
      return;
    }

    task->~CFireWeaponTask();
  }

  void register_CFireWeaponTaskTypeInfo()
  {
    (void)AcquireTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CFireWeaponTaskTypeInfo_cd5fe2,
  moho::register_CFireWeaponTaskTypeInfo
)
