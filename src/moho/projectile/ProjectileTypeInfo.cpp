// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/projectile/ProjectileTypeInfo.h"

#include <typeinfo>

#include "moho/entity/Entity.h"
#include "moho/projectile/Projectile.h"

#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  /**
   * Publishes `Damage` and `DamageRadius` float reflection lanes for one
   * projectile type descriptor.
   */
  gpg::RField* AddProjectileDamageFloatFields(
    gpg::RType* const typeInfo
  )
  {
    gpg::RField* const damageField = typeInfo->AddField<float>("Damage", offsetof(moho::Projectile, mDamage));
    damageField->mFlags = 1;
    damageField->mDesc = "Damage per hit (configured by weapon)";

    gpg::RField* const damageRadiusField =
      typeInfo->AddField<float>("DamageRadius", offsetof(moho::Projectile, mDamageRadius));
    damageRadiusField->mFlags = 1;
    damageRadiusField->mDesc = "Radius to inflict damage within (configured by weapon)";
    return damageRadiusField;
  }
} // namespace

namespace moho
{
  ProjectileTypeInfo::ProjectileTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(Projectile), this);
  }

  /**
   * Clears reflected base/field vector lanes for one `ProjectileTypeInfo`
   * instance while preserving outer storage ownership.
   */
  void DestroyProjectileTypeInfoBody(
    ProjectileTypeInfo* const typeInfo
  ) noexcept
  {
    gpg::ClearTypeLists(typeInfo);
  }

  ProjectileTypeInfo::~ProjectileTypeInfo()
  {
    DestroyProjectileTypeInfoBody(this);
  }

  const char* ProjectileTypeInfo::GetName() const
  {
    return "Projectile";
  }

  void ProjectileTypeInfo::Init()
  {
    size_ = sizeof(Projectile);
    AddBase_Entity(this);
    gpg::RType::Init();
    (void)AddProjectileDamageFloatFields(this);

    Finish();
  }

  void ProjectileTypeInfo::AddBase_Entity(
    gpg::RType* const typeInfo
  )
  {
    static gpg::RType* sEntityType = nullptr;
    if (!sEntityType) {
      sEntityType = gpg::LookupRType(typeid(::moho::Entity));
    }
    gpg::RType* const baseType = sEntityType;

    gpg::AddReflectedBaseType(typeInfo, baseType);
  }

  void register_ProjectileTypeInfo()
  {
    static ProjectileTypeInfo sInstance;
    (void)sInstance;
  }
} // namespace moho

namespace
{
  struct ProjectileTypeInfoBootstrap
  {
    ProjectileTypeInfoBootstrap()
    {
      moho::register_ProjectileTypeInfo();
    }
  };

  ProjectileTypeInfoBootstrap gProjectileTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_ProjectileTypeInfo_71e28d,
  moho::register_ProjectileTypeInfo
)
