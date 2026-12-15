// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/tasks/CUnitCallTransportTypeInfo.h"

#include <new>
#include <typeinfo>

#include "gpg/core/utils/Global.h"
#include "moho/task/CCommandTask.h"
#include "moho/unit/tasks/CUnitCallTransport.h"

#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using TypeInfo = moho::CUnitCallTransportTypeInfo;

  [[nodiscard]] TypeInfo& AcquireTypeInfo()
  {
    static TypeInfo sInstance;
    return sInstance;
  }
} // namespace

namespace moho
{
  CUnitCallTransportTypeInfo::CUnitCallTransportTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(CUnitCallTransport), this);
  }

  CUnitCallTransportTypeInfo::~CUnitCallTransportTypeInfo() = default;

  const char* CUnitCallTransportTypeInfo::GetName() const
  {
    return "CUnitCallTransport";
  }

  void CUnitCallTransportTypeInfo::Init()
  {
    size_ = sizeof(CUnitCallTransport);
    (void)gpg::BindRTypeLifecycleCallbacks(
      this,
      &CUnitCallTransportTypeInfo::NewRef,
      &CUnitCallTransportTypeInfo::CtrRef,
      &CUnitCallTransportTypeInfo::Delete,
      &CUnitCallTransportTypeInfo::Destruct
    );
    gpg::RType::Init();
    AddBase_CCommandTask(this);
    Finish();
  }

  void __stdcall CUnitCallTransportTypeInfo::AddBase_CCommandTask(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBaseViaSlot<CCommandTask>(typeInfo);
  }

  gpg::RRef CUnitCallTransportTypeInfo::NewRef()
  {
    auto* const task = new (std::nothrow) CUnitCallTransport();
    return gpg::RRef{task, gpg::LookupRType(typeid(CUnitCallTransport))};
  }

  gpg::RRef CUnitCallTransportTypeInfo::CtrRef(
    void* const objectStorage
  )
  {
    auto* const task = gpg::ConstructInStorage<CUnitCallTransport>(objectStorage);
    return gpg::RRef{task, gpg::LookupRType(typeid(CUnitCallTransport))};
  }

  void CUnitCallTransportTypeInfo::Delete(
    void* const objectStorage
  )
  {
    delete static_cast<CUnitCallTransport*>(objectStorage);
  }

  void CUnitCallTransportTypeInfo::Destruct(
    void* const objectStorage
  )
  {
    auto* const task = static_cast<CUnitCallTransport*>(objectStorage);
    if (!task) {
      return;
    }

    task->~CUnitCallTransport();
  }

  void register_CUnitCallTransportTypeInfo()
  {
    (void)AcquireTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CUnitCallTransportTypeInfo_a90248,
  moho::register_CUnitCallTransportTypeInfo
)
