// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/core/EFireStateTypeInfo.h"

#include <utility>
#include <cstdint>
#include <typeinfo>

#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  /**
   * Default-constructs the `gpg::SerHelperBase` base and binds the
   * load/save callback fields (vtable slot 0 `Init()` dispatched later by
   * `gpg::SerHelperBase::InitNewHelpers`). This is an independent `__xc_a`
   * static initializer, separate from `EFireStateTypeInfo`'s own
   * initializer above.
   */
  gpg::PrimitiveSerHelper<moho::EFireState, int> gEFireStatePrimitiveSerializer;
} // namespace

namespace moho
{
  /**
   * Constructs the static descriptor on first call; the constructor is what performs the `PreRegisterRType`, so one
   * construction is the whole registration.
   */
  gpg::REnumType* preregister_EFireStateTypeInfo()
  {
    static moho::EFireStateTypeInfo sInstance;
    return &sInstance;
  }

  /**
   * Preregisters the enum type descriptor for `EFireState` with the reflection registry.
   */
  EFireStateTypeInfo::EFireStateTypeInfo()
    : gpg::REnumType()
  {
    gpg::PreRegisterRType(typeid(EFireState), this);
  }

  EFireStateTypeInfo::~EFireStateTypeInfo() = default;

  const char* EFireStateTypeInfo::GetName() const
  {
    return "EFireState";
  }

  void EFireStateTypeInfo::Init()
  {
    size_ = sizeof(EFireState);
    gpg::RType::Init();
    AddEnums();
    Finish();
  }

  void EFireStateTypeInfo::AddEnums()
  {
    mPrefix = "FIRESTATE_";

    AddEnum(StripPrefix("FIRESTATE_Mix"), std::to_underlying(FIRESTATE_Mix));
    AddEnum(StripPrefix("FIRESTATE_ReturnFire"), std::to_underlying(FIRESTATE_ReturnFire));
    AddEnum(StripPrefix("FIRESTATE_HoldFire"), std::to_underlying(FIRESTATE_HoldFire));
    AddEnum(StripPrefix("FIRESTATE_HoldGround"), std::to_underlying(FIRESTATE_HoldGround));
  }

} // namespace moho

// Phase-1 pre-registration: RegisterSerializeFunctions above is a consumer
// that calls gpg::LookupRType, so the descriptor must exist first. See
// StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  preregister_EFireStateTypeInfo_55b990,
  moho::preregister_EFireStateTypeInfo
)
