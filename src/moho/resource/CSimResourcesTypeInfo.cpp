// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/resource/CSimResourcesTypeInfo.h"

#include <cstddef>
#include <cstdlib>
#include <new>
#include <typeinfo>

#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/WriteArchive.h"
#include "moho/resource/CSimResources.h"
#include "moho/resource/ResourceReflectionHelpers.h"

#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  [[nodiscard]] moho::CSimResourcesTypeInfo& AcquireCSimResourcesTypeInfo()
  {
    static moho::CSimResourcesTypeInfo sInstance;
    return sInstance;
  }

  /**
   * Writes one `gpg::RType` callback lane set for `CSimResources`
   * allocate/construct/delete/destruct behavior.
   */
  [[nodiscard]] moho::CSimResourcesTypeInfo* BindCSimResourcesTypeInfoCallbackLanes(
    moho::CSimResourcesTypeInfo* const typeInfo,
    const gpg::RType::new_ref_func_t newRefFunc,
    const gpg::RType::ctor_ref_func_t ctorRefFunc,
    const gpg::RType::delete_func_t deleteFunc,
    const gpg::RType::dtr_func_t dtrFunc
  ) noexcept
  {
    if (typeInfo == nullptr) {
      return nullptr;
    }

    (void)gpg::BindRTypeLifecycleCallbacks(typeInfo, newRefFunc, ctorRefFunc, deleteFunc, dtrFunc);
    return typeInfo;
  }

  [[nodiscard]] gpg::RRef MakeCSimResourcesRef(
    moho::CSimResources* const object
  )
  {
    gpg::RRef out{};
    out.mObj = object;
    out.mType = moho::resource_reflection::ResolveCSimResourcesType();
    return out;
  }

  struct CSimResourcesTypeInfoStartup
  {
    CSimResourcesTypeInfoStartup()
    {
      moho::register_CSimResourcesTypeInfo();
    }
  };

  [[maybe_unused]] CSimResourcesTypeInfoStartup gCSimResourcesTypeInfoStartup;
} // namespace

namespace moho
{
  CSimResourcesTypeInfo::CSimResourcesTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(CSimResources), this);
  }

  CSimResourcesTypeInfo::~CSimResourcesTypeInfo() = default;

  const char* CSimResourcesTypeInfo::GetName() const
  {
    return "CSimResources";
  }

  void CSimResourcesTypeInfo::Init()
  {
    size_ = sizeof(CSimResources);
    (void)BindCSimResourcesTypeInfoCallbackLanes(
      this,
      &CSimResourcesTypeInfo::NewRef,
      &CSimResourcesTypeInfo::CtrRef,
      &CSimResourcesTypeInfo::Delete,
      &CSimResourcesTypeInfo::Destruct
    );
    gpg::RType::Init();
    AddBase_ISimResources(this);
    Finish();
  }

  void CSimResourcesTypeInfo::AddBase_ISimResources(
    gpg::RType* const typeInfo
  )
  {
    resource_reflection::AddBase(typeInfo, resource_reflection::ResolveISimResourcesType());
  }

  gpg::RRef CSimResourcesTypeInfo::NewRef()
  {
    CSimResources* const object = CSimResources::Create();
    return MakeCSimResourcesRef(object);
  }

  gpg::RRef CSimResourcesTypeInfo::CtrRef(
    void* const objectPtr
  )
  {
    auto* const object = static_cast<CSimResources*>(objectPtr);
    if (object != nullptr) {
      new (object) CSimResources();
    }
    return MakeCSimResourcesRef(object);
  }

  void CSimResourcesTypeInfo::Delete(
    void* const objectPtr
  )
  {
    auto* const object = static_cast<CSimResources*>(objectPtr);
    if (object != nullptr) {
      delete object;
    }
  }

  void CSimResourcesTypeInfo::Destruct(
    void* const objectPtr
  )
  {
    auto* const object = static_cast<CSimResources*>(objectPtr);
    object->~CSimResources();
  }

  void register_CSimResourcesTypeInfo()
  {
    (void)AcquireCSimResourcesTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CSimResourcesTypeInfo_f091f7,
  moho::register_CSimResourcesTypeInfo
)
