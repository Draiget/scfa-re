// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/Broadcaster.h"
#include "gpg/core/reflection/Reflection.h"
#include "moho/ai/IAiNavigatorTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/ai/IAiNavigator.h"
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  [[nodiscard]] IAiNavigatorTypeInfo* AcquireIAiNavigatorTypeInfo()
  {
    static IAiNavigatorTypeInfo sInstance;
    return &sInstance;
  }

} // namespace

/**
 * Preregisters `IAiNavigator` RTTI so lookup resolves to this type helper.
 */
IAiNavigatorTypeInfo::IAiNavigatorTypeInfo()
{
  gpg::PreRegisterRType(typeid(IAiNavigator), this);
}

IAiNavigatorTypeInfo::~IAiNavigatorTypeInfo() = default;

const char* IAiNavigatorTypeInfo::GetName() const
{
  return "IAiNavigator";
}

/**
 * Registers the navigator-event broadcaster as a reflected base at offset 4.
 */
void IAiNavigatorTypeInfo::AddBase_Broadcaster_EAiNavigatorEvent(
  gpg::RType* const typeInfo
)
{
  static gpg::RType* sBroadcasterType = nullptr;
  if (!sBroadcasterType) {
    sBroadcasterType = gpg::LookupRType(typeid(Broadcaster<EAiNavigatorEvent>));
  }
  gpg::AddBaseIfPresent(
    typeInfo, sBroadcasterType, gpg::BaseSubobjectOffset<IAiNavigator, Broadcaster<EAiNavigatorEvent>>()
  );
}

void IAiNavigatorTypeInfo::Init()
{
  SCFA_LAYOUT_ASSERT(offsetof(moho::IAiNavigator, mPad0C) == 0x0C, "IAiNavigator registers 0x0C bytes on x86");
  size_ = offsetof(moho::IAiNavigator, mPad0C);
  gpg::RType::Init();
  AddBase_Broadcaster_EAiNavigatorEvent(this);
  Finish();
}

/**
 * Constructs startup-owned `IAiNavigatorTypeInfo` storage and installs
 * process-exit cleanup.
 */
void moho::register_IAiNavigatorTypeInfo()
{
  (void)AcquireIAiNavigatorTypeInfo();
}

namespace
{
  struct IAiNavigatorTypeInfoBootstrap
  {
    IAiNavigatorTypeInfoBootstrap()
    {
      (void)moho::register_IAiNavigatorTypeInfo();
    }
  };

  [[maybe_unused]] IAiNavigatorTypeInfoBootstrap gIAiNavigatorTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_IAiNavigatorTypeInfo_2d060b,
  moho::register_IAiNavigatorTypeInfo
)
