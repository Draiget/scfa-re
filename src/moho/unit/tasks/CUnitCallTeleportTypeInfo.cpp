// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/tasks/CUnitCallTeleportTypeInfo.h"

#include <new>
#include <typeinfo>

#include "gpg/core/utils/Global.h"
#include "moho/task/CCommandTask.h"
#include "moho/unit/tasks/CUnitCallTeleport.h"

#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using TypeInfo = moho::CUnitCallTeleportTypeInfo;

  [[nodiscard]] TypeInfo& AcquireTypeInfo()
  {
    static TypeInfo sInstance;
    return sInstance;
  }

  void InitializeTeleportState(
    moho::CUnitCallTeleport* const task
  )
  {
    task->mTargetTransportUnit.ClearLinkState();
    task->mCompletedSuccessfully = false;
    task->mIsOccupying = false;
  }
} // namespace

namespace moho
{
  CUnitCallTeleportTypeInfo::CUnitCallTeleportTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(CUnitCallTeleport), this);
  }

  CUnitCallTeleportTypeInfo::~CUnitCallTeleportTypeInfo() = default;

  const char* CUnitCallTeleportTypeInfo::GetName() const
  {
    return "CUnitCallTeleport";
  }

  void CUnitCallTeleportTypeInfo::Init()
  {
    size_ = sizeof(CUnitCallTeleport);
    (void)gpg::BindRTypeLifecycleCallbacks(
      this,
      &CUnitCallTeleportTypeInfo::NewRef,
      &CUnitCallTeleportTypeInfo::CtrRef,
      &CUnitCallTeleportTypeInfo::Delete,
      &CUnitCallTeleportTypeInfo::Destruct
    );
    gpg::RType::Init();
    AddBase_CCommandTask(this);
    Finish();
  }

  void __stdcall CUnitCallTeleportTypeInfo::AddBase_CCommandTask(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBaseViaSlot<CCommandTask>(typeInfo);
  }

  gpg::RRef CUnitCallTeleportTypeInfo::NewRef()
  {
    auto* const task = new (std::nothrow) CUnitCallTeleport();
    if (task) {
      InitializeTeleportState(task);
    }
    return gpg::RRef{task, gpg::LookupRType(typeid(CUnitCallTeleport))};
  }

  gpg::RRef CUnitCallTeleportTypeInfo::CtrRef(
    void* const objectStorage
  )
  {
    auto* const task = static_cast<CUnitCallTeleport*>(objectStorage);
    if (task) {
      new (task) CUnitCallTeleport();
      InitializeTeleportState(task);
    }
    return gpg::RRef{task, gpg::LookupRType(typeid(CUnitCallTeleport))};
  }

  void CUnitCallTeleportTypeInfo::Delete(
    void* const objectStorage
  )
  {
    delete static_cast<CUnitCallTeleport*>(objectStorage);
  }

  void CUnitCallTeleportTypeInfo::Destruct(
    void* const objectStorage
  )
  {
    auto* const task = static_cast<CUnitCallTeleport*>(objectStorage);
    if (!task) {
      return;
    }

    task->~CUnitCallTeleport();
  }

  void register_CUnitCallTeleportTypeInfo()
  {
    (void)AcquireTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CUnitCallTeleportTypeInfo_9cf7f9,
  moho::register_CUnitCallTeleportTypeInfo
)
