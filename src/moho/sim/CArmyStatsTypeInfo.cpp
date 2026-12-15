// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/sim/CArmyStatsTypeInfo.h"

#include <typeinfo>

#include "moho/misc/Stats.h"
#include "moho/sim/CArmyStats.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  moho::CArmyStatsTypeInfo gCArmyStatsTypeInfo;
}

namespace moho
{
  CArmyStatsTypeInfo::CArmyStatsTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(CArmyStats), this);
  }

  /**
   * Forces CArmyStats RTTI preregistration bootstrap.
   */
  void register_CArmyStatsTypeInfo()
  {
    (void)gCArmyStatsTypeInfo;
  }

  CArmyStatsTypeInfo::~CArmyStatsTypeInfo() = default;

  const char* CArmyStatsTypeInfo::GetName() const
  {
    return "CArmyStats";
  }

  void CArmyStatsTypeInfo::Init()
  {
    size_ = sizeof(CArmyStats);
    gpg::RType::Init();
    AddBase_StatsCArmyStatItem(this);
    Finish();
  }

  void CArmyStatsTypeInfo::AddBase_StatsCArmyStatItem(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBaseViaSlot<Stats<CArmyStatItem>>(typeInfo);
  }
} // namespace moho

namespace
{
  struct CArmyStatsTypeInfoBootstrap
  {
    CArmyStatsTypeInfoBootstrap()
    {
      moho::register_CArmyStatsTypeInfo();
    }
  };

  CArmyStatsTypeInfoBootstrap gCArmyStatsTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CArmyStatsTypeInfo_a19502,
  moho::register_CArmyStatsTypeInfo
)
