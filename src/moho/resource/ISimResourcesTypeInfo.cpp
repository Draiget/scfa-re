// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/resource/ISimResourcesTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/resource/ISimResources.h"
#include "moho/resource/ResourceReflectionHelpers.h"

#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  [[nodiscard]] moho::ISimResourcesTypeInfo& AcquireISimResourcesTypeInfo()
  {
    static moho::ISimResourcesTypeInfo sInstance;
    return sInstance;
  }

  struct ISimResourcesTypeInfoStartup
  {
    ISimResourcesTypeInfoStartup()
    {
      moho::register_ISimResourcesTypeInfo();
    }
  };

  [[maybe_unused]] ISimResourcesTypeInfoStartup gISimResourcesTypeInfoStartup;
} // namespace

namespace moho
{
  ISimResourcesTypeInfo::ISimResourcesTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(ISimResources), this);
  }

  ISimResourcesTypeInfo::~ISimResourcesTypeInfo() = default;

  const char* ISimResourcesTypeInfo::GetName() const
  {
    return "ISimResources";
  }

  void ISimResourcesTypeInfo::Init()
  {
    SCFA_LAYOUT_ASSERT(sizeof(moho::ISimResources) == 0x04, "moho::ISimResources is 0x04 bytes on x86");
    size_ = sizeof(moho::ISimResources);
    gpg::RType::Init();
    AddBase_IResources(this);
    Finish();
  }

  void ISimResourcesTypeInfo::AddBase_IResources(
    gpg::RType* const typeInfo
  )
  {
    moho::resource_reflection::AddBase(typeInfo, moho::resource_reflection::ResolveIResourcesType());
  }

  void register_ISimResourcesTypeInfo()
  {
    (void)AcquireISimResourcesTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_ISimResourcesTypeInfo_415ee2,
  moho::register_ISimResourcesTypeInfo
)
