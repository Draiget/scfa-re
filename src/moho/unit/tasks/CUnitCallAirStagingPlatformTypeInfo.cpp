// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/tasks/CUnitCallAirStagingPlatformTypeInfo.h"

#include <new>
#include <typeinfo>

#include "gpg/core/utils/Global.h"
#include "moho/task/CCommandTask.h"
#include "moho/unit/tasks/CUnitCallAirStagingPlatform.h"

#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using TypeInfo = moho::CUnitCallAirStagingPlatformTypeInfo;

  [[nodiscard]] TypeInfo& AcquireTypeInfo()
  {
    static TypeInfo sInstance;
    return sInstance;
  }

  void InitializeAirStagingState(
    moho::CUnitCallAirStagingPlatform* const task
  )
  {
    task->mPlatform.ClearLinkState();
    task->mDone = false;
  }
} // namespace

namespace moho
{
  CUnitCallAirStagingPlatformTypeInfo::CUnitCallAirStagingPlatformTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(CUnitCallAirStagingPlatform), this);
  }

  CUnitCallAirStagingPlatformTypeInfo::~CUnitCallAirStagingPlatformTypeInfo() = default;

  const char* CUnitCallAirStagingPlatformTypeInfo::GetName() const
  {
    return "CUnitCallAirStagingPlatform";
  }

  void CUnitCallAirStagingPlatformTypeInfo::Init()
  {
    size_ = sizeof(CUnitCallAirStagingPlatform);
    (void)gpg::BindRTypeLifecycleCallbacks(
      this,
      &CUnitCallAirStagingPlatformTypeInfo::NewRef,
      &CUnitCallAirStagingPlatformTypeInfo::CtrRef,
      &CUnitCallAirStagingPlatformTypeInfo::Delete,
      &CUnitCallAirStagingPlatformTypeInfo::Destruct
    );
    gpg::RType::Init();
    AddBase_CCommandTask(this);
    Finish();
  }

  void __stdcall CUnitCallAirStagingPlatformTypeInfo::AddBase_CCommandTask(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBaseViaSlot<CCommandTask>(typeInfo);
  }

  gpg::RRef CUnitCallAirStagingPlatformTypeInfo::NewRef()
  {
    auto* const task = new (std::nothrow) CUnitCallAirStagingPlatform();
    if (task) {
      InitializeAirStagingState(task);
    }
    return gpg::RRef{task, gpg::LookupRType(typeid(CUnitCallAirStagingPlatform))};
  }

  gpg::RRef CUnitCallAirStagingPlatformTypeInfo::CtrRef(
    void* const objectStorage
  )
  {
    auto* const task = static_cast<CUnitCallAirStagingPlatform*>(objectStorage);
    if (task) {
      new (task) CUnitCallAirStagingPlatform();
      InitializeAirStagingState(task);
    }
    return gpg::RRef{task, gpg::LookupRType(typeid(CUnitCallAirStagingPlatform))};
  }

  void CUnitCallAirStagingPlatformTypeInfo::Delete(
    void* const objectStorage
  )
  {
    delete static_cast<CUnitCallAirStagingPlatform*>(objectStorage);
  }

  void CUnitCallAirStagingPlatformTypeInfo::Destruct(
    void* const objectStorage
  )
  {
    auto* const task = static_cast<CUnitCallAirStagingPlatform*>(objectStorage);
    if (!task) {
      return;
    }

    task->~CUnitCallAirStagingPlatform();
  }

  void register_CUnitCallAirStagingPlatformTypeInfo()
  {
    (void)AcquireTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CUnitCallAirStagingPlatformTypeInfo_3049ed,
  moho::register_CUnitCallAirStagingPlatformTypeInfo
)
