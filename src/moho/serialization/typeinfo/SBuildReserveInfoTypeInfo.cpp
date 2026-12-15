// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/serialization/typeinfo/SBuildReserveInfoTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  bool gSBuildReserveInfoTypeInfoPreregistered = false;

  [[nodiscard]] moho::SBuildReserveInfoTypeInfo* AcquireSBuildReserveInfoTypeInfo()
  {
    static moho::SBuildReserveInfoTypeInfo sInstance;
    return &sInstance;
  }

  struct SBuildReserveInfoTypeInfoBootstrap
  {
    SBuildReserveInfoTypeInfoBootstrap()
    {
      (void)moho::register_SBuildReserveInfoTypeInfoStartup();
    }
  };

  [[maybe_unused]] SBuildReserveInfoTypeInfoBootstrap gSBuildReserveInfoTypeInfoBootstrap;
} // namespace

namespace moho
{
  SBuildReserveInfoTypeInfo::~SBuildReserveInfoTypeInfo() = default;

  const char* SBuildReserveInfoTypeInfo::GetName() const
  {
    return "SBuildReserveInfo";
  }

  void SBuildReserveInfoTypeInfo::Init()
  {
    size_ = sizeof(SBuildReserveInfo);
    gpg::RType::Init();
    Finish();
  }

  /**
   * Constructs startup-owned `SBuildReserveInfoTypeInfo` storage and preregisters RTTI.
   */
  gpg::RType* preregister_SBuildReserveInfoTypeInfo()
  {
    auto* const typeInfo = AcquireSBuildReserveInfoTypeInfo();
    if (!gSBuildReserveInfoTypeInfoPreregistered) {
      gpg::PreRegisterRType(typeid(SBuildReserveInfo), typeInfo);
      gSBuildReserveInfoTypeInfoPreregistered = true;
    }

    SBuildReserveInfo::sType = typeInfo;
    return typeInfo;
  }

  /**
   * Runs preregistration for `SBuildReserveInfoTypeInfo`.
   */
  void register_SBuildReserveInfoTypeInfoStartup()
  {
    (void)preregister_SBuildReserveInfoTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_SBuildReserveInfoTypeInfoStartup_191cb6,
  moho::register_SBuildReserveInfoTypeInfoStartup
)

GPG_PREREGISTER_INIT(
  preregister_SBuildReserveInfoTypeInfo_191cb6,
  moho::preregister_SBuildReserveInfoTypeInfo
)
