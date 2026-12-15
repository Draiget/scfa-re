// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ai/EAiResultTypeInfo.h"

#include <cstdlib>
#include <cstdint>
#include <new>
#include "moho/ai/EAiResult.h"

#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  // singleton (self-registering via `__xc_a`; see the per-instantiation address
  // list on gpg::PrimitiveSerHelper in Reflection.h for the
  // real-ctor/atexit-target evidence).
  /**
   * Confirmed via raw asm: default-constructs `gpg::SerHelperBase`, installs the
   * `PrimitiveSerHelper<EAiResult,int>` vtable.
   */
  gpg::PrimitiveSerHelper<moho::EAiResult, int> gEAiResultPrimitiveSerializer;

  /**
   * Constructs the static `EAiResult` enum type-info object and preregisters RTTI.
   */
  gpg::REnumType* construct_EAiResultTypeInfo()
  {
    static moho::EAiResultTypeInfo sInstance;
    gpg::PreRegisterRType(typeid(moho::EAiResult), &sInstance);
    return &sInstance;
  }

} // namespace

EAiResultTypeInfo::~EAiResultTypeInfo() = default;

/**
 * Returns the reflection type name literal for EAiResult.
 */
const char* EAiResultTypeInfo::GetName() const
{
  return "EAiResult";
}

/**
 * Writes enum width and finalizes metadata.
 */
void EAiResultTypeInfo::Init()
{
  size_ = sizeof(EAiResult);
  gpg::RType::Init();
  Finish();
}

namespace moho
{
  /**
   * Registers the static `EAiResult` type-info object.
   */
  void register_EAiResultTypeInfo()
  {
    (void)construct_EAiResultTypeInfo();
  }

} // namespace moho

namespace
{
  struct EAiResultTypeInfoBootstrap
  {
    EAiResultTypeInfoBootstrap()
    {
      moho::register_EAiResultTypeInfo();
    }
  };

  EAiResultTypeInfoBootstrap gEAiResultTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_EAiResultTypeInfo_003fd7,
  moho::register_EAiResultTypeInfo
)

GPG_PREREGISTER_INIT(
  construct_EAiResultTypeInfo_003fd7,
  construct_EAiResultTypeInfo
)
