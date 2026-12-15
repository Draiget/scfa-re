// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/serialization/WeakUnitSetTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/entity/Entity.h"

#include "gpg/core/reflection/StaticInitPhase.h"
#include "gpg/core/reflection/Reflection.h"

namespace
{
  using TypeInfo = moho::WeakUnitSetTypeInfo;

  [[nodiscard]] TypeInfo& AcquireWeakUnitSetTypeInfo()
  {
    static TypeInfo sInstance;
    return sInstance;
  }
} // namespace

namespace moho
{
  WeakUnitSetTypeInfo::WeakUnitSetTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(WeakEntitySetTemplate<Unit>), this);
  }

  /**
   * Clears reflected base/field vector lanes for one `WeakUnitSetTypeInfo`
   * instance while preserving outer storage ownership.
   */
  void DestroyWeakUnitSetTypeInfoBody(
    WeakUnitSetTypeInfo* const typeInfo
  ) noexcept
  {
    gpg::ClearTypeLists(typeInfo);
  }

  WeakUnitSetTypeInfo::~WeakUnitSetTypeInfo()
  {
    DestroyWeakUnitSetTypeInfoBody(this);
  }

  const char* WeakUnitSetTypeInfo::GetName() const
  {
    return "WeakUnitSet";
  }

  /**
   * Resolves `EntitySetTemplate<Unit>` RTTI and appends it as base type.
   */
  void WeakUnitSetTypeInfo::AddBase_UnitSet(
    gpg::RType* const typeInfo
  )
  {
    gpg::RType* baseType = EntitySetTemplate<Unit>::sType;
    if (!baseType) {
      baseType = gpg::LookupRType(typeid(EntitySetTemplate<Unit>));
      EntitySetTemplate<Unit>::sType = baseType;
    }

    GPG_ASSERT(typeInfo != nullptr);
    GPG_ASSERT(baseType != nullptr);
    if (!typeInfo || !baseType) {
      return;
    }

    gpg::AddReflectedBaseType(typeInfo, baseType);
  }

  void WeakUnitSetTypeInfo::Init()
  {
    size_ = sizeof(WeakEntitySetTemplate<Unit>);
    gpg::RType::Init();
    AddBase_UnitSet(this);
    Finish();
  }

  void register_WeakUnitSetTypeInfo()
  {
    (void)AcquireWeakUnitSetTypeInfo();
  }
} // namespace moho

namespace
{
  struct WeakUnitSetTypeInfoBootstrap
  {
    WeakUnitSetTypeInfoBootstrap()
    {
      (void)moho::register_WeakUnitSetTypeInfo();
    }
  };

  WeakUnitSetTypeInfoBootstrap gWeakUnitSetTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_WeakUnitSetTypeInfo_72e330,
  moho::register_WeakUnitSetTypeInfo
)

namespace moho
{
  /**
   * `gpg::SerSaveLoadHelper<WeakEntitySetTemplate<Unit>>`.
   */
  struct WeakUnitSetSerializer : gpg::SerSaveLoadHelper<WeakEntitySetTemplate<Unit>>
  {};
} // namespace moho

namespace
{
  moho::WeakUnitSetSerializer gWeakUnitSetSerializer;
} // namespace
