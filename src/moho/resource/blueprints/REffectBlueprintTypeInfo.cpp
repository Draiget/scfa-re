// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "REffectBlueprintTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/resource/blueprints/REffectBlueprint.h"
#include "moho/resource/RResId.h"

#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using TypeInfo = moho::REffectBlueprintTypeInfo;

  [[nodiscard]] TypeInfo& AcquireREffectBlueprintTypeInfo()
  {
    static TypeInfo sInstance;
    return sInstance;
  }

  struct REffectBlueprintTypeInfoBootstrap
  {
    REffectBlueprintTypeInfoBootstrap()
    {
      moho::register_REffectBlueprintTypeInfo();
    }
  };

  REffectBlueprintTypeInfoBootstrap gREffectBlueprintTypeInfoBootstrap;
} // namespace

namespace moho
{
  REffectBlueprintTypeInfo::REffectBlueprintTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(REffectBlueprint), this);
  }

  REffectBlueprintTypeInfo::~REffectBlueprintTypeInfo() = default;

  const char* REffectBlueprintTypeInfo::GetName() const
  {
    return "REffectBlueprint";
  }

  /**
   * Registers `gpg::RObject` as this type's reflected base at offset 0 - single
   * inheritance, so the sub-object starts where the object does.
   */
  void REffectBlueprintTypeInfo::AddBase_RObject(
    gpg::RType* typeInfo
  )
  {
    gpg::RType* const rObjectType = gpg::RTypeOf<gpg::RObject>();
    gpg::RField baseField(rObjectType->GetName(), rObjectType, 0);
    typeInfo->AddBase(baseField);
  }

  /**
   * Sets `REffectBlueprint` size, registers `RObject` base metadata, and
   * publishes base effect-blueprint fields.
   */
  void REffectBlueprintTypeInfo::Init()
  {
    size_ = sizeof(REffectBlueprint);
    AddBase_RObject(this);
    gpg::RType::Init();
    AddFields();
    Finish();
  }

  /**
   * Registers reflected `REffectBlueprint` field lanes and field metadata text.
   */
  void REffectBlueprintTypeInfo::AddFields()
  {
    AddField<moho::RResId>("BlueprintId", offsetof(REffectBlueprint, BlueprintId), 3, "Blueprint ID");
    AddField<bool>("HighFidelity", offsetof(REffectBlueprint, HighFidelity), 3, "Allowed in high fidelity");
    AddField<bool>("MedFidelity", offsetof(REffectBlueprint, MedFidelity), 3, "Allowed in medium fidelity");
    AddField<bool>("LowFidelity", offsetof(REffectBlueprint, LowFidelity), 3, "Allowed in low fidelity");
  }

  void register_REffectBlueprintTypeInfo()
  {
    (void)AcquireREffectBlueprintTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_REffectBlueprintTypeInfo_ccecba,
  moho::register_REffectBlueprintTypeInfo
)
