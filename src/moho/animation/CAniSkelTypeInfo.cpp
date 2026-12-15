// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "CAniSkelTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/animation/CAniSkel.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  [[nodiscard]] moho::CAniSkelTypeInfo* AcquireCAniSkelTypeInfo()
  {
    static moho::CAniSkelTypeInfo sInstance;
    return &sInstance;
  }

  struct CAniSkelTypeInfoBootstrap
  {
    CAniSkelTypeInfoBootstrap()
    {
      moho::register_CAniSkelTypeInfo();
    }
  };

  CAniSkelTypeInfoBootstrap gCAniSkelTypeInfoBootstrap;
} // namespace

namespace moho
{
  CAniSkelTypeInfo::~CAniSkelTypeInfo() = default;

  const char* CAniSkelTypeInfo::GetName() const
  {
    return "CAniSkel";
  }

  /**
   * Initializes reflection metadata for `CAniSkel` (`sizeof = 0x2C`).
   */
  void CAniSkelTypeInfo::Init()
  {
    size_ = sizeof(CAniSkel);
    gpg::RType::Init();
    Finish();
  }

  gpg::RType* preregister_CAniSkelTypeInfo()
  {
    CAniSkelTypeInfo* const typeInfo = AcquireCAniSkelTypeInfo();
    gpg::PreRegisterRType(typeid(CAniSkel), typeInfo);
    return typeInfo;
  }

  void register_CAniSkelTypeInfo()
  {
    (void)preregister_CAniSkelTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  preregister_CAniSkelTypeInfo_9b39e1,
  moho::preregister_CAniSkelTypeInfo
)
