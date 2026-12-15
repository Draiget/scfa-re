// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "gpg/core/reflection/RObjectTypeInfo.h"

#include <typeinfo>
#include "gpg/core/reflection/StaticInitPhase.h"

using TypeInfo = gpg::RObjectTypeInfo;

namespace
{
  [[nodiscard]] TypeInfo& Acquire()
  {
    static TypeInfo sInstance;
    return sInstance;
  }

  struct Bootstrap
  {
    Bootstrap()
    {
      gpg::register_RObjectTypeInfoStartup();
    }
  };
  Bootstrap gBootstrap;
} // namespace

gpg::RObjectTypeInfo::RObjectTypeInfo()
  : gpg::RType()
{
  gpg::PreRegisterRType(typeid(gpg::RObject), this);
}

gpg::RObjectTypeInfo::~RObjectTypeInfo() = default;

const char* gpg::RObjectTypeInfo::GetName() const
{
  return "RObject";
}

void gpg::RObjectTypeInfo::Init()
{
  SCFA_LAYOUT_ASSERT(sizeof(gpg::RObject) == 4, "gpg::RObject is 4 bytes on x86");
  size_ = sizeof(gpg::RObject);
  gpg::RType::Init();
  Finish();
}

void gpg::register_RObjectTypeInfoStartup()
{
  (void)Acquire();
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_RObjectTypeInfoStartup_ff3b37,
  gpg::register_RObjectTypeInfoStartup
)
