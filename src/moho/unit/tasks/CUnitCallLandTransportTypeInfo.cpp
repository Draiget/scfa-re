// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/tasks/CUnitCallLandTransportTypeInfo.h"

#include <new>
#include <typeinfo>

#include "gpg/core/utils/Global.h"
#include "moho/task/CCommandTask.h"
#include "moho/unit/tasks/CUnitCallLandTransport.h"

#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using TypeInfo = moho::CUnitCallLandTransportTypeInfo;

  [[nodiscard]] TypeInfo& AcquireTypeInfo()
  {
    static TypeInfo sInstance;
    return sInstance;
  }
} // namespace

namespace moho
{
  CUnitCallLandTransportTypeInfo::CUnitCallLandTransportTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(CUnitCallLandTransport), this);
  }

  CUnitCallLandTransportTypeInfo::~CUnitCallLandTransportTypeInfo() = default;

  const char* CUnitCallLandTransportTypeInfo::GetName() const
  {
    return "CUnitCallLandTransport";
  }

  void CUnitCallLandTransportTypeInfo::Init()
  {
    size_ = sizeof(CUnitCallLandTransport);
    (void)gpg::BindRTypeLifecycleCallbacks(
      this,
      &CUnitCallLandTransportTypeInfo::NewRef,
      &CUnitCallLandTransportTypeInfo::CtrRef,
      &CUnitCallLandTransportTypeInfo::Delete,
      &CUnitCallLandTransportTypeInfo::Destruct
    );
    gpg::RType::Init();
    AddBase_CCommandTask(this);
    Finish();
  }

  void __stdcall CUnitCallLandTransportTypeInfo::AddBase_CCommandTask(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBaseViaSlot<CCommandTask>(typeInfo);
  }

  gpg::RRef CUnitCallLandTransportTypeInfo::NewRef()
  {
    auto* const task = new (std::nothrow) CUnitCallLandTransport();
    return gpg::RRef{task, gpg::LookupRType(typeid(CUnitCallLandTransport))};
  }

  gpg::RRef CUnitCallLandTransportTypeInfo::CtrRef(
    void* const objectStorage
  )
  {
    auto* const task = gpg::ConstructInStorage<CUnitCallLandTransport>(objectStorage);
    return gpg::RRef{task, gpg::LookupRType(typeid(CUnitCallLandTransport))};
  }

  void CUnitCallLandTransportTypeInfo::Delete(
    void* const objectStorage
  )
  {
    delete static_cast<CUnitCallLandTransport*>(objectStorage);
  }

  void CUnitCallLandTransportTypeInfo::Destruct(
    void* const objectStorage
  )
  {
    auto* const task = static_cast<CUnitCallLandTransport*>(objectStorage);
    if (!task) {
      return;
    }

    task->~CUnitCallLandTransport();
  }

  void register_CUnitCallLandTransportTypeInfo()
  {
    (void)AcquireTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CUnitCallLandTransportTypeInfo_1db318,
  moho::register_CUnitCallLandTransportTypeInfo
)
