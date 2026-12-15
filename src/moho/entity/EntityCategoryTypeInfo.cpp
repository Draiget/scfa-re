// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/entity/EntityCategoryTypeInfo.h"

#include <new>
#include <typeinfo>

#include "gpg/core/reflection/BadRefCast.h"
#include "moho/entity/EntityCategoryReflection.h"
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  /**
   * Completes startup preregistration for `EntityCategoryTypeInfo` by
   * publishing RTTI for `EntityCategory`.
   */
  void preregister_EntityCategoryTypeInfoCtorLane(
    gpg::RType* const typeInfo
  )
  {
    // Register under the type category sets actually are. `EntityCategory` is
    // a holder for static helpers - Add/Sub/Mul/SerLoad/SerSave - and nothing
    // is ever an instance of it, so claiming that typeid left every
    // LookupRType(typeid(EntityCategorySet)) to find a type with no
    // reference-lifecycle callbacks on it.
    gpg::PreRegisterRType(typeid(moho::EntityCategorySet), typeInfo);
  }

  [[nodiscard]] moho::EntityCategorySet* TryUpcastEntityCategoryOrThrow(
    const gpg::RRef& sourceRef
  )
  {
    gpg::RType* const entityCategoryType = gpg::RTypeOf<moho::EntityCategorySet>();
    const gpg::RRef upcast = gpg::REF_UpcastPtr(sourceRef, entityCategoryType);
    auto* const categorySet = static_cast<moho::EntityCategorySet*>(upcast.mObj);
    if (!categorySet) {
      const char* const sourceName = sourceRef.mType ? sourceRef.mType->GetName() : "null";
      const char* const targetName = entityCategoryType->GetName();
      throw gpg::BadRefCast(nullptr, sourceName, targetName);
    }

    return categorySet;
  }

  [[nodiscard]] gpg::RRef MakeEntityCategoryRef(
    moho::EntityCategorySet* const categorySet
  )
  {
    gpg::RRef out{};
    out = gpg::MakeRRef<moho::EntityCategorySet>(categorySet);
    return out;
  }

  /**
   * Installs the primary reference-lifecycle callbacks for
   * `EntityCategoryTypeInfo` (`NewRef`, `CtrRef`, `Delete`, `Destruct`).
   */
  [[nodiscard]] EntityCategoryTypeInfo* ConfigureEntityCategoryTypeRefCallbacksPrimary(
    EntityCategoryTypeInfo* const typeInfo
  ) noexcept
  {
    typeInfo->newRefFunc_ = &EntityCategoryTypeInfo::NewRef;
    typeInfo->ctorRefFunc_ = &EntityCategoryTypeInfo::CtrRef;
    typeInfo->deleteFunc_ = &EntityCategoryTypeInfo::Delete;
    typeInfo->dtrFunc_ = &EntityCategoryTypeInfo::Destruct;
    return typeInfo;
  }

  /**
   * Installs the copy/move reference-lifecycle callbacks for
   * `EntityCategoryTypeInfo` (`CpyRef`, `MovRef`, `Delete`, `Destruct`).
   */
  [[nodiscard]] EntityCategoryTypeInfo* ConfigureEntityCategoryTypeRefCallbacksSecondary(
    EntityCategoryTypeInfo* const typeInfo
  ) noexcept
  {
    typeInfo->cpyRefFunc_ = &EntityCategoryTypeInfo::CpyRef;
    typeInfo->movRefFunc_ = &EntityCategoryTypeInfo::MovRef;
    typeInfo->deleteFunc_ = &EntityCategoryTypeInfo::Delete;
    typeInfo->dtrFunc_ = &EntityCategoryTypeInfo::Destruct;
    return typeInfo;
  }

  /**
   * Configures `EntityCategoryTypeInfo` callback lanes, element size/version,
   * and serializer entrypoints for `EntityCategorySet`.
   */
  [[nodiscard]] EntityCategoryTypeInfo* ConfigureEntityCategoryTypeInitLanes(
    EntityCategoryTypeInfo* const typeInfo
  ) noexcept
  {
    (void)ConfigureEntityCategoryTypeRefCallbacksPrimary(typeInfo);
    (void)ConfigureEntityCategoryTypeRefCallbacksSecondary(typeInfo);
    typeInfo->size_ = sizeof(EntityCategorySet);
    typeInfo->Version(1);
    typeInfo->serLoadFunc_ = &EntityCategory::SerLoad;
    typeInfo->serSaveFunc_ = &EntityCategory::SerSave;
    return typeInfo;
  }

  [[nodiscard]] EntityCategoryTypeInfo& Acquire()
  {
    static EntityCategoryTypeInfo sInstance;
    return sInstance;
  }

  struct Bootstrap
  {
    Bootstrap()
    {
      moho::register_EntityCategoryTypeInfoStartup();
    }
  };
  Bootstrap gBootstrap;
} // namespace

/**
 * Preregisters `EntityCategory` (BVSet<RBlueprint const*, EntityCategoryHelper>)
 * RTTI into the reflection lookup table.
 */
EntityCategoryTypeInfo::EntityCategoryTypeInfo()
  : BVSetRType<const RBlueprint*, EntityCategoryHelper>()
{
  preregister_EntityCategoryTypeInfoCtorLane(this);
}

EntityCategoryTypeInfo::~EntityCategoryTypeInfo() = default;

const char* EntityCategoryTypeInfo::GetName() const
{
  return "EntityCategory";
}

/**
 * Sets size = 0x28, version = 1, installs ref-management and serialization
 * function pointers, then finalizes.
 */
void EntityCategoryTypeInfo::Init()
{
  (void)ConfigureEntityCategoryTypeInitLanes(this);
  Finish();
}

/**
 * Allocates and default-initializes one `EntityCategorySet`, then returns the
 * typed reflection reference.
 */
gpg::RRef EntityCategoryTypeInfo::NewRef()
{
  auto* const categorySet = new (std::nothrow) EntityCategorySet();
  return MakeEntityCategoryRef(categorySet);
}

/**
 * Allocates one destination `EntityCategorySet`, copies source universe/start
 * lanes and packed word storage, then returns a typed reflection reference.
 */
gpg::RRef EntityCategoryTypeInfo::CpyRef(
  gpg::RRef* const sourceRef
)
{
  auto* const categorySet = new (std::nothrow) EntityCategorySet();
  if (categorySet != nullptr) {
    const EntityCategorySet* const source = TryUpcastEntityCategoryOrThrow(*sourceRef);
    categorySet->mUniverse = source->mUniverse;
    categorySet->mBits.mFirstWordIndex = source->mBits.mFirstWordIndex;
    (void)gpg::FastVectorN2RebindAndCopy<unsigned int>(&categorySet->mBits.mWords, &source->mBits.mWords);
  }

  return MakeEntityCategoryRef(categorySet);
}

/**
 * Deletes one heap-owned `EntityCategorySet` through the normal delete path.
 */
void EntityCategoryTypeInfo::Delete(
  void* const objectStorage
)
{
  delete static_cast<EntityCategorySet*>(objectStorage);
}

/**
 * Placement-constructs one `EntityCategorySet` in caller-provided storage and
 * returns its typed reflection reference.
 */
gpg::RRef EntityCategoryTypeInfo::CtrRef(
  void* const objectStorage
)
{
  auto* const categorySet = gpg::ConstructInStorage<EntityCategorySet>(objectStorage);
  return MakeEntityCategoryRef(categorySet);
}

/**
 * Copies one source `EntityCategorySet` payload into caller-provided storage
 * and returns the typed reflection reference to destination storage.
 */
gpg::RRef EntityCategoryTypeInfo::MovRef(
  void* const objectStorage,
  gpg::RRef* const sourceRef
)
{
  auto* const categorySet = static_cast<EntityCategorySet*>(objectStorage);
  if (categorySet != nullptr) {
    const EntityCategorySet* const source = TryUpcastEntityCategoryOrThrow(*sourceRef);
    categorySet->mUniverse = source->mUniverse;
    categorySet->mBits.mFirstWordIndex = source->mBits.mFirstWordIndex;
    (void)gpg::FastVectorN2RebindAndCopy<unsigned int>(&categorySet->mBits.mWords, &source->mBits.mWords);
  }

  return MakeEntityCategoryRef(categorySet);
}

/**
 * Runs one in-place `EntityCategorySet` destructor without freeing backing
 * object storage.
 */
void EntityCategoryTypeInfo::Destruct(
  void* const objectStorage
)
{
  if (!objectStorage) {
    return;
  }

  static_cast<EntityCategorySet*>(objectStorage)->~EntityCategorySet();
}

void moho::register_EntityCategoryTypeInfoStartup()
{
  (void)Acquire();
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_EntityCategoryTypeInfoStartup_e127e8,
  moho::register_EntityCategoryTypeInfoStartup
)
