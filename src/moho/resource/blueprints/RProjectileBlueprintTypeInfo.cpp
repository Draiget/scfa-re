// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "RProjectileBlueprintTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "legacy/containers/String.h"
#include "moho/entity/REntityBlueprint.h"
#include "moho/resource/blueprints/RProjectileBlueprint.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using TypeInfo = moho::RProjectileBlueprintTypeInfo;

  [[nodiscard]] TypeInfo& AcquireRProjectileBlueprintTypeInfo()
  {
    static TypeInfo sInstance;
    return sInstance;
  }

  struct RProjectileBlueprintTypeInfoBootstrap
  {
    RProjectileBlueprintTypeInfoBootstrap()
    {
      (void)moho::register_RProjectileBlueprintTypeInfo();
    }
  };

  RProjectileBlueprintTypeInfoBootstrap gRProjectileBlueprintTypeInfoBootstrap;
} // namespace

namespace moho
{
  RProjectileBlueprintTypeInfo::RProjectileBlueprintTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(RProjectileBlueprint), this);
  }

  RProjectileBlueprintTypeInfo::~RProjectileBlueprintTypeInfo() = default;

  const char* RProjectileBlueprintTypeInfo::GetName() const
  {
    return "RProjectileBlueprint";
  }

  /**
   * Adds `REntityBlueprint` as the reflected base class lane.
   */
  void RProjectileBlueprintTypeInfo::AddBaseREntityBlueprint(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBase<moho::REntityBlueprint>(typeInfo);
  }

  /**
   * Registers projectile-blueprint field descriptors and descriptions.
   */
  void RProjectileBlueprintTypeInfo::AddFields(
    gpg::RType* const typeInfo
  )
  {
    typeInfo->AddField<fa::string>("DevStatus", offsetof(RProjectileBlueprint, DevStatus), 3, "Development Status");
    gpg::RField* const displayField =
      typeInfo->AddField<moho::RProjectileBlueprintDisplay>("Display", offsetof(RProjectileBlueprint, Display));
    displayField->mFlags = 3;
    displayField->mDesc = "Display information for the Projectile";

    gpg::RField* const economyField =
      typeInfo->AddField<moho::RProjectileBlueprintEconomy>("Economy", offsetof(RProjectileBlueprint, Economy));
    economyField->mFlags = 3;
    economyField->mDesc = "Economy information for the unit";

    gpg::RField* const physicsField =
      typeInfo->AddField<moho::RProjectileBlueprintPhysics>("Physics", offsetof(RProjectileBlueprint, Physics));
    physicsField->mFlags = 3;
    physicsField->mDesc = "Physics information for the Projectile";
  }

  /**
   * Sets `RProjectileBlueprint` size, registers `REntityBlueprint` base
   * metadata, and publishes projectile-blueprint fields.
   */
  void RProjectileBlueprintTypeInfo::Init()
  {
    size_ = sizeof(RProjectileBlueprint);
    AddBaseREntityBlueprint(this);
    gpg::RType::Init();
    AddFields(this);
    Finish();
  }

  void register_RProjectileBlueprintTypeInfo()
  {
    (void)AcquireRProjectileBlueprintTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_RProjectileBlueprintTypeInfo_ed1a04,
  moho::register_RProjectileBlueprintTypeInfo
)
