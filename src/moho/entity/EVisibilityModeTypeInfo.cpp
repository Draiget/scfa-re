// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/entity/EVisibilityModeTypeInfo.h"

#include <cstdint>
#include <typeinfo>
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  bool gEVisibilityModeTypeInfoPreregistered = false;

  [[nodiscard]] moho::EVisibilityModeTypeInfo* AcquireEVisibilityModeTypeInfo()
  {
    static moho::EVisibilityModeTypeInfo sInstance;
    return &sInstance;
  }

  /**
   * Default-constructs the `gpg::SerHelperBase` base (which self-links this
   * helper onto the process-global pending-helper list) and binds the load/save
   * callback fields; `Init()` is dispatched later, from
   * `gpg::SerHelperBase::InitNewHelpers`.
   *
   * Previously modeled in this file as a hand-rolled
   * `{ void* mVtable; SerHelperBase* mHelperNext, mHelperPrev; ... }` POD plus
   * manual `InitializeSerializerNode`/`UnlinkSerializerNode` splicing and an
   * eager `register_EVisibilityModePrimitiveSerializer()` bootstrap call --
   * none of which the real binary does; `SerHelperBase`'s own ctor performs the
   * real self-registration onto the pending-helper list.
   *
   * A second -- a separate, still-unrecovered template family, not modeled
   * here.
   */
  gpg::PrimitiveSerHelper<moho::EVisibilityMode, int> gEVisibilityModePrimitiveSerializer;
} // namespace

namespace moho
{
  EVisibilityModeTypeInfo::~EVisibilityModeTypeInfo() = default;

  const char* EVisibilityModeTypeInfo::GetName() const
  {
    return "EVisibilityMode";
  }

  void EVisibilityModeTypeInfo::Init()
  {
    size_ = sizeof(EVisibilityMode);
    gpg::RType::Init();
    AddEnums();
    Finish();
  }

  void EVisibilityModeTypeInfo::AddEnums()
  {
    mPrefix = "VIZMODE_";
    AddEnum(StripPrefix("VIZMODE_Always"), VIZMODE_Always);
    AddEnum(StripPrefix("VIZMODE_Never"), VIZMODE_Never);
    AddEnum(StripPrefix("VIZMODE_Intel"), VIZMODE_Intel);
  }

  gpg::REnumType* preregister_EVisibilityModeTypeInfo()
  {
    auto* const typeInfo = AcquireEVisibilityModeTypeInfo();
    if (!gEVisibilityModeTypeInfoPreregistered) {
      gpg::PreRegisterRType(typeid(moho::EVisibilityMode), typeInfo);
      gEVisibilityModeTypeInfoPreregistered = true;
    }

    return typeInfo;
  }

  void register_EVisibilityModeTypeInfo()
  {
    (void)preregister_EVisibilityModeTypeInfo();
  }
} // namespace moho

namespace
{
  struct EVisibilityModeTypeInfoBootstrap
  {
    EVisibilityModeTypeInfoBootstrap()
    {
      (void)moho::register_EVisibilityModeTypeInfo();
    }
  };

  [[maybe_unused]] EVisibilityModeTypeInfoBootstrap gEVisibilityModeTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_EVisibilityModeTypeInfo_700154,
  moho::register_EVisibilityModeTypeInfo
)

GPG_PREREGISTER_INIT(
  preregister_EVisibilityModeTypeInfo_700154,
  moho::preregister_EVisibilityModeTypeInfo
)
