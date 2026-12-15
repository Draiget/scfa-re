// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/net/CDiscoveryServiceTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/net/CDiscoveryService.h"
#include "moho/script/CScriptObject.h"

#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  /**
   * Registers `CScriptObject` as one reflected `CDiscoveryService` base lane
   * at offset `+0x00`.
   */
  void AddCScriptObjectBaseToCDiscoveryServiceType(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBase<CScriptObject>(typeInfo);
  }

  [[nodiscard]] CDiscoveryServiceTypeInfo& Acquire()
  {
    static CDiscoveryServiceTypeInfo sInstance;
    return sInstance;
  }

  struct Bootstrap
  {
    Bootstrap()
    {
      moho::register_CDiscoveryServiceTypeInfoStartup();
    }
  };
  Bootstrap gBootstrap;
} // namespace

CDiscoveryServiceTypeInfo::CDiscoveryServiceTypeInfo()
  : gpg::RType()
{
  gpg::PreRegisterRType(typeid(CDiscoveryService), this);
}

CDiscoveryServiceTypeInfo::~CDiscoveryServiceTypeInfo() = default;

const char* CDiscoveryServiceTypeInfo::GetName() const
{
  return "CDiscoveryService";
}

void CDiscoveryServiceTypeInfo::Init()
{
  SCFA_LAYOUT_ASSERT(sizeof(moho::CDiscoveryService) == 0x90, "moho::CDiscoveryService is 0x90 bytes on x86");
  size_ = sizeof(moho::CDiscoveryService);
  AddCScriptObjectBaseToCDiscoveryServiceType(this);
  gpg::RType::Init();
  Finish();
}

void moho::register_CDiscoveryServiceTypeInfoStartup()
{
  (void)Acquire();
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CDiscoveryServiceTypeInfoStartup_4bf64c,
  moho::register_CDiscoveryServiceTypeInfoStartup
)
