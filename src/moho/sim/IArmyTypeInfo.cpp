// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/sim/IArmyTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/sim/IArmy.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  bool gIArmyTypeInfoPreregistered = false;

  [[nodiscard]] moho::IArmyTypeInfo* AcquireIArmyTypeInfo()
  {
    static moho::IArmyTypeInfo sInstance;
    return &sInstance;
  }
} // namespace

namespace moho
{
  IArmyTypeInfo::~IArmyTypeInfo() = default;

  const char* IArmyTypeInfo::GetName() const
  {
    return "IArmy";
  }

  void IArmyTypeInfo::Init()
  {
    SCFA_LAYOUT_ASSERT(sizeof(moho::IArmy) == 0x1E0, "moho::IArmy is 0x1E0 bytes on x86");
    size_ = sizeof(moho::IArmy);
    gpg::RType::Init();
    Finish();
  }

  /**
   * Constructs/preregisters startup-owned RTTI descriptor storage for `IArmy`.
   */
  gpg::RType* preregister_IArmyTypeInfo()
  {
    auto* const typeInfo = AcquireIArmyTypeInfo();
    if (!gIArmyTypeInfoPreregistered) {
      gpg::PreRegisterRType(typeid(IArmy), typeInfo);
      gIArmyTypeInfoPreregistered = true;
    }

    IArmy::sType = typeInfo;
    return typeInfo;
  }

  /**
   * Runs `IArmy` typeinfo preregistration.
   */
  void register_IArmyTypeInfo()
  {
    (void)preregister_IArmyTypeInfo();
  }
} // namespace moho

namespace
{
  struct IArmyTypeInfoBootstrap
  {
    IArmyTypeInfoBootstrap()
    {
      (void)moho::register_IArmyTypeInfo();
    }
  };

  [[maybe_unused]] IArmyTypeInfoBootstrap gIArmyTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_IArmyTypeInfo_0717a0,
  moho::register_IArmyTypeInfo
)

GPG_PREREGISTER_INIT(
  preregister_IArmyTypeInfo_0717a0,
  moho::preregister_IArmyTypeInfo
)
