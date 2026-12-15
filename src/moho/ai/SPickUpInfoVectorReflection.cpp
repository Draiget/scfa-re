// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ai/SPickUpInfoVectorReflection.h"

#include <cstddef>
#include <cstdlib>
#include <cstdint>
#include <new>
#include <typeinfo>

#include "gpg/core/containers/String.h"
#include "legacy/containers/Vector.h"
#include "moho/ai/SPickUpInfo.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{

  [[nodiscard]] gpg::RVectorType_SPickUpInfo& AcquireSPickUpInfoVectorType()
  {
    static gpg::RVectorType_SPickUpInfo sInstance;
    return sInstance;
  }

  struct SPickUpInfoVectorReflectionBootstrap
  {
    SPickUpInfoVectorReflectionBootstrap()
    {
      (void)moho::register_VectorSPickUpInfoType();
    }
  };

  SPickUpInfoVectorReflectionBootstrap gSPickUpInfoVectorReflectionBootstrap;
} // namespace

/**
 * Builds and caches lexical reflection name `vector<element>` for
 * `vector<moho::SPickUpInfo>`.
 */
const char* gpg::RVectorType_SPickUpInfo::GetName() const
{
  static const fa::string sName = gpg::STR_Printf("vector<%s>", gpg::RTypeOf<moho::SPickUpInfo>()->GetName());
  return sName.c_str();
}

/**
 * Returns base lexical text plus reflected vector size for one
 * `vector<moho::SPickUpInfo>` instance.
 */
fa::string gpg::RVectorType_SPickUpInfo::GetLexical(
  const gpg::RRef& ref
) const
{
  const fa::string base = gpg::RType::GetLexical(ref);
  return gpg::STR_Printf("%s, size=%d", base.c_str(), static_cast<int>(GetCount(ref.mObj)));
}

const gpg::RIndexed* gpg::RVectorType_SPickUpInfo::IsIndexed() const
{
  return this;
}

/**
 * Records the element byte-size (16 = sizeof(vector<SPickUpInfo>)), version 1, and installs the reflected element
 * (de)serialize callbacks (`serLoadFunc_ = &SerLoad`, `serSaveFunc_ = &SerSave`).
 */
void gpg::RVectorType_SPickUpInfo::Init()
{
  size_ = sizeof(fa::vector<moho::SPickUpInfo>);
  version_ = 1;
  serLoadFunc_ = &RVectorType_SPickUpInfo::SerLoad;
  serSaveFunc_ = &RVectorType_SPickUpInfo::SerSave;
}

/**
 * Reads the count, `reserve`s a staging vector, then per element reads one `SPickUpInfo` into a temporary under an
 * empty owner and `push_back`s it; the temporary's `WeakPtr<Unit>` unlinks itself.
 */
void gpg::RVectorType_SPickUpInfo::SerLoad(
  gpg::ReadArchive* const archive,
  void* const objectPtr,
  const int,
  gpg::RRef* const
)
{
  auto& storage = *static_cast<fa::vector<moho::SPickUpInfo>*>(objectPtr);

  unsigned int count = 0u;
  archive->ReadUInt(&count);

  fa::vector<moho::SPickUpInfo> loaded;
  loaded.reserve(count);
  for (unsigned int i = 0u; i < count; ++i) {
    moho::SPickUpInfo element;
    archive->Read(gpg::RTypeOf<moho::SPickUpInfo>(), &element, gpg::RRef{});
    loaded.push_back(element);
  }

  storage.swap(loaded);
}

/**
 * Writes the count, then each element through the reflected `SPickUpInfo` type with the caller's owner, re-reading
 * `begin()` per element. Nothing is null-tested.
 */
void gpg::RVectorType_SPickUpInfo::SerSave(
  gpg::WriteArchive* const archive,
  void* const objectPtr,
  const int,
  gpg::RRef* const ownerRef
)
{
  const auto& storage = *static_cast<const fa::vector<moho::SPickUpInfo>*>(objectPtr);
  const unsigned int count = static_cast<unsigned int>(storage.size());
  archive->WriteUInt(count);
  for (unsigned int i = 0u; i < count; ++i) {
    archive->Write(gpg::RTypeOf<moho::SPickUpInfo>(), &storage[i], *ownerRef);
  }
}

/**
 * Wraps `&vec[ind]` (a `moho::SPickUpInfo*` slot at stride 12) as one
 * `gpg::RRef_SPickUpInfo` reference.
 */
gpg::RRef gpg::RVectorType_SPickUpInfo::SubscriptIndex(
  void* const obj,
  const int ind
) const
{
  gpg::RRef out{};

  auto* const storage = static_cast<fa::vector<moho::SPickUpInfo>*>(obj);
  if (!storage || ind < 0 || static_cast<std::size_t>(ind) >= storage->size()) {
    return out;
  }

  gpg::RRef_SPickUpInfo(&out, &(*storage)[static_cast<std::size_t>(ind)]);
  return out;
}

/**
 * Returns the vector element count `(last_ - first_) / sizeof(SPickUpInfo)`.
 */
size_t gpg::RVectorType_SPickUpInfo::GetCount(
  void* const obj
) const
{
  const auto* const storage = static_cast<const fa::vector<moho::SPickUpInfo>*>(obj);
  return storage ? storage->size() : 0u;
}

/**
 * `resize(count, SPickUpInfo())`: the default entry is built on the stack as
 * the by-value fill argument. Nothing is null-tested.
 */
void gpg::RVectorType_SPickUpInfo::SetCount(
  void* const obj,
  const int count
) const
{
  static_cast<fa::vector<moho::SPickUpInfo>*>(obj)->resize(static_cast<std::size_t>(count), moho::SPickUpInfo());
}

/**
 * Constructs/preregisters RTTI metadata for the intrusive-weak `vector<moho::SPickUpInfo>` reflected descriptor global
 * and preregisters it under `typeid(vector<moho::SPickUpInfo>)`.
 */
gpg::RType* moho::preregister_VectorSPickUpInfoType()
{
  auto* const typeInfo = &AcquireSPickUpInfoVectorType();
  gpg::PreRegisterRType(typeid(fa::vector<moho::SPickUpInfo>), typeInfo);
  return typeInfo;
}

/**
 * Runs the vector<SPickUpInfo> preregistration at process static-init and registers the descriptor teardown with
 * `atexit`.
 */
void moho::register_VectorSPickUpInfoType()
{
  (void)preregister_VectorSPickUpInfoType();
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  preregister_VectorSPickUpInfoType_37b846,
  moho::preregister_VectorSPickUpInfoType
)
GPG_PREREGISTER_INIT(
  register_VectorSPickUpInfoType_37b846,
  moho::register_VectorSPickUpInfoType
)
