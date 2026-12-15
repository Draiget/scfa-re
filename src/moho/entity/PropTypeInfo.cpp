// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/entity/PropTypeInfo.h"

#include <typeinfo>

#include "moho/entity/Entity.h"
#include "moho/entity/Prop.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace moho
{
  SPropPriorityInfoTypeInfo::SPropPriorityInfoTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(SPropPriorityInfo), this);
  }

  SPropPriorityInfoTypeInfo::~SPropPriorityInfoTypeInfo() = default;

  const char* SPropPriorityInfoTypeInfo::GetName() const
  {
    return "SPropPriorityInfo";
  }

  void SPropPriorityInfoTypeInfo::Init()
  {
    size_ = sizeof(SPropPriorityInfo);
    gpg::RType::Init();
    Finish();
  }

  PropTypeInfo::PropTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(Prop), this);
  }

  PropTypeInfo::~PropTypeInfo() = default;

  const char* PropTypeInfo::GetName() const
  {
    return "Prop";
  }

  void PropTypeInfo::Init()
  {
    size_ = sizeof(Prop);
    AddBase_Entity(this);
    gpg::RType::Init();
    Version(1);
    Finish();
  }

  void PropTypeInfo::AddBase_Entity(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBase<Entity>(typeInfo);
  }

  void register_SPropPriorityInfoTypeInfo()
  {
    static SPropPriorityInfoTypeInfo sInstance;
    (void)sInstance;
  }

  void register_PropTypeInfo()
  {
    static PropTypeInfo sInstance;
    (void)sInstance;
  }
} // namespace moho

namespace
{
  struct PropTypeInfoBootstrap
  {
    PropTypeInfoBootstrap()
    {
      moho::register_SPropPriorityInfoTypeInfo();
      moho::register_PropTypeInfo();
    }
  };

  PropTypeInfoBootstrap gPropTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_SPropPriorityInfoTypeInfo_e6e11f,
  moho::register_SPropPriorityInfoTypeInfo
)
GPG_PREREGISTER_INIT(
  register_PropTypeInfo_e6e11f,
  moho::register_PropTypeInfo
)
