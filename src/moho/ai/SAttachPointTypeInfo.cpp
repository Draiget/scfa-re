// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ai/SAttachPointTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/ai/CAiTransportImpl.h"
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  [[nodiscard]] SAttachPointTypeInfo* AcquireSAttachPointTypeInfo()
  {
    static SAttachPointTypeInfo sInstance;
    return &sInstance;
  }

  /**
   * Initializes the startup-owned `SAttachPointTypeInfo` instance and
   * preregisters RTTI for `SAttachPoint`.
   */
  [[nodiscard]] gpg::RType* preregister_SAttachPointTypeInfoStartup()
  {
    SAttachPointTypeInfo* const typeInfo = AcquireSAttachPointTypeInfo();
    gpg::PreRegisterRType(typeid(SAttachPoint), typeInfo);
    return typeInfo;
  }
} // namespace

SAttachPointTypeInfo::~SAttachPointTypeInfo() = default;

const char* SAttachPointTypeInfo::GetName() const
{
  return "SAttachPoint";
}

void SAttachPointTypeInfo::Init()
{
  size_ = sizeof(SAttachPoint);
  gpg::RType::Init();
  Finish();
}

/**
 * Registers `SAttachPoint` type-info.
 */
void moho::register_SAttachPointTypeInfo()
{
  (void)preregister_SAttachPointTypeInfoStartup();
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_SAttachPointTypeInfo_1ad790,
  moho::register_SAttachPointTypeInfo
)

GPG_PREREGISTER_INIT(
  preregister_SAttachPointTypeInfoStartup_1ad790,
  preregister_SAttachPointTypeInfoStartup
)
