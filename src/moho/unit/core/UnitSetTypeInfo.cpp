// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/core/UnitSetTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/entity/Entity.h"

#include "gpg/core/reflection/StaticInitPhase.h"
#include "gpg/core/reflection/Reflection.h"

namespace
{
  using TypeInfo = moho::UnitSetTypeInfo;

  [[nodiscard]] TypeInfo& AcquireUnitSetTypeInfo()
  {
    static TypeInfo sInstance;
    return sInstance;
  }
} // namespace

namespace moho
{
  UnitSetTypeInfo::UnitSetTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(EntitySetTemplate<Unit>), this);
  }

  /**
   * Clears reflected base/field vector lanes for one `UnitSetTypeInfo`
   * instance while preserving outer storage ownership.
   */
  void DestroyUnitSetTypeInfoBody(
    UnitSetTypeInfo* const typeInfo
  ) noexcept
  {
    gpg::ClearTypeLists(typeInfo);
  }

  UnitSetTypeInfo::~UnitSetTypeInfo()
  {
    DestroyUnitSetTypeInfoBody(this);
  }

  const char* UnitSetTypeInfo::GetName() const
  {
    return "UnitSet";
  }

  /**
   * Resolves `EntitySetBase` RTTI and appends it as base type with zero offset.
   */
  void UnitSetTypeInfo::AddBase_EntitySetBaseVariant2(
    gpg::RType* const typeInfo
  )
  {
    gpg::RType* baseType = EntitySetBase::sType;
    if (!baseType) {
      baseType = gpg::LookupRType(typeid(EntitySetBase));
      EntitySetBase::sType = baseType;
    }

    GPG_ASSERT(typeInfo != nullptr);
    GPG_ASSERT(baseType != nullptr);
    if (!typeInfo || !baseType) {
      return;
    }

    gpg::AddReflectedBaseType(typeInfo, baseType);
  }

  void UnitSetTypeInfo::Init()
  {
    size_ = sizeof(EntitySetTemplate<Unit>);
    gpg::RType::Init();
    AddBase_EntitySetBaseVariant2(this);
    Finish();
  }

  void register_UnitSetTypeInfo()
  {
    (void)AcquireUnitSetTypeInfo();
  }
} // namespace moho

namespace
{
  struct UnitSetTypeInfoBootstrap
  {
    UnitSetTypeInfoBootstrap()
    {
      (void)moho::register_UnitSetTypeInfo();
    }
  };

  UnitSetTypeInfoBootstrap gUnitSetTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_UnitSetTypeInfo_a8678e,
  moho::register_UnitSetTypeInfo
)

namespace moho
{
  /**
   * `gpg::SerSaveLoadHelper<EntitySetTemplate<Unit>>`.
   */
  struct UnitSetSerializer : gpg::SerSaveLoadHelper<EntitySetTemplate<Unit>>
  {};
} // namespace moho

namespace
{
  moho::UnitSetSerializer gUnitSetSerializer;
} // namespace
