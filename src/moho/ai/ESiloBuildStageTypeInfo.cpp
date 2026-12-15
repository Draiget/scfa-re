// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ai/ESiloBuildStageTypeInfo.h"

#include <cstdint>
#include <cstdlib>
#include <new>
#include <typeinfo>
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  [[nodiscard]] ESiloBuildStageTypeInfo* AcquireESiloBuildStageTypeInfo()
  {
    static ESiloBuildStageTypeInfo sInstance;
    return &sInstance;
  }

  /**
   * Constructs and preregisters the static `ESiloBuildStageTypeInfo` instance.
   */
  [[nodiscard]] gpg::REnumType* preregister_ESiloBuildStageTypeInfo()
  {
    ESiloBuildStageTypeInfo* const typeInfo = AcquireESiloBuildStageTypeInfo();
    gpg::PreRegisterRType(typeid(ESiloBuildStage), typeInfo);
    return typeInfo;
  }

  // singleton (self-registering via `__xc_a`; see ESiloBuildStageTypeInfo.h for
  // the real-ctor/atexit-target evidence).
  /**
   * Confirmed via raw asm: default-constructs `gpg::SerHelperBase`, installs the
   * `PrimitiveSerHelper<ESiloBuildStage,int>` vtable -- modeled by the template's own real
   * destructor, no explicit `atexit` call needed.
   */
  gpg::PrimitiveSerHelper<moho::ESiloBuildStage, int> gESiloBuildStagePrimitiveSerializer;
} // namespace

ESiloBuildStageTypeInfo::~ESiloBuildStageTypeInfo() = default;

const char* ESiloBuildStageTypeInfo::GetName() const
{
  return "ESiloBuildStage";
}

void ESiloBuildStageTypeInfo::Init()
{
  size_ = sizeof(ESiloBuildStage);
  gpg::RType::Init();
  Finish();
}

/**
 * Registers `ESiloBuildStage` enum type-info.
 */
void moho::register_ESiloBuildStageTypeInfo()
{
  (void)preregister_ESiloBuildStageTypeInfo();
}

namespace
{
  struct ESiloBuildStageReflectionBootstrap
  {
    ESiloBuildStageReflectionBootstrap()
    {
      moho::register_ESiloBuildStageTypeInfo();
    }
  };

  [[maybe_unused]] ESiloBuildStageReflectionBootstrap gESiloBuildStageReflectionBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_ESiloBuildStageTypeInfo_ea41ff,
  moho::register_ESiloBuildStageTypeInfo
)

GPG_PREREGISTER_INIT(
  AcquireESiloBuildStageTypeInfo_ea41ff,
  AcquireESiloBuildStageTypeInfo
)
