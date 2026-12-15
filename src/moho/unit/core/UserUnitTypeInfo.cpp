// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/core/UserUnitTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/script/CScriptObject.h"
#include "moho/unit/core/IUnit.h"
#include "moho/unit/core/UserUnit.h"
#include "gpg/core/reflection/StaticInitPhase.h"

// UserUnit registration runs from the earliest C++ initializer segment (binary
// __xc_a) so the descriptor is preregistered before default-segment bootstrap
// objects query UserUnit RTTI during static initialization.
namespace
{
  [[nodiscard]] moho::UserUnitTypeInfo* AcquireUserUnitTypeInfo()
  {
    static moho::UserUnitTypeInfo sInstance;
    return &sInstance;
  }

} // namespace

namespace moho
{
  /**
   * Preregisters `UserUnit` RTTI so lookup resolves to this type helper.
   */
  UserUnitTypeInfo::UserUnitTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(UserUnit), this);
  }

  UserUnitTypeInfo::~UserUnitTypeInfo() = default;

  /**
   * Returns the reflection type name literal for UserUnit.
   */
  const char* UserUnitTypeInfo::GetName() const
  {
    return "UserUnit";
  }

  /**
   * Resolves (and caches) the `CScriptObject` reflection type, then appends it
   * as a reflected base at the `CScriptObject` sub-object offset.
   */
  void UserUnitTypeInfo::AddBaseCScriptObject()
  {
    if (CScriptObject::sType == nullptr) {
      CScriptObject::sType = gpg::LookupRType(typeid(CScriptObject));
    }

    gpg::RType* const baseType = CScriptObject::sType;
    const gpg::RField base(
      baseType->GetName(), baseType, gpg::BaseSubobjectOffset<UserUnit, CScriptObject>(), 0, nullptr
    );
    AddBase(base);
  }

  /**
   * Resolves (and caches) the `IUnit` reflection type, then appends it as a
   * reflected base at the `IUnit` sub-object offset.
   */
  void UserUnitTypeInfo::AddBaseIUnit()
  {
    if (IUnit::sType == nullptr) {
      IUnit::sType = gpg::LookupRType(typeid(IUnit));
    }

    gpg::RType* const baseType = IUnit::sType;
    const gpg::RField base(baseType->GetName(), baseType, gpg::BaseSubobjectOffset<UserUnit, IUnit>(), 0, nullptr);
    AddBase(base);
  }

  /**
   * Writes `size_` for UserUnit, registers the `CScriptObject` reflected base, runs base-init, registers the `IUnit`
   * reflected base, then finalizes the descriptor.
   */
  void UserUnitTypeInfo::Init()
  {
    size_ = sizeof(UserUnit);
    AddBaseCScriptObject();
    gpg::RType::Init();
    AddBaseIUnit();
    Finish();
  }

  /**
   * Registers the `UserUnit` type-info object and installs process-exit cleanup.
   */
  void register_UserUnitTypeInfo()
  {
    (void)AcquireUserUnitTypeInfo();
  }
} // namespace moho

namespace
{
  struct UserUnitTypeInfoRegistration
  {
    UserUnitTypeInfoRegistration()
    {
      (void)moho::register_UserUnitTypeInfo();
    }
  };

  [[maybe_unused]] UserUnitTypeInfoRegistration gUserUnitTypeInfoRegistration;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_UserUnitTypeInfo_497a76,
  moho::register_UserUnitTypeInfo
)
