// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/serialization/SBlackListInfoVectorReflection.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "gpg/core/containers/String.h"
#include "gpg/core/utils/Global.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using SBlackListInfoVectorType = gpg::RVectorType<moho::SBlackListInfo>;

  [[nodiscard]] SBlackListInfoVectorType* AcquireSBlackListInfoVectorType()
  {
    static SBlackListInfoVectorType sInstance;
    return &sInstance;
  }

  /** `vector<SBlackListInfo>`'s load callback. */
  void LoadSBlackListInfoVector(
    gpg::ReadArchive* const archive,
    void* const objectPtr,
    int,
    gpg::RRef*
  )
  {
    auto& storage = *static_cast<fa::vector<moho::SBlackListInfo>*>(objectPtr);

    unsigned int count = 0;
    archive->ReadUInt(&count);

    fa::vector<moho::SBlackListInfo> loaded;
    loaded.reserve(count);
    for (unsigned int i = 0; i < count; ++i) {
      moho::SBlackListInfo element;
      archive->Read(gpg::RTypeOf<moho::SBlackListInfo>(), &element, gpg::RRef{});
      loaded.push_back(element);
    }

    storage.swap(loaded);
  }

  /**
   * `vector<SBlackListInfo>`'s save callback: the count, then each element through the reflected `SBlackListInfo` type
   * with the caller's owner. Nothing is null-tested.
   */
  void SaveSBlackListInfoVector(
    gpg::WriteArchive* const archive,
    void* const objectPtr,
    int,
    gpg::RRef* const ownerRef
  )
  {
    const auto& storage = *static_cast<const fa::vector<moho::SBlackListInfo>*>(objectPtr);
    const unsigned int count = static_cast<unsigned int>(storage.size());
    archive->WriteUInt(count);
    for (unsigned int i = 0; i < count; ++i) {
      archive->Write(gpg::RTypeOf<moho::SBlackListInfo>(), &storage[i], *ownerRef);
    }
  }

  struct SBlackListInfoVectorReflectionBootstrap
  {
    SBlackListInfoVectorReflectionBootstrap()
    {
      moho::register_SBlackListInfoVectorType();
    }
  };

  SBlackListInfoVectorReflectionBootstrap gSBlackListInfoVectorReflectionBootstrap;
} // namespace

namespace moho
{
  gpg::RType* SBlackListInfo::sType = nullptr;

  gpg::RType* SBlackListInfo::StaticGetClass()
  {
    return gpg::RTypeOf<moho::SBlackListInfo>();
  }
} // namespace moho

gpg::RRef* gpg::RRef_SBlackListInfo(
  gpg::RRef* const outRef,
  moho::SBlackListInfo* const value
)
{
  if (!outRef) {
    return nullptr;
  }

  outRef->mObj = value;
  outRef->mType = gpg::RTypeOf<moho::SBlackListInfo>();
  return outRef;
}

gpg::RVectorType<moho::SBlackListInfo>::~RVectorType() = default;

/**
 * Builds `vector<SBlackListInfo>` once and returns it.
 */
const char* gpg::RVectorType<moho::SBlackListInfo>::GetName() const
{
  static const fa::string sName = gpg::STR_Printf("vector<%s>", gpg::RTypeOf<moho::SBlackListInfo>()->GetName());
  return sName.c_str();
}

fa::string gpg::RVectorType<moho::SBlackListInfo>::GetLexical(
  const gpg::RRef& ref
) const
{
  const fa::string base = gpg::RType::GetLexical(ref);
  return gpg::STR_Printf("%s, size=%d", base.c_str(), static_cast<int>(GetCount(ref.mObj)));
}

const gpg::RIndexed* gpg::RVectorType<moho::SBlackListInfo>::IsIndexed() const
{
  return this;
}

void gpg::RVectorType<moho::SBlackListInfo>::Init()
{
  SCFA_LAYOUT_ASSERT(
    sizeof(fa::vector<moho::SBlackListInfo>) == 0x10, "fa::vector<moho::SBlackListInfo> is 0x10 bytes on x86"
  );
  size_ = sizeof(fa::vector<moho::SBlackListInfo>);
  version_ = 1;
  serLoadFunc_ = &LoadSBlackListInfoVector;
  serSaveFunc_ = &SaveSBlackListInfoVector;
}

gpg::RRef gpg::RVectorType<moho::SBlackListInfo>::SubscriptIndex(
  void* const obj,
  const int ind
) const
{
  auto* const storage = static_cast<fa::vector<moho::SBlackListInfo>*>(obj);
  GPG_ASSERT(storage != nullptr);
  GPG_ASSERT(ind >= 0);
  GPG_ASSERT(storage != nullptr && static_cast<std::size_t>(ind) < storage->size());

  gpg::RRef out{};
  gpg::RRef_SBlackListInfo(&out, nullptr);
  if (!storage || ind < 0 || static_cast<std::size_t>(ind) >= storage->size()) {
    return out;
  }

  gpg::RRef_SBlackListInfo(&out, &(*storage)[static_cast<std::size_t>(ind)]);
  return out;
}

size_t gpg::RVectorType<moho::SBlackListInfo>::GetCount(
  void* const obj
) const
{
  if (!obj) {
    return 0u;
  }

  return static_cast<const fa::vector<moho::SBlackListInfo>*>(obj)->size();
}

/**
 * `resize(count, SBlackListInfo())`, the default entry built on the stack as
 * the by-value fill argument. Nothing is null-tested.
 */
void gpg::RVectorType<moho::SBlackListInfo>::SetCount(
  void* const obj,
  const int count
) const
{
  static_cast<fa::vector<moho::SBlackListInfo>*>(obj)->resize(static_cast<std::size_t>(count), moho::SBlackListInfo());
}

/**
 * Constructs/preregisters RTTI for `vector<SBlackListInfo>`.
 */
gpg::RType* moho::register_SBlackListInfoVectorType_00()
{
  SBlackListInfoVectorType* const type = AcquireSBlackListInfoVectorType();
  gpg::PreRegisterRType(typeid(fa::vector<moho::SBlackListInfo>), type);
  return type;
}

/**
 * Registers `vector<SBlackListInfo>` reflection.
 */
void moho::register_SBlackListInfoVectorType()
{
  (void)register_SBlackListInfoVectorType_00();
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_SBlackListInfoVectorType_00_ca9d53,
  moho::register_SBlackListInfoVectorType_00
)
