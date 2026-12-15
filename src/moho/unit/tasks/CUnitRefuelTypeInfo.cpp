// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/tasks/CUnitRefuelTypeInfo.h"

#include <cstddef>
#include <cstdint>
#include <new>
#include <typeinfo>

#include "moho/task/CCommandTask.h"
#include "moho/unit/tasks/CUnitRefuel.h"

#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using TypeInfo = moho::CUnitRefuelTypeInfo;

  [[nodiscard]] TypeInfo& AcquireTypeInfo()
  {
    static TypeInfo sInstance;
    return sInstance;
  }

  [[nodiscard]] gpg::RRef MakeCUnitRefuelRef(
    moho::CUnitRefuel* const object
  )
  {
    return gpg::RRef{object, gpg::RTypeOf<moho::CUnitRefuel>()};
  }
} // namespace

namespace moho
{
  CUnitRefuelTypeInfo::CUnitRefuelTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(CUnitRefuel), this);
  }

  CUnitRefuelTypeInfo::~CUnitRefuelTypeInfo() = default;

  const char* CUnitRefuelTypeInfo::GetName() const
  {
    return "CUnitRefuel";
  }

  void CUnitRefuelTypeInfo::Init()
  {
    size_ = sizeof(CUnitRefuel);
    (void)gpg::BindRTypeLifecycleCallbacks(
      this,
      &CUnitRefuelTypeInfo::NewRef,
      &CUnitRefuelTypeInfo::CtrRef,
      &CUnitRefuelTypeInfo::Delete,
      &CUnitRefuelTypeInfo::Destruct
    );
    gpg::RType::Init();
    AddBase_CCommandTask(this);
    Finish();
  }

  void __stdcall CUnitRefuelTypeInfo::AddBase_CCommandTask(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBase<moho::CCommandTask>(typeInfo);
  }

  gpg::RRef CUnitRefuelTypeInfo::NewRef()
  {
    auto* const object = new (std::nothrow) CUnitRefuel();
    return MakeCUnitRefuelRef(object);
  }

  gpg::RRef CUnitRefuelTypeInfo::CtrRef(
    void* const objectStorage
  )
  {
    auto* const object = gpg::ConstructInStorage<CUnitRefuel>(objectStorage);

    return MakeCUnitRefuelRef(object);
  }

  void CUnitRefuelTypeInfo::Delete(
    void* const objectStorage
  )
  {
    delete static_cast<CUnitRefuel*>(objectStorage);
  }

  void CUnitRefuelTypeInfo::Destruct(
    void* const objectStorage
  )
  {
    auto* const object = static_cast<CUnitRefuel*>(objectStorage);
    if (!object) {
      return;
    }

    object->~CUnitRefuel();
  }

  void register_CUnitRefuelTypeInfo()
  {
    (void)AcquireTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CUnitRefuelTypeInfo_cb70ca,
  moho::register_CUnitRefuelTypeInfo
)
