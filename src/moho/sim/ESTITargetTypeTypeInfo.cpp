// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/sim/ESTITargetTypeTypeInfo.h"

#include <cstdint>
#include <cstdlib>
#include <new>
#include <typeinfo>
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  [[nodiscard]] ESTITargetTypeTypeInfo& Acquire()
  {
    static ESTITargetTypeTypeInfo sInstance;
    return sInstance;
  }

  struct Bootstrap
  {
    Bootstrap()
    {
      moho::register_ESTITargetTypeTypeInfoStartup();
    }
  };
  Bootstrap gBootstrap;

  /**
   * Default-constructs the `gpg::SerHelperBase` base and binds the load/save
   * callback fields (vtable slot 0 `Init()` dispatched later by
   * `gpg::SerHelperBase::InitNewHelpers`).
   *
   * Doxygen block on `gpg::PrimitiveSerHelper` in Reflection.h.
   *
   * Unlike `EAlliance`/ `EImpactType`, this instantiation has no dead
   * low-address duplicate ctor in `vtable_writers`.
   */
  gpg::PrimitiveSerHelper<moho::ESTITargetType, int> gESTITargetTypePrimitiveSerializer;
} // namespace

/**
 * Constructs the REnumType base, registers under typeid(ESTITargetType),
 * and installs the typeinfo vtable.
 */
ESTITargetTypeTypeInfo::ESTITargetTypeTypeInfo()
  : gpg::REnumType()
{
  gpg::PreRegisterRType(typeid(ESTITargetType), this);
}

ESTITargetTypeTypeInfo::~ESTITargetTypeTypeInfo() = default;

const char* ESTITargetTypeTypeInfo::GetName() const
{
  return "ESTITargetType";
}

/**
 * Sets size = sizeof(ESTITargetType), invokes RType::Init(), populates
 * named enum values via AddEnums, and finalizes.
 */
void ESTITargetTypeTypeInfo::Init()
{
  size_ = sizeof(ESTITargetType);
  gpg::RType::Init();
  AddEnums(this);
  Finish();
}

/**
 * Sets enum prefix `STITARGET_` and registers None=0, Entity=1, Position=2.
 */
void ESTITargetTypeTypeInfo::AddEnums(
  gpg::REnumType* const enumType
)
{
  enumType->mPrefix = "STITARGET_";
  enumType->AddEnum(enumType->StripPrefix("STITARGET_None"), 0);
  enumType->AddEnum(enumType->StripPrefix("STITARGET_Entity"), 1);
  enumType->AddEnum(enumType->StripPrefix("STITARGET_Position"), 2);
}

void moho::register_ESTITargetTypeTypeInfoStartup()
{
  (void)Acquire();
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_ESTITargetTypeTypeInfoStartup_11d329,
  moho::register_ESTITargetTypeTypeInfoStartup
)
