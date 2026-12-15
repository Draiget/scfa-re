// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "gpg/core/containers/FastVectorEntIdReflection.h"

#include <cstddef>
#include <cstdint>
#include <typeinfo>

#include "gpg/core/containers/FastVectorUIntReflection.h"
#include "gpg/core/containers/String.h"
#include "gpg/core/utils/Global.h"
#include "moho/command/SSTITarget.h"

namespace
{
  // Its serializer is bound to EntIdValue's RTTI key.
  [[nodiscard]] gpg::RType* CachedEntIdType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::RTypeOf<moho::EntIdValue>();
    }

    return cached;
  }

  /**
   * Reads serialized lane count for one reflected `fastvector<moho::EntId>`, resizes storage with invalid-id sentinel
   * fill (`0xF0000000`), then deserializes each lane through `ReadArchive::Read`.
   */
  void LoadFastVectorEntId(
    gpg::ReadArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef* ownerRef
  )
  {
    auto* const storage = objectPtr;
    GPG_ASSERT(archive != nullptr);
    GPG_ASSERT(storage != nullptr);
    if (!archive || !storage) {
      return;
    }

    unsigned int count = 0;
    archive->ReadUInt(&count);

    constexpr unsigned int kInvalidEntIdFill = 0xF0000000u;
    gpg::FastVectorUIntResize(&kInvalidEntIdFill, count, storage);

    gpg::RType* const entIdType = CachedEntIdType();
    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    auto& elements = *static_cast<gpg::core::FastVectorInline<moho::EntId>*>(storage);
    for (unsigned int i = 0; i < count; ++i) {
      archive->Read(entIdType, elements.Data() + (i), owner);
    }
  }

  /**
   * Writes one reflected `fastvector<moho::EntId>` payload as archive count
   * plus per-lane reflected `EntId` serialization.
   */
  void SaveFastVectorEntId(
    gpg::WriteArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef* ownerRef
  )
  {
    auto* const storage = objectPtr;
    GPG_ASSERT(archive != nullptr);
    GPG_ASSERT(storage != nullptr);
    if (!archive || !storage) {
      return;
    }

    const auto& elements = *static_cast<const gpg::core::FastVectorInline<moho::EntId>*>(storage);
    const unsigned int count = elements.Data() ? static_cast<unsigned int>(elements.Size()) : 0u;
    archive->WriteUInt(count);

    gpg::RType* const entIdType = CachedEntIdType();
    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    for (unsigned int i = 0; i < count; ++i) {
      archive->Write(entIdType, elements.Data() + (i), owner);
    }
  }

  [[nodiscard]] gpg::RFastVectorType<moho::EntId>* AcquireFastVectorEntIdType()
  {
    static gpg::RFastVectorType<moho::EntId> sInstance;
    return &sInstance;
  }

  struct FastVectorEntIdReflectionBootstrap
  {
    FastVectorEntIdReflectionBootstrap()
    {
      gpg::register_RFastVectorType_EntId();
    }
  };

  [[maybe_unused]] FastVectorEntIdReflectionBootstrap gFastVectorEntIdReflectionBootstrap;
} // namespace

/**
 * Constructs the `fastvector<moho::EntId>` reflection descriptor.
 */
void gpg::register_RFastVectorType_EntId()
{
  (void)AcquireFastVectorEntIdType();
}

gpg::RFastVectorType<moho::EntId>::RFastVectorType()
  : gpg::RType()
  , gpg::RIndexed()
{
  gpg::PreRegisterRType(typeid(gpg::fastvector<moho::EntId>), this);
}

gpg::RFastVectorType<moho::EntId>::~RFastVectorType() = default;

/**
 * Builds `fastvector<EntId>` once and returns it.
 */
const char* gpg::RFastVectorType<moho::EntId>::GetName() const
{
  static const fa::string sName = gpg::STR_Printf("fastvector<%s>", CachedEntIdType()->GetName());
  return sName.c_str();
}

fa::string gpg::RFastVectorType<moho::EntId>::GetLexical(
  const gpg::RRef& ref
) const
{
  const fa::string base = gpg::RType::GetLexical(ref);
  return gpg::STR_Printf("%s, size=%d", base.c_str(), static_cast<int>(GetCount(ref.mObj)));
}

const gpg::RIndexed* gpg::RFastVectorType<moho::EntId>::IsIndexed() const
{
  return this;
}

void gpg::RFastVectorType<moho::EntId>::Init()
{
  SCFA_LAYOUT_ASSERT(
    sizeof(gpg::core::FastVectorInline<moho::EntId>) == 0x10,
    "gpg::core::FastVectorInline<moho::EntId> is 0x10 bytes on x86"
  );
  size_ = sizeof(gpg::core::FastVectorInline<moho::EntId>);
  version_ = 1;
  serLoadFunc_ = &LoadFastVectorEntId;
  serSaveFunc_ = &SaveFastVectorEntId;
}

/**
 * Builds one reflected element reference for `fastvector<moho::EntId>[ind]`.
 */
gpg::RRef gpg::RFastVectorType<moho::EntId>::SubscriptIndex(
  void* obj,
  const int ind
) const
{
  auto& elements = *static_cast<gpg::core::FastVectorInline<moho::EntId>*>(obj);
  gpg::RRef out{};
  out = gpg::MakeRRef<std::int32_t>(elements.Data() + static_cast<std::size_t>(ind));
  return out;
}

size_t gpg::RFastVectorType<moho::EntId>::GetCount(
  void* obj
) const
{
  const auto& elements = *static_cast<const gpg::core::FastVectorInline<moho::EntId>*>(obj);
  return elements.Size();
}

void gpg::RFastVectorType<moho::EntId>::SetCount(
  void* obj,
  const int count
) const
{
  constexpr unsigned int kInvalidEntIdFill = 0xF0000000u;
  gpg::FastVectorUIntResize(&kInvalidEntIdFill, static_cast<unsigned int>(count), obj);
}
