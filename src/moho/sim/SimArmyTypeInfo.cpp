// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/sim/SimArmyTypeInfo.h"

#include <typeinfo>

#include "moho/sim/SimArmy.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  moho::SimArmyTypeInfo gSimArmyTypeInfo;
}

namespace moho
{
  SimArmyTypeInfo::SimArmyTypeInfo()
  {
    gpg::PreRegisterRType(typeid(SimArmy), this);
  }

  SimArmyTypeInfo::~SimArmyTypeInfo() = default;

  const char* SimArmyTypeInfo::GetName() const
  {
    return "SimArmy";
  }

  void SimArmyTypeInfo::Init()
  {
    size_ = sizeof(SimArmy);
    gpg::RType::Init();
    AddBase_IArmy(this);
    Finish();
  }

  void SimArmyTypeInfo::AddBase_IArmy(
    gpg::RType* const typeInfo
  )
  {
    gpg::RType* const baseType = IArmy::StaticGetClass();

    gpg::AddReflectedBaseType(typeInfo, baseType, gpg::BaseSubobjectOffset<SimArmy, IArmy>());
  }

  void register_SimArmyTypeInfo()
  {
    (void)gSimArmyTypeInfo;
  }
} // namespace moho

namespace
{
  struct SimArmyTypeInfoBootstrap
  {
    SimArmyTypeInfoBootstrap()
    {
      moho::register_SimArmyTypeInfo();
    }
  };

  SimArmyTypeInfoBootstrap gSimArmyTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_SimArmyTypeInfo_411663,
  moho::register_SimArmyTypeInfo
)
