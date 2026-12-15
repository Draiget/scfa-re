// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/entity/EntityFastVectorReflection.h"

#include <cstdint>
#include <typeinfo>

#include "gpg/core/containers/ArchiveSerialization.h"
#include "gpg/core/containers/String.h"
#include "gpg/core/reflection/SerializationError.h"
#include "gpg/core/utils/Global.h"
#include "moho/entity/Entity.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using WeakPtrEntityType = moho::RWeakPtrType<moho::Entity>;
  using WeakPtrEntity = moho::WeakPtr<moho::Entity>;
  using EntityPtrVectorType = gpg::RVectorType<moho::Entity*>;
  using EntityPtrVector = fa::vector<moho::Entity*>;
  using EntityPtrFastVectorType = gpg::RFastVectorType<moho::Entity*>;

  [[nodiscard]] WeakPtrEntityType* AcquireWeakPtrEntityType()
  {
    static WeakPtrEntityType sInstance;
    return &sInstance;
  }

  [[nodiscard]] EntityPtrVectorType* AcquireEntityPtrVectorType()
  {
    static EntityPtrVectorType sInstance;
    return &sInstance;
  }

  [[nodiscard]] EntityPtrFastVectorType* AcquireEntityPtrFastVectorType()
  {
    static EntityPtrFastVectorType sInstance;
    return &sInstance;
  }

  [[nodiscard]] gpg::RType* CachedEntityPointerType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::LookupRType(typeid(moho::Entity*));
    }
    return cached;
  }

  [[nodiscard]] gpg::RRef MakeEntityObjectRef(
    moho::Entity* entity
  )
  {
    gpg::RRef out{};
    out.mType = gpg::RTypeOf<moho::Entity>();
    out.mObj = entity;
    if (!entity) {
      return out;
    }

    gpg::RType* dynamicType = gpg::RTypeOf<moho::Entity>();
    try {
      dynamicType = gpg::LookupRType(typeid(*entity));
    } catch (...) {
      dynamicType = gpg::RTypeOf<moho::Entity>();
    }

    int baseOffset = 0;
    if (
      dynamicType && gpg::RTypeOf<moho::Entity>() &&
      dynamicType->IsDerivedFrom(gpg::RTypeOf<moho::Entity>(), &baseOffset)
    ) {
      out.mObj = gpg::CompleteObject(entity, baseOffset);
      out.mType = dynamicType;
      return out;
    }

    out.mType = dynamicType ? dynamicType : gpg::RTypeOf<moho::Entity>();
    return out;
  }

  [[nodiscard]] gpg::RRef MakeEntityPointerSlotRef(
    moho::Entity** slot
  )
  {
    if (gpg::RType* const pointerType = CachedEntityPointerType(); pointerType != nullptr) {
      gpg::RRef out{};
      out.mObj = slot;
      out.mType = pointerType;
      return out;
    }

    return MakeEntityObjectRef(slot ? *slot : nullptr);
  }

  [[nodiscard]] moho::Entity* ReadEntityPointer(
    gpg::ReadArchive* archive,
    const gpg::RRef& ownerRef
  )
  {
    const gpg::TrackedPointerInfo tracked = gpg::ReadRawPointer(archive, ownerRef);
    if (!tracked.object) {
      return nullptr;
    }

    gpg::RRef source{};
    source.mObj = tracked.object;
    source.mType = tracked.type;

    const gpg::RRef upcast = gpg::REF_UpcastPtr(source, gpg::RTypeOf<moho::Entity>());
    if (upcast.mObj) {
      return static_cast<moho::Entity*>(upcast.mObj);
    }

    const char* const expected = gpg::RTypeOf<moho::Entity>() ? gpg::RTypeOf<moho::Entity>()->GetName() : "Entity";
    const char* const actual = source.GetTypeName();
    const fa::string message = gpg::STR_Printf(
      "Error detected in archive: expected a pointer to an object of type \"%s\" but got an object of type \"%s\" "
      "instead",
      expected ? expected : "Entity",
      actual ? actual : "null"
    );
    throw gpg::SerializationError(message.c_str());
  }

  void LoadWeakPtrEntity(
    gpg::ReadArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef* ownerRef
  )
  {
    auto* const weak = static_cast<WeakPtrEntity*>(objectPtr);
    if (!archive || !weak) {
      return;
    }

    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    weak->ResetFromObject(ReadEntityPointer(archive, owner));
  }

  void SaveWeakPtrEntity(
    gpg::WriteArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef* ownerRef
  )
  {
    auto* const weak = static_cast<WeakPtrEntity*>(objectPtr);
    if (!archive || !weak) {
      return;
    }

    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    gpg::WriteRawPointer(archive, MakeEntityObjectRef(weak->GetObjectPtr()), gpg::TrackedPointerState::Unowned, owner);
  }

  void LoadEntityPointerVector(
    gpg::ReadArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef* ownerRef
  )
  {
    auto* const storage = static_cast<EntityPtrVector*>(objectPtr);
    if (!archive || !storage) {
      return;
    }

    unsigned int count = 0;
    archive->ReadUInt(&count);

    EntityPtrVector loaded{};
    const std::size_t targetCount = static_cast<std::size_t>(count);
    if (targetCount > 0u) {
      loaded.reserve(targetCount);
      loaded.resize(targetCount, nullptr);
    }

    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    for (unsigned int i = 0; i < count; ++i) {
      loaded[static_cast<std::size_t>(i)] = ReadEntityPointer(archive, owner);
    }

    *storage = loaded;
  }

  void SaveEntityPointerVector(
    gpg::WriteArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef* ownerRef
  )
  {
    auto* const storage = static_cast<const EntityPtrVector*>(objectPtr);
    if (!archive || !storage) {
      return;
    }

    const unsigned int count = static_cast<unsigned int>(storage->size());
    archive->WriteUInt(count);

    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    for (unsigned int i = 0; i < count; ++i) {
      gpg::WriteRawPointer(
        archive, MakeEntityObjectRef((*storage)[static_cast<std::size_t>(i)]), gpg::TrackedPointerState::Unowned, owner
      );
    }
  }

  /**
   * Deserializes tracked `Entity*` pointer lanes into `fastvector<Entity*>` storage.
   */
  void LoadFastVectorEntityPointer(
    gpg::ReadArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef* ownerRef
  )
  {
    if (!archive || objectPtr == 0) {
      return;
    }

    auto& vec = *static_cast<gpg::core::FastVectorInline<moho::Entity*>*>(objectPtr);

    unsigned int count = 0;
    archive->ReadUInt(&count);

    moho::Entity* fill = nullptr;
    vec.resize(count, fill);

    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    for (unsigned int i = 0; i < count; ++i) {
      const gpg::TrackedPointerInfo tracked = gpg::ReadRawPointer(archive, owner);
      if (!tracked.object) {
        vec[i] = nullptr;
        continue;
      }

      gpg::RRef source{};
      source.mObj = tracked.object;
      source.mType = tracked.type;

      const gpg::RRef upcast = gpg::REF_UpcastPtr(source, gpg::RTypeOf<moho::Entity>());
      if (upcast.mObj) {
        vec[i] = static_cast<moho::Entity*>(upcast.mObj);
        continue;
      }

      const char* const expected = gpg::RTypeOf<moho::Entity>() ? gpg::RTypeOf<moho::Entity>()->GetName() : "Entity";
      const char* const actual = source.GetTypeName();
      const fa::string message = gpg::STR_Printf(
        "Error detected in archive: expected a pointer to an object of type \"%s\" but got an object of type \"%s\" "
        "instead",
        expected ? expected : "Entity",
        actual ? actual : "null"
      );
      throw gpg::SerializationError(message.c_str());
    }
  }

  /**
   * Serializes tracked `Entity*` pointer lanes from `fastvector<Entity*>` storage.
   */
  void SaveFastVectorEntityPointer(
    gpg::WriteArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef* ownerRef
  )
  {
    if (!archive || objectPtr == 0) {
      return;
    }

    const auto& vec = *static_cast<const gpg::fastvector<moho::Entity*>*>(objectPtr);

    const unsigned int count = static_cast<unsigned int>(vec.size());
    archive->WriteUInt(count);

    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    for (unsigned int i = 0; i < count; ++i) {
      const gpg::RRef objectRef = MakeEntityObjectRef(vec[i]);
      gpg::WriteRawPointer(archive, objectRef, gpg::TrackedPointerState::Unowned, owner);
    }
  }

  /**
   * Resizes one `fastvector<Entity*>` runtime lane and fills appended slots
   * with the caller-provided item pointer.
   */
  void ResizeFastVectorEntityPointers(
    const unsigned int newSize,
    moho::Entity* const* fillItem,
    gpg::core::FastVectorInline<moho::Entity*>& vec
  )
  {
    moho::Entity* const fill = fillItem ? *fillItem : nullptr;
    vec.resize(newSize, fill);
  }

  struct EntityFastVectorReflectionBootstrap
  {
    EntityFastVectorReflectionBootstrap()
    {
      (void)moho::register_WeakPtr_Entity_Type();
      (void)moho::register_VectorEntityPtr_Type();
      (void)moho::register_FastVectorEntityPtrType();
    }
  };

  [[maybe_unused]] EntityFastVectorReflectionBootstrap gEntityFastVectorReflectionBootstrap;
} // namespace

namespace moho
{
  void WeakPtr_Entity::Deserialize(
    gpg::ReadArchive* const archive,
    void* const objectPtr,
    int,
    gpg::RRef* ownerRef
  )
  {
    LoadWeakPtrEntity(archive, objectPtr, 0, ownerRef);
  }

  void WeakPtr_Entity::Serialize(
    gpg::WriteArchive* const archive,
    void* const objectPtr,
    int,
    gpg::RRef* ownerRef
  )
  {
    SaveWeakPtrEntity(archive, objectPtr, 0, ownerRef);
  }

  /**
   * Builds `WeakPtr<Entity>` once and returns it.
   */
  const char* RWeakPtrType<Entity>::GetName() const
  {
    static const fa::string sName = gpg::STR_Printf("WeakPtr<%s>", gpg::RTypeOf<moho::Entity>()->GetName());
    return sName.c_str();
  }

  fa::string RWeakPtrType<Entity>::GetLexical(
    const gpg::RRef& ref
  ) const
  {
    auto* const weak = static_cast<const WeakPtrEntity*>(ref.mObj);
    if (!weak || !weak->HasValue()) {
      return fa::string("NULL");
    }

    const gpg::RRef pointeeRef = MakeEntityObjectRef(weak->GetObjectPtr());
    if (!pointeeRef.mObj) {
      return fa::string("NULL");
    }

    const fa::string inner = pointeeRef.GetLexical();
    return gpg::STR_Printf("[%s]", inner.c_str());
  }

  const gpg::RIndexed* RWeakPtrType<Entity>::IsIndexed() const
  {
    return this;
  }

  const gpg::RIndexed* RWeakPtrType<Entity>::IsPointer() const
  {
    return this;
  }

  void RWeakPtrType<Entity>::Init()
  {
    size_ = sizeof(WeakPtrEntity);
    version_ = 1;
    serLoadFunc_ = &WeakPtr_Entity::Deserialize;
    serSaveFunc_ = &WeakPtr_Entity::Serialize;
  }

  gpg::RRef RWeakPtrType<Entity>::SubscriptIndex(
    void* obj,
    const int ind
  ) const
  {
    GPG_ASSERT(ind == 0);

    auto* const weak = static_cast<WeakPtrEntity*>(obj);
    return MakeEntityObjectRef(weak ? weak->GetObjectPtr() : nullptr);
  }

  size_t RWeakPtrType<Entity>::GetCount(
    void* obj
  ) const
  {
    auto* const weak = static_cast<WeakPtrEntity*>(obj);
    return (weak && weak->HasValue()) ? 1u : 0u;
  }

  /**
   * Constructs and preregisters RTTI for `WeakPtr<Entity>`.
   */
  gpg::RType* register_WeakPtr_Entity_Type_00()
  {
    WeakPtrEntityType* const type = AcquireWeakPtrEntityType();
    gpg::PreRegisterRType(typeid(WeakPtrEntity), type);
    return type;
  }

  /**
   * Registers `WeakPtr<Entity>` reflection.
   */
  void register_WeakPtr_Entity_Type()
  {
    (void)register_WeakPtr_Entity_Type_00();
  }
} // namespace moho

namespace gpg
{
  RVectorType<moho::Entity*>::~RVectorType() = default;

  /**
   * Builds `vector<Entity *>` once from the `Entity*` pointer type and
   * returns it.
   */
  const char* RVectorType<moho::Entity*>::GetName() const
  {
    static const fa::string sName = gpg::STR_Printf("vector<%s>", moho::Entity::GetPointerType()->GetName());
    return sName.c_str();
  }

  fa::string RVectorType<moho::Entity*>::GetLexical(
    const gpg::RRef& ref
  ) const
  {
    const fa::string base = gpg::RType::GetLexical(ref);
    return gpg::STR_Printf("%s, size=%d", base.c_str(), static_cast<int>(GetCount(ref.mObj)));
  }

  const gpg::RIndexed* RVectorType<moho::Entity*>::IsIndexed() const
  {
    return this;
  }

  void RVectorType<moho::Entity*>::Init()
  {
    size_ = sizeof(EntityPtrVector);
    version_ = 1;
    serLoadFunc_ = &LoadEntityPointerVector;
    serSaveFunc_ = &SaveEntityPointerVector;
  }

  gpg::RRef RVectorType<moho::Entity*>::SubscriptIndex(
    void* obj,
    const int ind
  ) const
  {
    auto* const storage = static_cast<EntityPtrVector*>(obj);
    GPG_ASSERT(storage != nullptr);
    GPG_ASSERT(ind >= 0);
    GPG_ASSERT(storage != nullptr && static_cast<std::size_t>(ind) < GetCount(obj));

    if (!storage || ind < 0 || static_cast<std::size_t>(ind) >= GetCount(obj)) {
      return MakeEntityPointerSlotRef(nullptr);
    }

    return MakeEntityPointerSlotRef(&(*storage)[static_cast<std::size_t>(ind)]);
  }

  size_t RVectorType<moho::Entity*>::GetCount(
    void* obj
  ) const
  {
    if (!obj) {
      return 0u;
    }

    return static_cast<const EntityPtrVector*>(obj)->size();
  }

  void RVectorType<moho::Entity*>::SetCount(
    void* obj,
    const int count
  ) const
  {
    auto* const storage = static_cast<EntityPtrVector*>(obj);
    GPG_ASSERT(storage != nullptr);
    GPG_ASSERT(count >= 0);
    if (!storage || count < 0) {
      return;
    }

    storage->resize(static_cast<std::size_t>(count), nullptr);
  }

  RFastVectorType<moho::Entity*>::~RFastVectorType() = default;

  /**
   * Builds `fastvector<Entity *>` once from the `Entity*` pointer type and
   * returns it.
   */
  const char* RFastVectorType<moho::Entity*>::GetName() const
  {
    static const fa::string sName = gpg::STR_Printf("fastvector<%s>", moho::Entity::GetPointerType()->GetName());
    return sName.c_str();
  }

  /**
   * Formats inherited lexical text and appends current fastvector element count.
   */
  fa::string RFastVectorType<moho::Entity*>::GetLexical(
    const gpg::RRef& ref
  ) const
  {
    const fa::string base = gpg::RType::GetLexical(ref);
    return gpg::STR_Printf("%s, size=%d", base.c_str(), static_cast<int>(GetCount(ref.mObj)));
  }

  const gpg::RIndexed* RFastVectorType<moho::Entity*>::IsIndexed() const
  {
    return this;
  }

  void RFastVectorType<moho::Entity*>::Init()
  {
    SCFA_LAYOUT_ASSERT(
      sizeof(gpg::core::FastVectorInline<moho::Entity*>) == 0x10,
      "gpg::core::FastVectorInline<moho::Entity*> is 0x10 bytes on x86"
    );
    size_ = sizeof(gpg::core::FastVectorInline<moho::Entity*>);
    version_ = 1;
    serLoadFunc_ = &LoadFastVectorEntityPointer;
    serSaveFunc_ = &SaveFastVectorEntityPointer;
  }

  gpg::RRef RFastVectorType<moho::Entity*>::SubscriptIndex(
    void* obj,
    const int ind
  ) const
  {
    if (!obj) {
      return MakeEntityPointerSlotRef(nullptr);
    }

    auto& vec = *static_cast<gpg::core::FastVectorInline<moho::Entity*>*>(obj);
    GPG_ASSERT(ind >= 0);
    GPG_ASSERT(static_cast<std::size_t>(ind) < GetCount(obj));
    if (vec.Data() == nullptr || ind < 0 || static_cast<std::size_t>(ind) >= GetCount(obj)) {
      return MakeEntityPointerSlotRef(nullptr);
    }

    return MakeEntityPointerSlotRef(vec.Data() + ind);
  }

  size_t RFastVectorType<moho::Entity*>::GetCount(
    void* obj
  ) const
  {
    if (!obj) {
      return 0u;
    }

    const auto& vec = *static_cast<const gpg::fastvector<moho::Entity*>*>(obj);
    return vec.size();
  }

  void RFastVectorType<moho::Entity*>::SetCount(
    void* obj,
    const int count
  ) const
  {
    GPG_ASSERT(obj != nullptr);
    GPG_ASSERT(count >= 0);
    if (!obj || count < 0) {
      return;
    }

    auto& vec = *static_cast<gpg::core::FastVectorInline<moho::Entity*>*>(obj);
    moho::Entity* fill = nullptr;
    ResizeFastVectorEntityPointers(static_cast<unsigned int>(count), &fill, vec);
  }
} // namespace gpg

namespace moho
{
  /**
   * Constructs and preregisters RTTI for `vector<Entity*>`.
   */
  gpg::RType* register_VectorEntityPtr_Type_00()
  {
    EntityPtrVectorType* const type = AcquireEntityPtrVectorType();
    gpg::PreRegisterRType(typeid(fa::vector<Entity*>), type);
    return type;
  }

  /**
   * Registers `vector<Entity*>` reflection.
   */
  void register_VectorEntityPtr_Type()
  {
    (void)register_VectorEntityPtr_Type_00();
  }

  /**
   * Constructs and preregisters RTTI for `fastvector<Entity*>`.
   */
  gpg::RType* register_FastVectorEntityPtrType_00()
  {
    EntityPtrFastVectorType* const type = AcquireEntityPtrFastVectorType();
    gpg::PreRegisterRType(typeid(gpg::fastvector<Entity*>), type);
    return type;
  }

  /**
   * Registers `fastvector<Entity*>` reflection.
   */
  void register_FastVectorEntityPtrType()
  {
    (void)register_FastVectorEntityPtrType_00();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_WeakPtr_Entity_Type_00_d52ccd,
  moho::register_WeakPtr_Entity_Type_00
)
GPG_PREREGISTER_INIT(
  register_VectorEntityPtr_Type_00_d52ccd,
  moho::register_VectorEntityPtr_Type_00
)
GPG_PREREGISTER_INIT(
  register_FastVectorEntityPtrType_00_d52ccd,
  moho::register_FastVectorEntityPtrType_00
)
