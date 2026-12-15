// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "gpg/core/containers/FastVectorSOCellPosReflection.h"

#include <cstddef>
#include <typeinfo>

#include "gpg/core/containers/FastVectorUIntReflection.h"
#include "gpg/core/containers/String.h"
#include "gpg/core/utils/Global.h"

namespace
{
  /**
   * Reads/populates `moho::SOCellPos::sType` directly. Mirrors the already-established idiom in
   * `CUnitMeleeAttackTargetTask.cpp`'s own file-local `CachedSOCellPosType()`.
   */
  [[nodiscard]] gpg::RType* CachedSOCellPosType()
  {
    gpg::RType* type = moho::SOCellPos::sType;
    if (!type) {
      type = gpg::LookupRType(typeid(moho::SOCellPos));
      moho::SOCellPos::sType = type;
    }
    return type;
  }

  /**
   * Reads count for one reflected `fastvector<moho::SOCellPos>`, resizes with invalid-cell sentinel fill
   * (`x = z = -32768`), then deserializes each lane through `ReadArchive::Read`.
   */
  void LoadFastVectorSOCellPos(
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

    constexpr moho::SOCellPos fill{-32768, -32768};
    gpg::FastVectorSOCellPosResize(&fill, count, storage);

    gpg::RType* const soCellPosType = CachedSOCellPosType();
    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    auto& cells = *static_cast<gpg::core::FastVectorInline<moho::SOCellPos>*>(storage);
    for (unsigned int i = 0; i < count; ++i) {
      archive->Read(soCellPosType, cells.Data() + i, owner);
    }
  }

  /**
   * Writes one reflected `fastvector<moho::SOCellPos>` payload as archive count
   * plus per-lane reflected `SOCellPos` serialization.
   */
  void SaveFastVectorSOCellPos(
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

    const auto& cells = *static_cast<const gpg::core::FastVectorInline<moho::SOCellPos>*>(storage);
    const unsigned int count = cells.Data() ? static_cast<unsigned int>(cells.Size()) : 0u;
    archive->WriteUInt(count);

    gpg::RType* const soCellPosType = CachedSOCellPosType();
    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    for (unsigned int i = 0; i < count; ++i) {
      archive->Write(soCellPosType, cells.Data() + i, owner);
    }
  }

  [[nodiscard]] gpg::RFastVectorType<moho::SOCellPos>* AcquireFastVectorSOCellPosType()
  {
    static gpg::RFastVectorType<moho::SOCellPos> sInstance;
    return &sInstance;
  }

  struct FastVectorSOCellPosReflectionBootstrap
  {
    FastVectorSOCellPosReflectionBootstrap()
    {
      gpg::register_RFastVectorType_SOCellPos();
    }
  };

  [[maybe_unused]] FastVectorSOCellPosReflectionBootstrap gFastVectorSOCellPosReflectionBootstrap;
} // namespace

/**
 * Constructs the `fastvector<moho::SOCellPos>` reflection descriptor.
 */
void gpg::register_RFastVectorType_SOCellPos()
{
  (void)AcquireFastVectorSOCellPosType();
}

gpg::RFastVectorType<moho::SOCellPos>::RFastVectorType()
  : gpg::RType()
  , gpg::RIndexed()
{
  gpg::PreRegisterRType(typeid(gpg::fastvector<moho::SOCellPos>), this);
}

gpg::RFastVectorType<moho::SOCellPos>::~RFastVectorType() = default;

/**
 * Builds `fastvector<SOCellPos>` once and returns it.
 */
const char* gpg::RFastVectorType<moho::SOCellPos>::GetName() const
{
  static const fa::string sName = gpg::STR_Printf("fastvector<%s>", CachedSOCellPosType()->GetName());
  return sName.c_str();
}

fa::string gpg::RFastVectorType<moho::SOCellPos>::GetLexical(
  const gpg::RRef& ref
) const
{
  const fa::string base = gpg::RType::GetLexical(ref);
  return gpg::STR_Printf("%s, size=%d", base.c_str(), static_cast<int>(GetCount(ref.mObj)));
}

const gpg::RIndexed* gpg::RFastVectorType<moho::SOCellPos>::IsIndexed() const
{
  return this;
}

void gpg::RFastVectorType<moho::SOCellPos>::Init()
{
  SCFA_LAYOUT_ASSERT(
    sizeof(gpg::core::FastVectorInline<moho::SOCellPos>) == 0x10,
    "gpg::core::FastVectorInline<moho::SOCellPos> is 0x10 bytes on x86"
  );
  size_ = sizeof(gpg::core::FastVectorInline<moho::SOCellPos>);
  version_ = 1;
  serLoadFunc_ = &LoadFastVectorSOCellPos;
  serSaveFunc_ = &SaveFastVectorSOCellPos;
}

/**
 * Builds one reflected element reference for
 * `fastvector<moho::SOCellPos>[ind]`.
 */
gpg::RRef gpg::RFastVectorType<moho::SOCellPos>::SubscriptIndex(
  void* obj,
  const int ind
) const
{
  auto& cells = *static_cast<gpg::core::FastVectorInline<moho::SOCellPos>*>(obj);
  gpg::RRef out{};
  out = gpg::MakeRRef<moho::SOCellPos>(cells.Data() + static_cast<std::size_t>(ind));
  return out;
}

size_t gpg::RFastVectorType<moho::SOCellPos>::GetCount(
  void* obj
) const
{
  const auto& cells = *static_cast<const gpg::core::FastVectorInline<moho::SOCellPos>*>(obj);
  return cells.Size();
}

void gpg::RFastVectorType<moho::SOCellPos>::SetCount(
  void* obj,
  const int count
) const
{
  constexpr moho::SOCellPos fill{-32768, -32768};
  gpg::FastVectorSOCellPosResize(&fill, static_cast<unsigned int>(count), obj);
}
