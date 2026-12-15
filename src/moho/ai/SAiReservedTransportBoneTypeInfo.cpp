// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ai/SAiReservedTransportBoneTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/ai/SAiReservedTransportBone.h"
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

gpg::RType* SAiReservedTransportBone::sType = nullptr;

namespace
{
  [[nodiscard]] SAiReservedTransportBoneTypeInfo* AcquireSAiReservedTransportBoneTypeInfo()
  {
    static SAiReservedTransportBoneTypeInfo sInstance;
    return &sInstance;
  }

  /**
   * Initializes the startup-owned `SAiReservedTransportBoneTypeInfo` instance
   * and preregisters RTTI for `SAiReservedTransportBone`.
   */
  [[nodiscard]] gpg::RType* preregister_SAiReservedTransportBoneTypeInfoStartup()
  {
    SAiReservedTransportBoneTypeInfo* const typeInfo = AcquireSAiReservedTransportBoneTypeInfo();
    gpg::PreRegisterRType(typeid(SAiReservedTransportBone), typeInfo);
    return typeInfo;
  }
} // namespace

SAiReservedTransportBoneTypeInfo::~SAiReservedTransportBoneTypeInfo() = default;

const char* SAiReservedTransportBoneTypeInfo::GetName() const
{
  return "SAiReservedTransportBone";
}

void SAiReservedTransportBoneTypeInfo::Init()
{
  size_ = sizeof(SAiReservedTransportBone);
  gpg::RType::Init();
  Finish();
}

/**
 * Registers `SAiReservedTransportBone` type-info.
 */
void moho::register_SAiReservedTransportBoneTypeInfo()
{
  (void)preregister_SAiReservedTransportBoneTypeInfoStartup();
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_SAiReservedTransportBoneTypeInfo_147354,
  moho::register_SAiReservedTransportBoneTypeInfo
)

GPG_PREREGISTER_INIT(
  preregister_SAiReservedTransportBoneTypeInfoStartup_147354,
  preregister_SAiReservedTransportBoneTypeInfoStartup
)
