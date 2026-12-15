// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/tasks/CUnitCarrierRetrieveTypeInfo.h"

#include <cstddef>
#include <cstdint>
#include <memory>
#include <new>
#include <typeinfo>

#include "moho/task/CCommandTask.h"
#include "moho/unit/tasks/CUnitCarrierRetrieve.h"

#include "gpg/core/reflection/Reflection.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using TypeInfo = moho::CUnitCarrierRetrieveTypeInfo;

  [[nodiscard]] TypeInfo& AcquireTypeInfo()
  {
    static TypeInfo sInstance;
    return sInstance;
  }

  [[nodiscard]] gpg::RRef MakeCUnitCarrierRetrieveRef(
    moho::CUnitCarrierRetrieve* const object
  )
  {
    gpg::RRef ref{};
    ref = gpg::MakeRRef<moho::CUnitCarrierRetrieve>(object);
    return ref;
  }
} // namespace

namespace moho
{
  CUnitCarrierRetrieveTypeInfo::CUnitCarrierRetrieveTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(moho::CUnitCarrierRetrieve), this);
  }

  CUnitCarrierRetrieveTypeInfo::~CUnitCarrierRetrieveTypeInfo() = default;

  const char* CUnitCarrierRetrieveTypeInfo::GetName() const
  {
    return "CUnitCarrierRetrieve";
  }

  void CUnitCarrierRetrieveTypeInfo::Init()
  {
    size_ = sizeof(moho::CUnitCarrierRetrieve);
    (void)gpg::BindRTypeLifecycleCallbacks(
      this,
      &CUnitCarrierRetrieveTypeInfo::NewRef,
      &CUnitCarrierRetrieveTypeInfo::CtrRef,
      &CUnitCarrierRetrieveTypeInfo::Delete,
      &CUnitCarrierRetrieveTypeInfo::Destruct
    );
    gpg::RType::Init();
    AddBase_CCommandTask(this);
    Finish();
  }

  void __stdcall CUnitCarrierRetrieveTypeInfo::AddBase_CCommandTask(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBase<moho::CCommandTask>(typeInfo);
  }

  gpg::RRef CUnitCarrierRetrieveTypeInfo::NewRef()
  {
    auto* const object = new (std::nothrow) moho::CUnitCarrierRetrieve();
    return MakeCUnitCarrierRetrieveRef(object);
  }

  /**
   * Placement-constructs one carrier-retrieve task runtime lane in caller
   * storage and returns typed reflection reference.
   */
  gpg::RRef CUnitCarrierRetrieveTypeInfo::CtrRef(
    void* const objectStorage
  )
  {
    auto* const object = gpg::ConstructInStorage<moho::CUnitCarrierRetrieve>(objectStorage);
    return MakeCUnitCarrierRetrieveRef(object);
  }

  void CUnitCarrierRetrieveTypeInfo::Delete(
    void* const objectStorage
  )
  {
    delete static_cast<moho::CUnitCarrierRetrieve*>(objectStorage);
  }

  void CUnitCarrierRetrieveTypeInfo::Destruct(
    void* const objectStorage
  )
  {
    auto* const object = static_cast<moho::CUnitCarrierRetrieve*>(objectStorage);
    if (!object) {
      return;
    }

    std::destroy_at(object);
  }

  void register_CUnitCarrierRetrieveTypeInfo()
  {
    (void)AcquireTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CUnitCarrierRetrieveTypeInfo_a01e2d,
  moho::register_CUnitCarrierRetrieveTypeInfo
)
