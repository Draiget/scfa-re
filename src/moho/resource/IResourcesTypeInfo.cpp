// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/resource/IResourcesTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/resource/IResources.h"

#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  [[nodiscard]] moho::IResourcesTypeInfo& AcquireIResourcesTypeInfo()
  {
    static moho::IResourcesTypeInfo sInstance;
    return sInstance;
  }

  struct IResourcesTypeInfoStartup
  {
    IResourcesTypeInfoStartup()
    {
      moho::register_IResourcesTypeInfo();
    }
  };

  [[maybe_unused]] IResourcesTypeInfoStartup gIResourcesTypeInfoStartup;
} // namespace

namespace moho
{
  IResourcesTypeInfo::IResourcesTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(IResources), this);
  }

  IResourcesTypeInfo::~IResourcesTypeInfo() = default;

  const char* IResourcesTypeInfo::GetName() const
  {
    return "IResources";
  }

  void IResourcesTypeInfo::Init()
  {
    size_ = sizeof(IResources);
    gpg::RType::Init();
    Finish();
  }

  void register_IResourcesTypeInfo()
  {
    (void)AcquireIResourcesTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_IResourcesTypeInfo_80c926,
  moho::register_IResourcesTypeInfo
)
