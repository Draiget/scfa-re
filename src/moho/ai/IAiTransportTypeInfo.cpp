// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ai/IAiTransportTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/ai/IAiTransport.h"
#include "moho/unit/Broadcaster.h"
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  [[nodiscard]] IAiTransportTypeInfo* AcquireIAiTransportTypeInfo()
  {
    static IAiTransportTypeInfo sInstance;
    return &sInstance;
  }

  /**
   * Registers `Broadcaster<EAiTransportEvent>` as the base at offset 4 - the listener-link subobject inside
   * `IAiTransport`.
   */
  void AddBaseBroadcasterToIAiTransportTypeInfo(
    gpg::RType* const typeInfo
  )
  {
    using BroadcasterEvent = Broadcaster<EAiTransportEvent>;
    if (BroadcasterEvent::sType == nullptr) {
      BroadcasterEvent::sType = gpg::LookupRType(typeid(BroadcasterEvent));
    }

    gpg::RType* const baseType = BroadcasterEvent::sType;
    if (baseType == nullptr) {
      return;
    }

    gpg::AddReflectedBaseType(typeInfo, baseType, gpg::BaseSubobjectOffset<IAiTransport, BroadcasterEvent>());
  }
} // namespace

/**
 * Preregisters `IAiTransport` RTTI so lookup resolves to this type helper.
 */
IAiTransportTypeInfo::IAiTransportTypeInfo()
  : gpg::RType()
{
  gpg::PreRegisterRType(typeid(IAiTransport), this);
}

IAiTransportTypeInfo::~IAiTransportTypeInfo() = default;

const char* IAiTransportTypeInfo::GetName() const
{
  return "IAiTransport";
}

void IAiTransportTypeInfo::Init()
{
  size_ = sizeof(IAiTransport);
  gpg::RType::Init();

  AddBaseBroadcasterToIAiTransportTypeInfo(this);

  Finish();
}

/**
 * Registers `IAiTransport` type-info object and installs process-exit
 * cleanup.
 */
void moho::register_IAiTransportTypeInfo()
{
  (void)AcquireIAiTransportTypeInfo();
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_IAiTransportTypeInfo_a7ca8a,
  moho::register_IAiTransportTypeInfo
)
