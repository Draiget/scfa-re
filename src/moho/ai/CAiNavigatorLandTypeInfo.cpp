// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ai/CAiNavigatorLandTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/ai/CAiNavigatorLand.h"
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  [[nodiscard]] CAiNavigatorLandTypeInfo* AcquireCAiNavigatorLandTypeInfo()
  {
    static CAiNavigatorLandTypeInfo sInstance;
    return &sInstance;
  }

  /**
   * Adds the reflected `CAiNavigatorImpl` base entry to the land navigator
   * RTTI node.
   */
  void AddCAiNavigatorImplBase(
    gpg::RType& typeInfo
  )
  {
    gpg::AddReflectedBase<CAiNavigatorImpl>(&typeInfo);
  }

} // namespace

/**
 * Preregisters `CAiNavigatorLand` RTTI so lookup resolves to this type helper.
 */
CAiNavigatorLandTypeInfo::CAiNavigatorLandTypeInfo()
{
  gpg::PreRegisterRType(typeid(CAiNavigatorLand), this);
}

CAiNavigatorLandTypeInfo::~CAiNavigatorLandTypeInfo() = default;

const char* CAiNavigatorLandTypeInfo::GetName() const
{
  return "CAiNavigatorLand";
}

void CAiNavigatorLandTypeInfo::Init()
{
  size_ = sizeof(CAiNavigatorLand);
  gpg::RType::Init();

  AddCAiNavigatorImplBase(*this);

  Finish();
}

/**
 * Constructs startup-owned `CAiNavigatorLandTypeInfo` storage and installs
 * process-exit cleanup.
 */
void moho::register_CAiNavigatorLandTypeInfo()
{
  (void)AcquireCAiNavigatorLandTypeInfo();
}

namespace
{
  struct CAiNavigatorLandTypeInfoBootstrap
  {
    CAiNavigatorLandTypeInfoBootstrap()
    {
      (void)moho::register_CAiNavigatorLandTypeInfo();
    }
  };

  [[maybe_unused]] CAiNavigatorLandTypeInfoBootstrap gCAiNavigatorLandTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CAiNavigatorLandTypeInfo_fd73e5,
  moho::register_CAiNavigatorLandTypeInfo
)
