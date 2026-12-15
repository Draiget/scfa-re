// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/serialization/SSavedGameArmyInfoVectorReflection.h"

#include <typeinfo>

#include "gpg/core/containers/String.h"
#include "gpg/core/utils/Global.h"
#include "legacy/containers/Vector.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  [[nodiscard]] const gpg::RRef& NullOwnerRef()
  {
    static const gpg::RRef kNullOwner{nullptr, nullptr};
    return kNullOwner;
  }

  // Forward decls so the append grow-path can route through the
  // resize-with-fill helper below.
  void ResizeSavedGameArmyInfoVectorWithFill(
    fa::vector<moho::SSavedGameArmyInfo>& storage,
    std::size_t newSize,
    const moho::SSavedGameArmyInfo& fillValue
  );

  /**
   * Appends one deserialized `SSavedGameArmyInfo` row to the destination vector, growing backing storage when needed.
   * When the active run still has headroom the append reuses the existing backing buffer.
   */
  void AppendSavedGameArmyInfo(
    fa::vector<moho::SSavedGameArmyInfo>& destination,
    const moho::SSavedGameArmyInfo& value
  )
  {
    if (destination.size() < destination.capacity()) {
      destination.push_back(value);
      return;
    }

    ResizeSavedGameArmyInfoVectorWithFill(destination, destination.size() + 1u, value);
  }

  /**
   * Reads vector count, deserializes each SSavedGameArmyInfo element, and
   * replaces the destination vector.
   */
  void LoadSavedGameArmyInfoVector(
    gpg::ReadArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef*
  )
  {
    auto* const storage = static_cast<fa::vector<moho::SSavedGameArmyInfo>*>(objectPtr);
    GPG_ASSERT(archive != nullptr);
    GPG_ASSERT(storage != nullptr);
    if (!archive || !storage) {
      return;
    }

    unsigned int count = 0;
    archive->ReadUInt(&count);

    fa::vector<moho::SSavedGameArmyInfo> loaded{};
    loaded.reserve(static_cast<std::size_t>(count));

    gpg::RType* const elementType = moho::SSavedGameArmyInfo::StaticGetClass();
    for (unsigned int i = 0; i < count; ++i) {
      moho::SSavedGameArmyInfo loadedItem{};
      archive->Read(elementType, &loadedItem, NullOwnerRef());
      AppendSavedGameArmyInfo(loaded, loadedItem);
    }

    *storage = std::move(loaded);
  }

  /**
   * Resizes the destination vector to `newSize`. The per-element fill lane it
   * used is `fa::vector<T>::uninit_fill_n` and is cited there.
   */
  void ResizeSavedGameArmyInfoVectorWithFill(
    fa::vector<moho::SSavedGameArmyInfo>& storage,
    const std::size_t newSize,
    const moho::SSavedGameArmyInfo& fillValue
  )
  {
    if (newSize > storage.size()) {
      storage.reserve(newSize);
    }

    storage.resize(newSize, fillValue);
  }

  /**
   * Writes vector count and serializes each SSavedGameArmyInfo element.
   */
  void SaveSavedGameArmyInfoVector(
    gpg::WriteArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef* ownerRef
  )
  {
    auto* const storage = static_cast<fa::vector<moho::SSavedGameArmyInfo>*>(objectPtr);
    GPG_ASSERT(archive != nullptr);
    GPG_ASSERT(storage != nullptr);
    if (!archive || !storage) {
      return;
    }

    const unsigned int count = static_cast<unsigned int>(storage->size());
    archive->WriteUInt(count);

    gpg::RType* const elementType = moho::SSavedGameArmyInfo::StaticGetClass();
    const gpg::RRef owner = ownerRef ? *ownerRef : NullOwnerRef();
    for (unsigned int i = 0; i < count; ++i) {
      archive->Write(elementType, &(*storage)[static_cast<std::size_t>(i)], owner);
    }
  }

  /**
   * Builds one `gpg::RRef` payload for one `SSavedGameArmyInfo` lane and
   * writes the object/type pair to caller-provided output storage.
   */
  [[nodiscard]] gpg::RRef* BuildSavedGameArmyInfoRefLane(
    moho::SSavedGameArmyInfo* const value,
    gpg::RRef* const outRef
  )
  {
    gpg::RRef temp{};
    gpg::RRef_SSavedGameArmyInfo(&temp, value);
    outRef->mObj = temp.mObj;
    outRef->mType = temp.mType;
    return outRef;
  }

  gpg::RVectorType_SSavedGameArmyInfo gSavedGameArmyInfoVectorType;

  void EnsureSavedGameArmyInfoVectorRegistered()
  {
    static const bool kRegistered = []() {
      (void)gpg::preregister_SSavedGameArmyInfoVectorTypeStartup();
      return true;
    }();

    (void)kRegistered;
  }
} // namespace

/**
 * Constructs/preregisters RTTI metadata for
 * `fa::vector<moho::SSavedGameArmyInfo>`.
 */
gpg::RType* gpg::preregister_SSavedGameArmyInfoVectorTypeStartup()
{
  gpg::PreRegisterRType(typeid(fa::vector<moho::SSavedGameArmyInfo>), &gSavedGameArmyInfoVectorType);
  return &gSavedGameArmyInfoVectorType;
}

gpg::RType* gpg::ResolveSavedGameArmyInfoVectorType()
{
  EnsureSavedGameArmyInfoVectorRegistered();
  return gpg::LookupRType(typeid(fa::vector<moho::SSavedGameArmyInfo>));
}

gpg::RVectorType_SSavedGameArmyInfo::~RVectorType_SSavedGameArmyInfo() = default;

const char* gpg::RVectorType_SSavedGameArmyInfo::GetName() const
{
  static const fa::string sName = gpg::STR_Printf("vector<%s>", moho::SSavedGameArmyInfo::StaticGetClass()->GetName());
  return sName.c_str();
}

fa::string gpg::RVectorType_SSavedGameArmyInfo::GetLexical(
  const gpg::RRef& ref
) const
{
  const fa::string base = gpg::RType::GetLexical(ref);
  return gpg::STR_Printf("%s, size=%d", base.c_str(), static_cast<int>(GetCount(ref.mObj)));
}

const gpg::RIndexed* gpg::RVectorType_SSavedGameArmyInfo::IsIndexed() const
{
  return this;
}

void gpg::RVectorType_SSavedGameArmyInfo::Init()
{
  size_ = sizeof(fa::vector<moho::SSavedGameArmyInfo>);
  version_ = 1;
  serLoadFunc_ = &LoadSavedGameArmyInfoVector;
  serSaveFunc_ = &SaveSavedGameArmyInfoVector;
}

gpg::RRef gpg::RVectorType_SSavedGameArmyInfo::SubscriptIndex(
  void* obj,
  const int ind
) const
{
  auto* const storage = static_cast<fa::vector<moho::SSavedGameArmyInfo>*>(obj);
  GPG_ASSERT(storage != nullptr);
  GPG_ASSERT(ind >= 0);
  GPG_ASSERT(static_cast<std::size_t>(ind) < storage->size());

  if (!storage || ind < 0 || static_cast<std::size_t>(ind) >= storage->size()) {
    gpg::RRef out{};
    out.mObj = nullptr;
    out.mType = moho::SSavedGameArmyInfo::StaticGetClass();
    return out;
  }

  gpg::RRef out{};
  (void)BuildSavedGameArmyInfoRefLane(&(*storage)[static_cast<std::size_t>(ind)], &out);
  return out;
}

size_t gpg::RVectorType_SSavedGameArmyInfo::GetCount(
  void* obj
) const
{
  auto* const storage = static_cast<fa::vector<moho::SSavedGameArmyInfo>*>(obj);
  return storage ? storage->size() : 0u;
}

void gpg::RVectorType_SSavedGameArmyInfo::SetCount(
  void* obj,
  const int count
) const
{
  auto* const storage = static_cast<fa::vector<moho::SSavedGameArmyInfo>*>(obj);
  GPG_ASSERT(storage != nullptr);
  GPG_ASSERT(count >= 0);
  if (!storage || count < 0) {
    return;
  }

  storage->resize(static_cast<std::size_t>(count));
}

gpg::RRef* gpg::RRef_SSavedGameArmyInfo(
  gpg::RRef* outRef,
  moho::SSavedGameArmyInfo* value
)
{
  if (!outRef) {
    return nullptr;
  }

  outRef->mObj = value;
  outRef->mType = moho::SSavedGameArmyInfo::StaticGetClass();
  return outRef;
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  preregister_SSavedGameArmyInfoVectorTypeStartup_7c867d,
  gpg::preregister_SSavedGameArmyInfoVectorTypeStartup
)
