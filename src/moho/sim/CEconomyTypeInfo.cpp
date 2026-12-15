// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/sim/CEconomyTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/sim/CEconomy.h"
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  [[nodiscard]] CEconomyTypeInfo& AcquireCEconomyTypeInfo()
  {
    static CEconomyTypeInfo sInstance;
    return sInstance;
  }

  struct CEconomyTypeInfoBootstrap
  {
    CEconomyTypeInfoBootstrap()
    {
      moho::register_CEconomyTypeInfoStartup();
    }
  };
  CEconomyTypeInfoBootstrap gCEconomyTypeInfoBootstrap;
} // namespace

CEconomyTypeInfo::CEconomyTypeInfo()
  : gpg::RType()
{
  gpg::PreRegisterRType(typeid(CEconomy), this);
}

CEconomyTypeInfo::~CEconomyTypeInfo() = default;

const char* CEconomyTypeInfo::GetName() const
{
  return "CEconomy";
}

void CEconomyTypeInfo::Init()
{
  SCFA_LAYOUT_ASSERT(sizeof(moho::CEconomy) == 0x60, "moho::CEconomy is 0x60 bytes on x86");
  size_ = sizeof(moho::CEconomy);
  gpg::RType::Init();
  Finish();
}

void moho::register_CEconomyTypeInfoStartup()
{
  (void)AcquireCEconomyTypeInfo();
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CEconomyTypeInfoStartup_e9f26e,
  moho::register_CEconomyTypeInfoStartup
)
