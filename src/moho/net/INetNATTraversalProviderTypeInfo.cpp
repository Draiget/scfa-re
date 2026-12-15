// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/net/INetNATTraversalProviderTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/net/INetNATTraversalProvider.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  [[nodiscard]] moho::INetNATTraversalProviderTypeInfo& GetINetNATTraversalProviderTypeInfo() noexcept
  {
    static moho::INetNATTraversalProviderTypeInfo sInstance;
    return sInstance;
  }

} // namespace

namespace moho
{
  INetNATTraversalProviderTypeInfo::INetNATTraversalProviderTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(INetNATTraversalProvider), this);
  }

  INetNATTraversalProviderTypeInfo::~INetNATTraversalProviderTypeInfo() = default;

  const char* INetNATTraversalProviderTypeInfo::GetName() const
  {
    return "INetNATTraversalProvider";
  }

  void INetNATTraversalProviderTypeInfo::Init()
  {
    size_ = sizeof(INetNATTraversalProvider);
    gpg::RType::Init();
    Finish();
  }

  void register_INetNATTraversalProviderTypeInfo()
  {
    (void)GetINetNATTraversalProviderTypeInfo();
  }
} // namespace moho

namespace
{
  struct INetNATTraversalProviderTypeInfoBootstrap
  {
    INetNATTraversalProviderTypeInfoBootstrap()
    {
      moho::register_INetNATTraversalProviderTypeInfo();
    }
  };

  INetNATTraversalProviderTypeInfoBootstrap gINetNATTraversalProviderTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_INetNATTraversalProviderTypeInfo_7971d9,
  moho::register_INetNATTraversalProviderTypeInfo
)
