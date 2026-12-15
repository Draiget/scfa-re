// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/entity/EntityCategorySetVectorReflection.h"

#include <typeinfo>
#include <utility>

#include "gpg/core/containers/String.h"
#include "gpg/core/utils/Global.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using EntityCategorySetVector = fa::vector<moho::EntityCategorySet>;
  using EntityCategorySetVectorType = gpg::RVectorType<moho::EntityCategorySet>;

  [[nodiscard]] EntityCategorySetVectorType* AcquireEntityCategorySetVectorType()
  {
    static EntityCategorySetVectorType sInstance;
    return &sInstance;
  }

  /** Loads a `vector<EntityCategorySet>` payload and replaces destination storage. */
  void LoadEntityCategorySetVector(
    gpg::ReadArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef* ownerRef
  )
  {
    auto* const storage = static_cast<EntityCategorySetVector*>(objectPtr);
    GPG_ASSERT(archive != nullptr);
    GPG_ASSERT(storage != nullptr);
    if (!archive || !storage) {
      return;
    }

    unsigned int count = 0;
    archive->ReadUInt(&count);

    EntityCategorySetVector loaded{};
    const std::size_t targetCount = static_cast<std::size_t>(count);
    if (targetCount > 0u) {
      // Pre-grow the destination so each slot exists as a constructed
      // EntityCategorySet before archive deserialization writes into it.
      // reserve() has already sized capacity to exactly targetCount, so the
      // resize takes _Insert_n's in-place branch and does not reallocate.
      loaded.reserve(targetCount);
      loaded.resize(targetCount, moho::EntityCategorySet{});
    }

    gpg::RType* const elementType = gpg::RTypeOf<moho::EntityCategorySet>();
    if (!elementType) {
      *storage = std::move(loaded);
      return;
    }

    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    for (unsigned int i = 0; i < count; ++i) {
      archive->Read(elementType, &loaded[static_cast<std::size_t>(i)], owner);
    }

    *storage = std::move(loaded);
  }

  /**
   * Writes a `vector<EntityCategorySet>` payload element-by-element.
   */
  void SaveEntityCategorySetVector(
    gpg::WriteArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef* ownerRef
  )
  {
    auto* const storage = static_cast<const EntityCategorySetVector*>(objectPtr);
    GPG_ASSERT(archive != nullptr);
    GPG_ASSERT(storage != nullptr);
    if (!archive || !storage) {
      return;
    }

    gpg::RType* const elementType = gpg::RTypeOf<moho::EntityCategorySet>();
    if (!elementType) {
      return;
    }

    const unsigned int count = static_cast<unsigned int>(storage->size());
    archive->WriteUInt(count);

    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    for (unsigned int i = 0; i < count; ++i) {
      archive->Write(elementType, &(*storage)[static_cast<std::size_t>(i)], owner);
    }
  }

  struct EntityCategorySetVectorReflectionBootstrap
  {
    EntityCategorySetVectorReflectionBootstrap()
    {
      (void)moho::register_EntityCategorySetVectorTypeStartup();
    }
  };

  EntityCategorySetVectorReflectionBootstrap gEntityCategorySetVectorReflectionBootstrap;
} // namespace

gpg::RVectorType<moho::EntityCategorySet>::~RVectorType() = default;

/**
 * Builds `vector<EntityCategorySet>` once and returns it.
 */
const char* gpg::RVectorType<moho::EntityCategorySet>::GetName() const
{
  static const fa::string sName = gpg::STR_Printf("vector<%s>", gpg::RTypeOf<moho::EntityCategorySet>()->GetName());
  return sName.c_str();
}

fa::string gpg::RVectorType<moho::EntityCategorySet>::GetLexical(
  const gpg::RRef& ref
) const
{
  const fa::string base = gpg::RType::GetLexical(ref);
  return gpg::STR_Printf("%s, size=%d", base.c_str(), static_cast<int>(GetCount(ref.mObj)));
}

const gpg::RIndexed* gpg::RVectorType<moho::EntityCategorySet>::IsIndexed() const
{
  return this;
}

void gpg::RVectorType<moho::EntityCategorySet>::Init()
{
  SCFA_LAYOUT_ASSERT(
    sizeof(fa::vector<moho::EntityCategorySet>) == 0x10, "fa::vector<moho::EntityCategorySet> is 0x10 bytes on x86"
  );
  size_ = sizeof(fa::vector<moho::EntityCategorySet>);
  version_ = 1;
  serLoadFunc_ = &LoadEntityCategorySetVector;
  serSaveFunc_ = &SaveEntityCategorySetVector;
}

gpg::RRef gpg::RVectorType<moho::EntityCategorySet>::SubscriptIndex(
  void* const obj,
  const int ind
) const
{
  auto* const storage = static_cast<EntityCategorySetVector*>(obj);
  GPG_ASSERT(storage != nullptr);
  GPG_ASSERT(ind >= 0);
  GPG_ASSERT(storage != nullptr && static_cast<std::size_t>(ind) < GetCount(obj));

  gpg::RRef out{};
  out.mType = gpg::RTypeOf<moho::EntityCategorySet>();
  if (!storage || ind < 0 || static_cast<std::size_t>(ind) >= GetCount(obj)) {
    return out;
  }

  out.mObj = &(*storage)[static_cast<std::size_t>(ind)];
  return out;
}

size_t gpg::RVectorType<moho::EntityCategorySet>::GetCount(
  void* const obj
) const
{
  if (!obj) {
    return 0u;
  }

  return static_cast<const EntityCategorySetVector*>(obj)->size();
}

void gpg::RVectorType<moho::EntityCategorySet>::SetCount(
  void* const obj,
  const int count
) const
{
  auto* const storage = static_cast<EntityCategorySetVector*>(obj);
  GPG_ASSERT(storage != nullptr);
  GPG_ASSERT(count >= 0);
  if (!storage || count < 0) {
    return;
  }

  const moho::EntityCategorySet zeroFill{};
  // resize's growth path is `fa::vector<EntityCategorySet>::insert`.
  storage->resize(static_cast<std::size_t>(count), zeroFill);
}

/**
 * Constructs and preregisters RTTI for `vector<EntityCategorySet>`.
 */
gpg::RType* moho::register_EntityCategorySetVectorType()
{
  EntityCategorySetVectorType* const type = AcquireEntityCategorySetVectorType();
  gpg::PreRegisterRType(typeid(fa::vector<moho::EntityCategorySet>), type);
  return type;
}

/**
 * Registers `vector<EntityCategorySet>` reflection.
 */
void moho::register_EntityCategorySetVectorTypeStartup()
{
  (void)register_EntityCategorySetVectorType();
}

namespace
{
} // namespace

/**
 * Per-T canonical-template-helper binding for the engine-instantiated
 * `fa::vector<EntityCategorySet>::push_back(const&)` fast/slow-path body (40-byte element stride).
 */
void moho::PushBackEntityCategorySetVector(
  fa::vector<moho::EntityCategorySet>& destination,
  const moho::EntityCategorySet& value
)
{
  // push_back's capacity-full path is the single-value insert lane, which
  // tail-calls `fa::vector<EntityCategorySet>::_Insert_n`.
  destination.push_back(value);
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_EntityCategorySetVectorType_0692e8,
  moho::register_EntityCategorySetVectorType
)
