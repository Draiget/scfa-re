// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "gpg/core/reflection/voidTypeInfo.h"

#include <typeinfo>
#include "gpg/core/reflection/StaticInitPhase.h"

using TypeInfo = voidTypeInfo;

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
      register_voidTypeInfoStartup();
    }
  };
  Bootstrap gBootstrap;
} // namespace

voidTypeInfo::voidTypeInfo()
  : gpg::RType()
{
  gpg::PreRegisterRType(typeid(void), this);
}

voidTypeInfo::~voidTypeInfo() = default;

const char* voidTypeInfo::GetName() const
{
  return "void";
}

void voidTypeInfo::Init()
{
  size_ = 0;
  gpg::RType::Init();
  Finish();
}

void register_voidTypeInfoStartup()
{
  (void)Acquire();
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_voidTypeInfoStartup_e05f0b,
  register_voidTypeInfoStartup
)
