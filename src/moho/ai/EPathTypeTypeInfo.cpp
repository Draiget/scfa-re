// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ai/EPathTypeTypeInfo.h"

#include <cstdint>
#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/ai/CAiPathSpline.h"
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  [[nodiscard]] EPathTypeTypeInfo* AcquireEPathTypeTypeInfo()
  {
    static EPathTypeTypeInfo sInstance;
    return &sInstance;
  }

  // singleton (self-registering via `__xc_a`; see EPathTypeTypeInfo.h for the
  // real-ctor/atexit-target evidence).
  /**
   * Confirmed via raw asm: default-constructs `gpg::SerHelperBase`, installs the
   * `PrimitiveSerHelper<EPathType,int>` vtable -- modeled by the template's own real destructor, no
   * explicit `atexit` call needed.
   */
  gpg::PrimitiveSerHelper<moho::EPathType, int> gEPathTypePrimitiveSerializer;
} // namespace

/**
 * Constructs the `EPathType` enum reflection descriptor and hands it to
 * `gpg::PreRegisterRType` so the enum resolves through `gpg::LookupRType`.
 */
EPathTypeTypeInfo::EPathTypeTypeInfo()
  : gpg::REnumType()
{
  gpg::PreRegisterRType(typeid(EPathType), this);
}

EPathTypeTypeInfo::~EPathTypeTypeInfo() = default;

const char* EPathTypeTypeInfo::GetName() const
{
  return "EPathType";
}

void EPathTypeTypeInfo::Init()
{
  size_ = sizeof(EPathType);
  gpg::RType::Init();
  Finish();
}

/**
 * Constructs/preregisters startup RTTI descriptor for `EPathType`.
 */
void moho::register_EPathTypeTypeInfo()
{
  (void)AcquireEPathTypeTypeInfo();
}

namespace
{
  struct EPathTypeTypeInfoBootstrap
  {
    EPathTypeTypeInfoBootstrap()
    {
      moho::register_EPathTypeTypeInfo();
    }
  };

  [[maybe_unused]] EPathTypeTypeInfoBootstrap gEPathTypeTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_EPathTypeTypeInfo_22c3ce,
  moho::register_EPathTypeTypeInfo
)

GPG_PREREGISTER_INIT(
  AcquireEPathTypeTypeInfo_22c3ce,
  AcquireEPathTypeTypeInfo
)
