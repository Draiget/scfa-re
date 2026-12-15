// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "RPropBlueprintEconomyTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/resource/blueprints/RPropBlueprint.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using TypeInfo = moho::RPropBlueprintEconomyTypeInfo;

  [[nodiscard]] TypeInfo& AcquireRPropBlueprintEconomyTypeInfo()
  {
    static TypeInfo sInstance;
    return sInstance;
  }

} // namespace

namespace moho
{
  RPropBlueprintEconomyTypeInfo::RPropBlueprintEconomyTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(RPropBlueprintEconomy), this);
  }

  RPropBlueprintEconomyTypeInfo::~RPropBlueprintEconomyTypeInfo() = default;

  const char* RPropBlueprintEconomyTypeInfo::GetName() const
  {
    return "RPropBlueprintEconomy";
  }

  void RPropBlueprintEconomyTypeInfo::Init()
  {
    size_ = sizeof(RPropBlueprintEconomy);
    gpg::RType::Init();
    AddField<float>(
      "ReclaimMassMax", offsetof(RPropBlueprintEconomy, ReclaimMassMax), 3, "Max Reclaimable mass resource."
    );
    AddField<float>(
      "ReclaimEnergyMax", offsetof(RPropBlueprintEconomy, ReclaimEnergyMax), 3, "Max Reclaimable Energy resource."
    );
    Finish();
  }

  void register_RPropBlueprintEconomyTypeInfo()
  {
    (void)AcquireRPropBlueprintEconomyTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_RPropBlueprintEconomyTypeInfo_51d7a0,
  moho::register_RPropBlueprintEconomyTypeInfo
)
