// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/serialization/PrefetchHandleBaseVectorReflection.h"

#include <typeinfo>
#include <utility>

#include "gpg/core/containers/String.h"
#include "gpg/core/utils/Global.h"

namespace
{
  [[nodiscard]] const gpg::RRef& NullOwnerRef()
  {
    static const gpg::RRef kNullOwner{nullptr, nullptr};
    return kNullOwner;
  }

  /**
   * Reads vector count, deserializes each `PrefetchHandleBase` element, and
   * replaces destination vector storage.
   */
  void LoadPrefetchHandleBaseVector(
    gpg::ReadArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef*
  )
  {
    auto* const storage = static_cast<fa::vector<moho::PrefetchHandleBase>*>(objectPtr);
    GPG_ASSERT(archive != nullptr);
    GPG_ASSERT(storage != nullptr);
    if (!archive || !storage) {
      return;
    }

    unsigned int count = 0;
    archive->ReadUInt(&count);

    fa::vector<moho::PrefetchHandleBase> loaded{};
    loaded.resize(static_cast<std::size_t>(count));

    gpg::RType* const elementType = moho::PrefetchHandleBase::StaticGetClass();
    for (unsigned int i = 0; i < count; ++i) {
      archive->Read(elementType, &loaded[static_cast<std::size_t>(i)], NullOwnerRef());
    }

    *storage = std::move(loaded);
  }

  /**
   * Writes vector count and serializes each `PrefetchHandleBase` element.
   */
  void SavePrefetchHandleBaseVector(
    gpg::WriteArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef* ownerRef
  )
  {
    auto* const storage = static_cast<fa::vector<moho::PrefetchHandleBase>*>(objectPtr);
    GPG_ASSERT(archive != nullptr);
    GPG_ASSERT(storage != nullptr);
    if (!archive || !storage) {
      return;
    }

    const unsigned int count = static_cast<unsigned int>(storage->size());
    archive->WriteUInt(count);

    gpg::RType* const elementType = moho::PrefetchHandleBase::StaticGetClass();
    const gpg::RRef owner = ownerRef ? *ownerRef : NullOwnerRef();
    for (unsigned int i = 0; i < count; ++i) {
      archive->Write(elementType, &(*storage)[static_cast<std::size_t>(i)], owner);
    }
  }

  gpg::RVectorType<moho::PrefetchHandleBase> gPrefetchHandleBaseVectorType;

  struct PrefetchHandleBaseVectorRegistration
  {
    /**
     * Constructs the global `RVectorType<PrefetchHandleBase>` reflection type
     * instance and pre-registers it for `fa::vector<PrefetchHandleBase>`.
     */
    PrefetchHandleBaseVectorRegistration()
    {
      gpg::PreRegisterRType(typeid(fa::vector<moho::PrefetchHandleBase>), &gPrefetchHandleBaseVectorType);
    }
  };

  PrefetchHandleBaseVectorRegistration gPrefetchHandleBaseVectorRegistration;
} // namespace

gpg::RType* gpg::ResolvePrefetchHandleBaseVectorType()
{
  return gpg::LookupRType(typeid(fa::vector<moho::PrefetchHandleBase>));
}

gpg::RRef* gpg::RRef_PrefetchHandleBase(
  gpg::RRef* outRef,
  moho::PrefetchHandleBase* value
)
{
  if (!outRef) {
    return nullptr;
  }
  outRef->mObj = value;
  outRef->mType = moho::PrefetchHandleBase::StaticGetClass();
  return outRef;
}

gpg::RVectorType<moho::PrefetchHandleBase>::~RVectorType() = default;

const char* gpg::RVectorType<moho::PrefetchHandleBase>::GetName() const
{
  static const fa::string sName = gpg::STR_Printf("vector<%s>", moho::PrefetchHandleBase::StaticGetClass()->GetName());
  return sName.c_str();
}

fa::string gpg::RVectorType<moho::PrefetchHandleBase>::GetLexical(
  const gpg::RRef& ref
) const
{
  const fa::string base = gpg::RType::GetLexical(ref);
  return gpg::STR_Printf("%s, size=%d", base.c_str(), static_cast<int>(GetCount(ref.mObj)));
}

const gpg::RIndexed* gpg::RVectorType<moho::PrefetchHandleBase>::IsIndexed() const
{
  return this;
}

void gpg::RVectorType<moho::PrefetchHandleBase>::Init()
{
  SCFA_LAYOUT_ASSERT(
    sizeof(fa::vector<moho::PrefetchHandleBase>) == 0x10, "fa::vector<moho::PrefetchHandleBase> is 0x10 bytes on x86"
  );
  size_ = sizeof(fa::vector<moho::PrefetchHandleBase>);
  version_ = 1;
  serLoadFunc_ = &LoadPrefetchHandleBaseVector;
  serSaveFunc_ = &SavePrefetchHandleBaseVector;
}

gpg::RRef gpg::RVectorType<moho::PrefetchHandleBase>::SubscriptIndex(
  void* obj,
  const int ind
) const
{
  auto* const storage = static_cast<fa::vector<moho::PrefetchHandleBase>*>(obj);
  GPG_ASSERT(storage != nullptr);
  GPG_ASSERT(ind >= 0);
  GPG_ASSERT(static_cast<std::size_t>(ind) < GetCount(obj));

  gpg::RRef out{};
  gpg::RRef_PrefetchHandleBase(&out, nullptr);
  if (!storage || ind < 0 || static_cast<std::size_t>(ind) >= GetCount(obj)) {
    return out;
  }

  gpg::RRef_PrefetchHandleBase(&out, &(*storage)[static_cast<std::size_t>(ind)]);
  return out;
}

size_t gpg::RVectorType<moho::PrefetchHandleBase>::GetCount(
  void* obj
) const
{
  if (!obj) {
    return 0u;
  }

  return static_cast<const fa::vector<moho::PrefetchHandleBase>*>(obj)->size();
}

void gpg::RVectorType<moho::PrefetchHandleBase>::SetCount(
  void* obj,
  const int count
) const
{
  auto* const storage = static_cast<fa::vector<moho::PrefetchHandleBase>*>(obj);
  GPG_ASSERT(storage != nullptr);
  GPG_ASSERT(count >= 0);
  if (!storage || count < 0) {
    return;
  }

  const moho::PrefetchHandleBase zeroFill{};
  storage->resize(static_cast<std::size_t>(count), zeroFill);
}
