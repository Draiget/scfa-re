// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/entity/EntitySetReflection.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "gpg/core/containers/FastVector.h"
#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/WriteArchive.h"
#include "gpg/core/reflection/Reflection.h"
#include "gpg/core/reflection/StaticInitPhase.h"
#include "gpg/core/utils/Global.h"
#include "moho/entity/Entity.h"
#include "moho/entity/EntityFastVectorReflection.h"

namespace
{
  using EntitySet = moho::EntitySetTemplate<moho::Entity>;
  using WeakEntitySet = moho::WeakEntitySetTemplate<moho::Entity>;

  [[nodiscard]] moho::EntitySetBaseTypeInfo& AcquireEntitySetBaseTypeInfo()
  {
    static moho::EntitySetBaseTypeInfo sInstance;
    return sInstance;
  }

  [[nodiscard]] moho::EntitySetTypeInfo& AcquireEntitySetTypeInfo()
  {
    static moho::EntitySetTypeInfo sInstance;
    return sInstance;
  }

  [[nodiscard]] moho::WeakEntitySetTypeInfo& AcquireWeakEntitySetTypeInfo()
  {
    static moho::WeakEntitySetTypeInfo sInstance;
    return sInstance;
  }

  /**
   * Resolves and caches RTTI for one `fastvector<Entity*>` lane.
   */
  [[nodiscard]] gpg::RType* ResolveFastVectorEntityPointerType()
  {
    static gpg::RType* type = nullptr;
    if (!type) {
      type = gpg::LookupRType(typeid(gpg::fastvector<moho::Entity*>));
      if (!type) {
        type = moho::register_FastVectorEntityPtrType_00();
      }
    }

    GPG_ASSERT(type != nullptr);
    return type;
  }

  // ResolveFastVectorEntityPointerType above is the real, heavily-used resolver
  // and already covers this address's behavior.

  [[nodiscard]] gpg::RRef MakeEntitySetBaseRef(
    moho::EntitySetBase* object
  )
  {
    gpg::RRef ref{};
    ref.mObj = object;
    ref.mType = gpg::CachedLookup<moho::EntitySetBase>(moho::EntitySetBase::sType);
    return ref;
  }

  // `EntitySetBaseSerializer::Deserialize` below already calls
  // `DeserializeEntitySetBaseSerializerBody` above directly.

  // `EntitySetBaseSerializer::Serialize` below already calls
  // `SerializeEntitySetBaseSerializerBody` above directly.

  /**
   * Clears reflected base/field vectors for `EntitySetBaseTypeInfo`.
   */
  void reset_EntitySetBaseTypeInfoVectors(
    moho::EntitySetBaseTypeInfo* const typeInfo
  )
  {
    if (!typeInfo) {
      return;
    }

    typeInfo->fields_ = {};
    typeInfo->bases_ = {};
  }

  /**
   * Clears reflected base/field vectors for `EntitySetTypeInfo`.
   */
  void reset_EntitySetTypeInfoVectors(
    moho::EntitySetTypeInfo* const typeInfo
  )
  {
    if (!typeInfo) {
      return;
    }

    typeInfo->fields_ = {};
    typeInfo->bases_ = {};
  }

  /**
   * Clears reflected base/field vectors for `WeakEntitySetTypeInfo`.
   */
  void reset_WeakEntitySetTypeInfoVectors(
    moho::WeakEntitySetTypeInfo* const typeInfo
  )
  {
    if (!typeInfo) {
      return;
    }

    typeInfo->fields_ = {};
    typeInfo->bases_ = {};
  }

} // namespace

namespace moho
{
  EntitySetBaseTypeInfo::EntitySetBaseTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(EntitySetBase), this);
  }

  EntitySetBaseTypeInfo::~EntitySetBaseTypeInfo()
  {
    reset_EntitySetBaseTypeInfoVectors(this);
  }

  const char* EntitySetBaseTypeInfo::GetName() const
  {
    return "EntitySetBase";
  }

  void EntitySetBaseTypeInfo::Init()
  {
    size_ = sizeof(EntitySetBase);
    gpg::RType::Init();
    Finish();
  }

  EntitySetTypeInfo::EntitySetTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(EntitySet), this);
  }

  EntitySetTypeInfo::~EntitySetTypeInfo()
  {
    reset_EntitySetTypeInfoVectors(this);
  }

  const char* EntitySetTypeInfo::GetName() const
  {
    return "EntitySet";
  }

  void EntitySetTypeInfo::AddBase_EntitySetBaseVariant1(
    gpg::RType* const typeInfo
  )
  {
    gpg::RType* const baseType = gpg::CachedLookup<moho::EntitySetBase>(moho::EntitySetBase::sType);

    GPG_ASSERT(typeInfo != nullptr);
    GPG_ASSERT(baseType != nullptr);
    if (!typeInfo || !baseType) {
      return;
    }

    gpg::AddReflectedBaseType(typeInfo, baseType);
  }

  /**
   * Bridge thunk that forwards to `EntitySetTypeInfo::AddBase_EntitySetBase`.
   */
  void add_EntitySetBaseBase(
    gpg::RType* const typeInfo
  )
  {
    EntitySetTypeInfo::AddBase_EntitySetBaseVariant1(typeInfo);
  }

  void EntitySetTypeInfo::Init()
  {
    size_ = sizeof(EntitySet);
    gpg::RType::Init();
    add_EntitySetBaseBase(this);
    Finish();
  }

  WeakEntitySetTypeInfo::WeakEntitySetTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(WeakEntitySet), this);
  }

  WeakEntitySetTypeInfo::~WeakEntitySetTypeInfo()
  {
    reset_WeakEntitySetTypeInfoVectors(this);
  }

  const char* WeakEntitySetTypeInfo::GetName() const
  {
    return "WeakEntitySet";
  }

  void WeakEntitySetTypeInfo::AddBase_EntitySet(
    gpg::RType* const typeInfo
  )
  {
    gpg::RType* const baseType = gpg::CachedLookup<EntitySet>(EntitySet::sType);

    GPG_ASSERT(typeInfo != nullptr);
    GPG_ASSERT(baseType != nullptr);
    if (!typeInfo || !baseType) {
      return;
    }

    gpg::AddReflectedBaseType(typeInfo, baseType);
  }

  /**
   * Bridge thunk that forwards to `WeakEntitySetTypeInfo::AddBase_EntitySet`.
   */
  void add_EntitySetBaseWeakBase(
    gpg::RType* const typeInfo
  )
  {
    WeakEntitySetTypeInfo::AddBase_EntitySet(typeInfo);
  }

  void WeakEntitySetTypeInfo::Init()
  {
    size_ = sizeof(WeakEntitySet);
    gpg::RType::Init();
    add_EntitySetBaseWeakBase(this);
    Finish();
  }

  void register_EntitySetBaseTypeInfo()
  {
    (void)AcquireEntitySetBaseTypeInfo();
  }

  void register_EntitySetTypeInfo()
  {
    (void)AcquireEntitySetTypeInfo();
  }

  void register_WeakEntitySetTypeInfo()
  {
    (void)AcquireWeakEntitySetTypeInfo();
  }
} // namespace moho

namespace
{
  struct EntitySetReflectionBootstrap
  {
    EntitySetReflectionBootstrap()
    {
      (void)moho::register_EntitySetBaseTypeInfo();
      (void)moho::register_EntitySetTypeInfo();
      (void)moho::register_WeakEntitySetTypeInfo();
    }
  };

  EntitySetReflectionBootstrap gEntitySetReflectionBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_EntitySetBaseTypeInfo_2618e1,
  moho::register_EntitySetBaseTypeInfo
)
GPG_PREREGISTER_INIT(
  register_EntitySetTypeInfo_2618e1,
  moho::register_EntitySetTypeInfo
)
GPG_PREREGISTER_INIT(
  register_WeakEntitySetTypeInfo_2618e1,
  moho::register_WeakEntitySetTypeInfo
)

namespace moho
{
  /**
   * Tracks one `EntitySetBase` pointer lane and deserializes the embedded
   * `fastvector<Entity*>` payload from archive storage.
   */
  void EntitySetBase::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    if (!archive) {
      return;
    }

    const gpg::RRef selfRef = MakeEntitySetBaseRef(this);
    archive->TrackPointer(selfRef);

    const gpg::RRef owner{};
    archive->Read(ResolveFastVectorEntityPointerType(), &mVec, owner);
  }

  /**
   * Marks one pre-created `EntitySetBase` pointer lane and serializes the
   * embedded `fastvector<Entity*>` payload to archive storage.
   */
  void EntitySetBase::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    if (!archive) {
      return;
    }

    gpg::RRef selfRef = MakeEntitySetBaseRef(const_cast<moho::EntitySetBase*>(this));
    archive->PreCreatedPtr(selfRef);

    const gpg::RRef owner{};
    archive->Write(ResolveFastVectorEntityPointerType(), &mVec, owner);
  }

  template <class T>
  void EntitySetTemplate<T>::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    archive->Read(gpg::RTypeOf<EntitySetBase>(), static_cast<EntitySetBase*>(this), gpg::RRef{});
  }

  template <class T>
  void EntitySetTemplate<T>::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    archive->Write(gpg::RTypeOf<EntitySetBase>(), static_cast<const EntitySetBase*>(this), gpg::RRef{});
  }

  template <class T>
  void WeakEntitySetTemplate<T>::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    archive->Read(gpg::RTypeOf<EntitySetTemplate<T>>(), static_cast<EntitySetTemplate<T>*>(this), gpg::RRef{});
  }

  template <class T>
  void WeakEntitySetTemplate<T>::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    archive->Write(gpg::RTypeOf<EntitySetTemplate<T>>(), static_cast<const EntitySetTemplate<T>*>(this), gpg::RRef{});
  }

  template void EntitySetTemplate<Entity>::MemberDeserialize(gpg::ReadArchive*);
  template void EntitySetTemplate<Entity>::MemberSerialize(gpg::WriteArchive*) const;
  template void EntitySetTemplate<Unit>::MemberDeserialize(gpg::ReadArchive*);
  template void EntitySetTemplate<Unit>::MemberSerialize(gpg::WriteArchive*) const;
  template void WeakEntitySetTemplate<Entity>::MemberDeserialize(gpg::ReadArchive*);
  template void WeakEntitySetTemplate<Entity>::MemberSerialize(gpg::WriteArchive*) const;
  template void WeakEntitySetTemplate<Unit>::MemberDeserialize(gpg::ReadArchive*);
  template void WeakEntitySetTemplate<Unit>::MemberSerialize(gpg::WriteArchive*) const;
} // namespace moho

namespace moho
{
  struct EntitySetBaseSerializer : gpg::SerSaveLoadHelper<EntitySetBase>
  {};
} // namespace moho

namespace
{
  moho::EntitySetBaseSerializer gEntitySetBaseSerializer;
} // namespace

namespace moho
{
  /**
   * `gpg::SerSaveLoadHelper<EntitySetTemplate<Entity>>`.
   */
  struct EntitySetSerializer : gpg::SerSaveLoadHelper<EntitySetTemplate<Entity>>
  {};
} // namespace moho

namespace
{
  moho::EntitySetSerializer gEntitySetSerializer;
} // namespace

namespace moho
{
  /**
   * `gpg::SerSaveLoadHelper<WeakEntitySetTemplate<Entity>>`.
   */
  struct WeakEntitySetSerializer : gpg::SerSaveLoadHelper<WeakEntitySetTemplate<Entity>>
  {};
} // namespace moho

namespace
{
  moho::WeakEntitySetSerializer gWeakEntitySetSerializer;
} // namespace
