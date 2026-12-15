// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/sim/CEconStorageTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/sim/CEconStorage.h"
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  [[nodiscard]] CEconStorageTypeInfo& Acquire()
  {
    static CEconStorageTypeInfo sInstance;
    return sInstance;
  }

  struct Bootstrap
  {
    Bootstrap()
    {
      moho::register_CEconStorageTypeInfoStartup();
    }
  };
  Bootstrap gBootstrap;
} // namespace

CEconStorageTypeInfo::CEconStorageTypeInfo()
  : gpg::RType()
{
  gpg::PreRegisterRType(typeid(CEconStorage), this);
}

CEconStorageTypeInfo::~CEconStorageTypeInfo() = default;

const char* CEconStorageTypeInfo::GetName() const
{
  return "CEconStorage";
}

void CEconStorageTypeInfo::Init()
{
  SCFA_LAYOUT_ASSERT(sizeof(moho::CEconStorage) == 0x0C, "moho::CEconStorage is 0x0C bytes on x86");
  size_ = sizeof(moho::CEconStorage);
  gpg::RType::Init();
  Finish();
}

void moho::register_CEconStorageTypeInfoStartup()
{
  (void)Acquire();
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CEconStorageTypeInfoStartup_e016aa,
  moho::register_CEconStorageTypeInfoStartup
)
