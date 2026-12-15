// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ai/EAiAttackerEventTypeInfo.h"

#include <utility>
#include <cstdint>
#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/ai/EAiAttackerEvent.h"
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  [[nodiscard]] EAiAttackerEventTypeInfo* AcquireEAiAttackerEventTypeInfo()
  {
    static EAiAttackerEventTypeInfo sInstance;
    return &sInstance;
  }

  // singleton (self-registering via `__xc_a`; see EAiAttackerEventTypeInfo.h
  // for the real-ctor/atexit-target evidence).
  /**
   * Confirmed via raw asm: default-constructs `gpg::SerHelperBase`, installs the
   * `PrimitiveSerHelper<EAiAttackerEvent,int>` vtable -- modeled by the template's own real
   * destructor, no explicit `atexit` call needed.
   */
  gpg::PrimitiveSerHelper<moho::EAiAttackerEvent, int> gEAiAttackerEventPrimitiveSerializer;
} // namespace

EAiAttackerEventTypeInfo::EAiAttackerEventTypeInfo()
{
  gpg::PreRegisterRType(typeid(EAiAttackerEvent), this);
}

EAiAttackerEventTypeInfo::~EAiAttackerEventTypeInfo() = default;

/**
 * Returns the reflection type name literal for EAiAttackerEvent.
 */
const char* EAiAttackerEventTypeInfo::GetName() const
{
  return "EAiAttackerEvent";
}

/**
 * Registers EAiAttackerEvent enum option names/values.
 */
void EAiAttackerEventTypeInfo::AddEnums()
{
  mPrefix = "AIATTACKEVENT_";
  AddEnum(StripPrefix("AIATTACKEVENT_AcquiredDesiredTarget"), std::to_underlying(AIATTACKEVENT_AcquiredDesiredTarget));
  AddEnum(StripPrefix("AIATTACKEVENT_OutOfRange"), std::to_underlying(AIATTACKEVENT_OutOfRange));
  AddEnum(StripPrefix("AIATTACKEVENT_Success"), std::to_underlying(AIATTACKEVENT_Success));
}

/**
 * Writes enum width, registers enum values, then finalizes metadata.
 */
void EAiAttackerEventTypeInfo::Init()
{
  size_ = sizeof(EAiAttackerEvent);
  gpg::RType::Init();
  AddEnums();
  Finish();
}

/**
 * Registers `EAiAttackerEvent` enum type-info.
 */
void moho::register_EAiAttackerEventTypeInfo()
{
  (void)AcquireEAiAttackerEventTypeInfo();
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_EAiAttackerEventTypeInfo_eef8ca,
  moho::register_EAiAttackerEventTypeInfo
)
