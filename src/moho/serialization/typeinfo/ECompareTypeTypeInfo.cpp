// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/serialization/typeinfo/ECompareTypeTypeInfo.h"

#include <utility>
#include <cstdlib>
#include <cstdint>
#include <new>
#include <typeinfo>
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  bool gECompareTypeTypeInfoPreregistered = false;

  [[nodiscard]] moho::ECompareTypeTypeInfo* AcquireECompareTypeTypeInfo()
  {
    static moho::ECompareTypeTypeInfo sInstance;
    return &sInstance;
  }

  struct ECompareTypeTypeInfoBootstrap
  {
    ECompareTypeTypeInfoBootstrap()
    {
      (void)moho::register_ECompareTypeTypeInfoStartup();
    }
  };

  [[maybe_unused]] ECompareTypeTypeInfoBootstrap gECompareTypeTypeInfoBootstrap;
} // namespace

namespace moho
{
  ECompareTypeTypeInfo::~ECompareTypeTypeInfo() = default;

  const char* ECompareTypeTypeInfo::GetName() const
  {
    return "ECompareType";
  }

  void ECompareTypeTypeInfo::Init()
  {
    size_ = sizeof(ECompareType);
    gpg::RType::Init();
    AddEnums();
    Finish();
  }

  void ECompareTypeTypeInfo::AddEnums()
  {
    mPrefix = "COMPARE_";
    AddEnum(StripPrefix("COMPARE_Closest"), std::to_underlying(COMPARE_Closest));
    AddEnum(StripPrefix("COMPARE_Furthest"), std::to_underlying(COMPARE_Furthest));
    AddEnum(StripPrefix("COMPARE_HighestValue"), std::to_underlying(COMPARE_HighestValue));
    AddEnum(StripPrefix("COMPARE_LeastDefended"), std::to_underlying(COMPARE_LeastDefended));
  }

  /**
   * Constructs startup-owned `ECompareTypeTypeInfo` storage and preregisters RTTI.
   */
  gpg::REnumType* preregister_ECompareTypeTypeInfo()
  {
    auto* const typeInfo = AcquireECompareTypeTypeInfo();
    if (!gECompareTypeTypeInfoPreregistered) {
      gpg::PreRegisterRType(typeid(ECompareType), typeInfo);
      gECompareTypeTypeInfoPreregistered = true;
    }

    return typeInfo;
  }

  /**
   * Runs preregistration for `ECompareTypeTypeInfo`.
   */
  void register_ECompareTypeTypeInfoStartup()
  {
    (void)preregister_ECompareTypeTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_ECompareTypeTypeInfoStartup_358c70,
  moho::register_ECompareTypeTypeInfoStartup
)

GPG_PREREGISTER_INIT(
  preregister_ECompareTypeTypeInfo_358c70,
  moho::preregister_ECompareTypeTypeInfo
)
