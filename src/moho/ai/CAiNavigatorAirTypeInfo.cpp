// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ai/CAiNavigatorAirTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/ai/CAiNavigatorAir.h"
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  [[nodiscard]] CAiNavigatorAirTypeInfo* AcquireCAiNavigatorAirTypeInfo()
  {
    static CAiNavigatorAirTypeInfo sInstance;
    return &sInstance;
  }

  /**
   * Adds the reflected `CAiNavigatorImpl` base entry to the air navigator RTTI
   * node.
   */
  void AddCAiNavigatorImplBase(
    gpg::RType& typeInfo
  )
  {
    gpg::AddReflectedBase<CAiNavigatorImpl>(&typeInfo);
  }

} // namespace

/**
 * Preregisters `CAiNavigatorAir` RTTI so lookup resolves to this type helper.
 */
CAiNavigatorAirTypeInfo::CAiNavigatorAirTypeInfo()
{
  gpg::PreRegisterRType(typeid(CAiNavigatorAir), this);
}

CAiNavigatorAirTypeInfo::~CAiNavigatorAirTypeInfo() = default;

const char* CAiNavigatorAirTypeInfo::GetName() const
{
  return "CAiNavigatorAir";
}

void CAiNavigatorAirTypeInfo::Init()
{
  size_ = sizeof(CAiNavigatorAir);
  gpg::RType::Init();

  AddCAiNavigatorImplBase(*this);

  Finish();
}

/**
 * Constructs startup-owned `CAiNavigatorAirTypeInfo` storage and installs
 * process-exit cleanup.
 */
void moho::register_CAiNavigatorAirTypeInfo()
{
  (void)AcquireCAiNavigatorAirTypeInfo();
}

namespace
{
  struct CAiNavigatorAirTypeInfoBootstrap
  {
    CAiNavigatorAirTypeInfoBootstrap()
    {
      (void)moho::register_CAiNavigatorAirTypeInfo();
    }
  };

  [[maybe_unused]] CAiNavigatorAirTypeInfoBootstrap gCAiNavigatorAirTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CAiNavigatorAirTypeInfo_6780b5,
  moho::register_CAiNavigatorAirTypeInfo
)
