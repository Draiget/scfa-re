// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/sim/ArmyUnitSetVectorReflection.h"
#include "gpg/core/reflection/Reflection.h"

#include <cstdlib>
#include <new>
#include <typeinfo>
#include <utility>

#include "gpg/core/containers/String.h"
#include "gpg/core/utils/Global.h"
#include "gpg/core/reflection/StaticInitPhase.h"
#include "moho/entity/Entity.h"
#include "moho/unit/core/Unit.h"

namespace
{
  using EntitySetVector = fa::vector<moho::EntitySetTemplate<moho::Unit>>;
  using EntitySetVectorType = gpg::RVectorType<moho::EntitySetTemplate<moho::Unit>>;

  [[nodiscard]] EntitySetVectorType* AcquireEntitySetVectorType()
  {
    static EntitySetVectorType sInstance;
    return &sInstance;
  }

  [[nodiscard, maybe_unused]] gpg::RType* ResolveEntitySetTemplateUnitType()
  {
    // UnitSetTypeInfo pre-registers this descriptor under
    // typeid(EntitySetTemplate<Unit>).
    return gpg::LookupRType(typeid(moho::EntitySetTemplate<moho::Unit>));
  }

  struct EntitySetTemplateUnitVectorTypeBootstrap
  {
    EntitySetTemplateUnitVectorTypeBootstrap()
    {
      (void)moho::register_EntitySetTemplateUnitVectorTypeStartup();
    }
  };

  EntitySetTemplateUnitVectorTypeBootstrap gEntitySetTemplateUnitVectorTypeBootstrap;
} // namespace

/** Builds one reflected reference for `EntitySetTemplate<Unit>`. */
gpg::RRef* gpg::MakeUnitSetDerivedRef(
  gpg::RRef* const outRef,
  moho::EntitySetTemplate<moho::Unit>* const value
)
{
  if (outRef == nullptr) {
    return nullptr;
  }

  *outRef = gpg::MakeDerivedRef(value, gpg::RTypeOf<moho::EntitySetTemplate<moho::Unit>>());
  return outRef;
}

gpg::RType* gpg::ResolveEntitySetTemplateUnitVectorType()
{
  return moho::register_EntitySetTemplateUnitVectorType();
}

/**
 * Tears down one `RVectorType<EntitySetTemplate<Unit>>` descriptor and
 * releases inherited `gpg::RType` reflection storage lanes.
 */
gpg::RVectorType<moho::EntitySetTemplate<moho::Unit>>::~RVectorType() = default;

/**
 * Builds `vector<EntitySetTemplate<Unit>>` once, through the shared
 * `EntitySetTemplate<Unit>::sType` cache, and returns it.
 */
const char* gpg::RVectorType<moho::EntitySetTemplate<moho::Unit>>::GetName() const
{
  static const fa::string sName =
    gpg::STR_Printf("vector<%s>", gpg::RTypeOf<moho::EntitySetTemplate<moho::Unit>>()->GetName());
  return sName.c_str();
}

/**
 * Appends the element count to the base `RType::GetLexical` text.
 */
fa::string gpg::RVectorType<moho::EntitySetTemplate<moho::Unit>>::GetLexical(
  const gpg::RRef& ref
) const
{
  const fa::string base = gpg::RType::GetLexical(ref);
  return gpg::STR_Printf("%s, size=%d", base.c_str(), static_cast<int>(GetCount(ref.mObj)));
}

const gpg::RIndexed* gpg::RVectorType<moho::EntitySetTemplate<moho::Unit>>::IsIndexed() const
{
  return this;
}

void gpg::RVectorType<moho::EntitySetTemplate<moho::Unit>>::Init()
{
  size_ = sizeof(EntitySetVector);
  version_ = 1;
  serLoadFunc_ = &SerLoad;
  serSaveFunc_ = &SerSave;
}

void gpg::RVectorType<moho::EntitySetTemplate<moho::Unit>>::SerLoad(
  ReadArchive* const archive,
  void* const objectPtr,
  const int,
  RRef* const
)
{
  auto* const storage = static_cast<EntitySetVector*>(objectPtr);
  unsigned int count = 0;
  archive->ReadUInt(&count);

  EntitySetVector loaded;
  loaded.reserve(count);
  const RRef owner{};
  for (unsigned int index = 0; index < count; ++index) {
    moho::EntitySetTemplate<moho::Unit> element;
    archive->Read(gpg::RTypeOf<moho::EntitySetTemplate<moho::Unit>>(), &element, owner);
    loaded.push_back(element);
  }
  storage->swap(loaded);
}

void gpg::RVectorType<moho::EntitySetTemplate<moho::Unit>>::SerSave(
  WriteArchive* const archive,
  void* const objectPtr,
  const int,
  RRef* const ownerRef
)
{
  const auto* const storage = static_cast<const EntitySetVector*>(objectPtr);
  archive->WriteUInt(static_cast<unsigned int>(storage->size()));
  for (const auto& element : *storage) {
    archive->Write(gpg::RTypeOf<moho::EntitySetTemplate<moho::Unit>>(), &element, *ownerRef);
  }
}

gpg::RRef gpg::RVectorType<moho::EntitySetTemplate<moho::Unit>>::SubscriptIndex(
  void* const obj,
  const int ind
) const
{
  auto* const storage = static_cast<EntitySetVector*>(obj);
  GPG_ASSERT(storage != nullptr);
  GPG_ASSERT(ind >= 0);
  GPG_ASSERT(static_cast<std::size_t>(ind) < storage->size());

  gpg::RRef out{};
  gpg::MakeUnitSetDerivedRef(&out, nullptr);
  if (storage == nullptr || ind < 0 || static_cast<std::size_t>(ind) >= storage->size()) {
    return out;
  }

  gpg::MakeUnitSetDerivedRef(&out, &(*storage)[static_cast<std::size_t>(ind)]);
  return out;
}

size_t gpg::RVectorType<moho::EntitySetTemplate<moho::Unit>>::GetCount(
  void* const obj
) const
{
  const auto* const storage = static_cast<const EntitySetVector*>(obj);
  return storage ? storage->size() : 0u;
}

void gpg::RVectorType<moho::EntitySetTemplate<moho::Unit>>::SetCount(
  void* const obj,
  const int count
) const
{
  auto* const storage = static_cast<EntitySetVector*>(obj);
  GPG_ASSERT(storage != nullptr);
  GPG_ASSERT(count >= 0);
  if (storage == nullptr || count < 0) {
    return;
  }

  storage->resize(static_cast<std::size_t>(count));
}

/**
 * Constructs/preregisters RTTI for `vector<EntitySetTemplate<Unit>>`.
 */
gpg::RType* moho::register_EntitySetTemplateUnitVectorType()
{
  EntitySetVectorType* const type = AcquireEntitySetVectorType();
  gpg::PreRegisterRType(typeid(fa::vector<moho::EntitySetTemplate<moho::Unit>>), type);
  return type;
}

/**
 * Registers `vector<EntitySetTemplate<Unit>>` reflection.
 */
void moho::register_EntitySetTemplateUnitVectorTypeStartup()
{
  (void)register_EntitySetTemplateUnitVectorType();
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_EntitySetTemplateUnitVectorType_50022b,
  moho::register_EntitySetTemplateUnitVectorType
)
