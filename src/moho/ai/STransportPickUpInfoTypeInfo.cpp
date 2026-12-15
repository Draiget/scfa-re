// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ai/STransportPickUpInfoTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/ai/CAiTransportImpl.h"

#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  [[nodiscard]] STransportPickUpInfoTypeInfo* AcquireSTransportPickUpInfoTypeInfo()
  {
    static STransportPickUpInfoTypeInfo sInstance;
    return &sInstance;
  }

} // namespace

/**
 * Preregisters `STransportPickUpInfo` RTTI so lookup resolves to this type
 * helper.
 */
STransportPickUpInfoTypeInfo::STransportPickUpInfoTypeInfo()
  : gpg::RType()
{
  gpg::PreRegisterRType(typeid(STransportPickUpInfo), this);
}

STransportPickUpInfoTypeInfo::~STransportPickUpInfoTypeInfo() = default;

const char* STransportPickUpInfoTypeInfo::GetName() const
{
  return "STransportPickUpInfo";
}

void STransportPickUpInfoTypeInfo::Init()
{
  size_ = sizeof(STransportPickUpInfo);
  gpg::RType::Init();
  Finish();
}

/**
 * Registers `STransportPickUpInfo` type-info and installs process-exit
 * cleanup.
 */
void moho::register_STransportPickUpInfoTypeInfo()
{
  (void)AcquireSTransportPickUpInfoTypeInfo();
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_STransportPickUpInfoTypeInfo_d15a1d,
  moho::register_STransportPickUpInfoTypeInfo
)
