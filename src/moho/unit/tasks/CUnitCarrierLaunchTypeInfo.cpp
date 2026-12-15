// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/task/CCommandTask.h"
#include "moho/unit/tasks/CUnitCarrierLaunchTypeInfo.h"

#include <new>
#include <typeinfo>

#include "moho/unit/tasks/CUnitCarrierLaunch.h"

#include "gpg/core/reflection/Reflection.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  /**
   * Deletes one heap-owned `CUnitCarrierLaunch` instance.
   */
  void DeleteCUnitCarrierLaunchOwned(
    void* const objectStorage
  )
  {
    delete static_cast<moho::CUnitCarrierLaunch*>(objectStorage);
  }

  /**
   * Executes one in-place `CUnitCarrierLaunch` destructor lane.
   */
  void DestroyCUnitCarrierLaunchInPlace(
    void* const objectStorage
  )
  {
    gpg::DestructInStorage<moho::CUnitCarrierLaunch>(objectStorage);
  }
} // namespace

namespace moho
{
  /**
   * Registers `CCommandTask` as this type's reflected base at offset 0.
   */
  void CUnitCarrierLaunchTypeInfo::AddBase_CCommandTask(
    gpg::RType* const typeInfo
  )
  {
    static gpg::RType* sType = nullptr;
    if (!sType) {
      sType = gpg::LookupRType(typeid(CCommandTask));
    }
    gpg::AddBaseIfPresent(typeInfo, sType, 0);
  }

  /**
   * Constructs/preregisters the startup `CUnitCarrierLaunchTypeInfo`
   * reflection lane.
   */
  gpg::RType* preregister_CUnitCarrierLaunchTypeInfo()
  {
    static CUnitCarrierLaunchTypeInfo sInstance;
    gpg::PreRegisterRType(typeid(CUnitCarrierLaunch), &sInstance);
    return &sInstance;
  }

  const char* CUnitCarrierLaunchTypeInfo::GetName() const
  {
    return "CUnitCarrierLaunch";
  }

  void CUnitCarrierLaunchTypeInfo::Init()
  {
    size_ = sizeof(CUnitCarrierLaunch);
    (void)gpg::BindRTypeLifecycleCallbacks(
      this,
      &CUnitCarrierLaunchTypeInfo::NewRef,
      &CUnitCarrierLaunchTypeInfo::CtrRef,
      &DeleteCUnitCarrierLaunchOwned,
      &DestroyCUnitCarrierLaunchInPlace
    );
    gpg::RType::Init();
    AddBase_CCommandTask(this);
    Finish();
  }

  /**
   * Allocates one `CUnitCarrierLaunch` and returns a typed reflection ref.
   */
  gpg::RRef CUnitCarrierLaunchTypeInfo::NewRef()
  {
    auto* const task = new (std::nothrow) CUnitCarrierLaunch();
    gpg::RRef ref{};
    ref = gpg::MakeRRef<moho::CUnitCarrierLaunch>(task);
    return ref;
  }

  /**
   * Placement-constructs one `CUnitCarrierLaunch` in caller storage and
   * returns a typed reflection ref.
   */
  gpg::RRef CUnitCarrierLaunchTypeInfo::CtrRef(
    void* const objectStorage
  )
  {
    auto* const task = gpg::ConstructInStorage<CUnitCarrierLaunch>(objectStorage);

    gpg::RRef ref{};
    ref = gpg::MakeRRef<moho::CUnitCarrierLaunch>(task);
    return ref;
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  preregister_CUnitCarrierLaunchTypeInfo_413aa3,
  moho::preregister_CUnitCarrierLaunchTypeInfo
)
