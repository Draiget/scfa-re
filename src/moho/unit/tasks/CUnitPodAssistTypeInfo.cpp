// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/tasks/CUnitPodAssistTypeInfo.h"

#include <cstddef>
#include <memory>
#include <new>
#include <typeinfo>

#include "moho/task/CCommandTask.h"
#include "moho/unit/tasks/CUnitPodAssist.h"

#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using TypeInfo = moho::CUnitPodAssistTypeInfo;

  [[nodiscard]] TypeInfo& AcquireTypeInfo()
  {
    static TypeInfo sInstance;
    return sInstance;
  }

  [[nodiscard]] gpg::RRef MakeCUnitPodAssistRef(
    moho::CUnitPodAssist* const object
  )
  {
    return gpg::RRef{object, gpg::RTypeOf<moho::CUnitPodAssist>()};
  }
} // namespace

namespace moho
{
  CUnitPodAssistTypeInfo::CUnitPodAssistTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(moho::CUnitPodAssist), this);
  }

  CUnitPodAssistTypeInfo::~CUnitPodAssistTypeInfo() = default;

  const char* CUnitPodAssistTypeInfo::GetName() const
  {
    return "CUnitPodAssist";
  }

  void CUnitPodAssistTypeInfo::Init()
  {
    size_ = sizeof(moho::CUnitPodAssist);
    gpg::RType::Init();
    AddBase_CCommandTask(this);
    (void)gpg::BindRTypeLifecycleCallbacks(
      this,
      &CUnitPodAssistTypeInfo::NewRef,
      &CUnitPodAssistTypeInfo::CtrRef,
      &CUnitPodAssistTypeInfo::Delete,
      &CUnitPodAssistTypeInfo::Destruct
    );
    Finish();
  }

  void __stdcall CUnitPodAssistTypeInfo::AddBase_CCommandTask(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBase<moho::CCommandTask>(typeInfo);
  }

  gpg::RRef CUnitPodAssistTypeInfo::NewRef()
  {
    auto* const object = new (std::nothrow) moho::CUnitPodAssist();
    return MakeCUnitPodAssistRef(object);
  }

  gpg::RRef CUnitPodAssistTypeInfo::CtrRef(
    void* const objectStorage
  )
  {
    auto* const object = gpg::ConstructInStorage<moho::CUnitPodAssist>(objectStorage);

    return MakeCUnitPodAssistRef(object);
  }

  void CUnitPodAssistTypeInfo::Delete(
    void* const objectStorage
  )
  {
    delete static_cast<moho::CUnitPodAssist*>(objectStorage);
  }

  void CUnitPodAssistTypeInfo::Destruct(
    void* const objectStorage
  )
  {
    auto* const object = static_cast<moho::CUnitPodAssist*>(objectStorage);
    if (!object) {
      return;
    }

    std::destroy_at(object);
  }

  void register_CUnitPodAssistTypeInfo()
  {
    (void)AcquireTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CUnitPodAssistTypeInfo_77e443,
  moho::register_CUnitPodAssistTypeInfo
)
