// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ai/IAiAttackerTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/ai/IAiAttacker.h"
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  [[nodiscard]] IAiAttackerTypeInfo* AcquireIAiAttackerTypeInfo()
  {
    static IAiAttackerTypeInfo sInstance;
    return &sInstance;
  }

  /**
   * Initializes the startup-owned `IAiAttackerTypeInfo` instance and
   * preregisters RTTI for `IAiAttacker`.
   */
  [[nodiscard]] gpg::RType* preregister_IAiAttackerTypeInfoStartup()
  {
    auto* const typeInfo = AcquireIAiAttackerTypeInfo();
    gpg::PreRegisterRType(typeid(IAiAttacker), typeInfo);
    return typeInfo;
  }

} // namespace

IAiAttackerTypeInfo::~IAiAttackerTypeInfo() = default;

const char* IAiAttackerTypeInfo::GetName() const
{
  return "IAiAttacker";
}

void IAiAttackerTypeInfo::Init()
{
  size_ = sizeof(IAiAttacker);
  gpg::RType::Init();

  AddBase_Broadcaster_EAiAttackerEvent(this);

  Finish();
}

/**
 * Resolves and caches the `Broadcaster<EAiAttackerEvent>` reflected type, then adds it as a base field of `typeInfo` at
 * the subobject's offset. Unlike the offset-0 AddBase helpers this base lives at +4 inside `IAiAttacker`.
 */
void IAiAttackerTypeInfo::AddBase_Broadcaster_EAiAttackerEvent(
  gpg::RType* const typeInfo
)
{
  gpg::RType* baseType = Broadcaster<EAiAttackerEvent>::sType;
  if (!baseType) {
    baseType = gpg::LookupRType(typeid(Broadcaster<EAiAttackerEvent>));
    Broadcaster<EAiAttackerEvent>::sType = baseType;
  }

  if (typeInfo == nullptr || baseType == nullptr) {
    return;
  }

  gpg::AddReflectedBaseType(typeInfo, baseType, offsetof(IAiAttacker, mListeners));
}

/**
 * Registers `IAiAttacker` type-info object and installs process-exit cleanup.
 */
void moho::register_IAiAttackerTypeInfo()
{
  auto* const type = static_cast<IAiAttackerTypeInfo*>(preregister_IAiAttackerTypeInfoStartup());
  IAiAttacker::sType = type;
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_IAiAttackerTypeInfo_d7aa45,
  moho::register_IAiAttackerTypeInfo
)

GPG_PREREGISTER_INIT(
  preregister_IAiAttackerTypeInfoStartup_d7aa45,
  preregister_IAiAttackerTypeInfoStartup
)
