// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ai/EAiPathNavigatorStateTypeInfo.h"

#include <cstdint>
#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/ai/CAiPathNavigator.h"
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  [[nodiscard]] EAiPathNavigatorStateTypeInfo* AcquireEAiPathNavigatorStateTypeInfo()
  {
    static EAiPathNavigatorStateTypeInfo sInstance;
    return &sInstance;
  }

  /**
   * Constructs and preregisters the static `EAiPathNavigatorStateTypeInfo`
   * instance.
   */
  [[nodiscard]] gpg::REnumType* preregister_EAiPathNavigatorStateTypeInfo()
  {
    EAiPathNavigatorStateTypeInfo* const typeInfo = AcquireEAiPathNavigatorStateTypeInfo();
    gpg::PreRegisterRType(typeid(EAiPathNavigatorState), typeInfo);
    return typeInfo;
  }

  /**
   * Raw asm confirms the standard shape: default-constructs `gpg::SerHelperBase`, installs the
   * `PrimitiveSerHelper<CAiPathNavigator::State,int>` vtable -- modeled by the template's own real
   * destructor, no explicit `atexit` call needed.
   *
   * This `using` alias intentionally keeps the existing (pre-established, if imperfectly named)
   * `EAiPathNavigatorState` type so the rest of this file's already-correct enum-value table stays
   * untouched.
   */
  gpg::PrimitiveSerHelper<moho::EAiPathNavigatorState, int> gEAiPathNavigatorStatePrimitiveSerializer;
} // namespace

EAiPathNavigatorStateTypeInfo::~EAiPathNavigatorStateTypeInfo() = default;

/**
 * Returns the reflection type name literal for EAiPathNavigatorState.
 */
const char* EAiPathNavigatorStateTypeInfo::GetName() const
{
  return "EAiPathNavigatorState";
}

/**
 * Writes enum width and finalizes metadata.
 */
void EAiPathNavigatorStateTypeInfo::Init()
{
  size_ = sizeof(EAiPathNavigatorState);
  gpg::RType::Init();
  Finish();
}

/**
 * Registers `EAiPathNavigatorState` enum type-info.
 */
void moho::register_EAiPathNavigatorStateTypeInfo()
{
  (void)preregister_EAiPathNavigatorStateTypeInfo();
}

namespace
{
  struct EAiPathNavigatorStateTypeInfoBootstrap
  {
    EAiPathNavigatorStateTypeInfoBootstrap()
    {
      moho::register_EAiPathNavigatorStateTypeInfo();
    }
  };

  [[maybe_unused]] EAiPathNavigatorStateTypeInfoBootstrap gEAiPathNavigatorStateTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_EAiPathNavigatorStateTypeInfo_5c34f8,
  moho::register_EAiPathNavigatorStateTypeInfo
)

GPG_PREREGISTER_INIT(
  AcquireEAiPathNavigatorStateTypeInfo_5c34f8,
  AcquireEAiPathNavigatorStateTypeInfo
)
