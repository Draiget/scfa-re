// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "gpg/core/reflection/Reflection.h"
#include "moho/task/CCommandTask.h"
#include "moho/unit/tasks/CUnitUnloadUnitsTypeInfo.h"

#include <new>
#include <typeinfo>

#include "moho/unit/tasks/CUnitUnloadUnits.h"

#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{

  /**
   * Deletes one heap-owned `CUnitUnloadUnits` instance.
   */
  void DeleteCUnitUnloadUnitsOwned(
    void* const objectStorage
  )
  {
    delete static_cast<moho::CUnitUnloadUnits*>(objectStorage);
  }

  /**
   * Executes one in-place `CUnitUnloadUnits` destructor lane.
   */
  void DestroyCUnitUnloadUnitsInPlace(
    void* const objectStorage
  )
  {
    gpg::DestructInStorage<moho::CUnitUnloadUnits>(objectStorage);
  }
} // namespace

namespace moho
{
  /**
   * Registers `CCommandTask` as this type's reflected base at offset 0.
   */
  void CUnitUnloadUnitsTypeInfo::AddBase_CCommandTask(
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
   * Constructs/preregisters the startup `CUnitUnloadUnitsTypeInfo`
   * reflection lane.
   */
  gpg::RType* preregister_CUnitUnloadUnitsTypeInfo()
  {
    static CUnitUnloadUnitsTypeInfo sInstance;
    gpg::PreRegisterRType(typeid(CUnitUnloadUnits), &sInstance);
    return &sInstance;
  }

  const char* CUnitUnloadUnitsTypeInfo::GetName() const
  {
    return "CUnitUnloadUnits";
  }

  void CUnitUnloadUnitsTypeInfo::Init()
  {
    size_ = sizeof(CUnitUnloadUnits);
    (void)gpg::BindRTypeLifecycleCallbacks(
      this,
      &CUnitUnloadUnitsTypeInfo::NewRef,
      &CUnitUnloadUnitsTypeInfo::CtrRef,
      &DeleteCUnitUnloadUnitsOwned,
      &DestroyCUnitUnloadUnitsInPlace
    );
    gpg::RType::Init();
    AddBase_CCommandTask(this);
    Finish();
  }

  /**
   * Allocates one `CUnitUnloadUnits` and returns a typed reflection ref.
   */
  gpg::RRef CUnitUnloadUnitsTypeInfo::NewRef()
  {
    auto* const task = new (std::nothrow) CUnitUnloadUnits();
    gpg::RRef ref{};
    ref = gpg::MakeRRef<moho::CUnitUnloadUnits>(task);
    return ref;
  }

  /**
   * Constructs one `CUnitUnloadUnits` in caller-provided storage and returns a
   * typed reflection ref.
   */
  gpg::RRef CUnitUnloadUnitsTypeInfo::CtrRef(
    void* const objectStorage
  )
  {
    CUnitUnloadUnits* task = nullptr;
    if (objectStorage != nullptr) {
      task = new (objectStorage) CUnitUnloadUnits();
    }

    gpg::RRef ref{};
    ref = gpg::MakeRRef<moho::CUnitUnloadUnits>(task);
    return ref;
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  preregister_CUnitUnloadUnitsTypeInfo_b5308d,
  moho::preregister_CUnitUnloadUnitsTypeInfo
)
