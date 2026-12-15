// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.

#include <cstddef>
#include <typeinfo>

#include "gpg/core/containers/ArchiveSerialization.h"
#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/String.h"
#include "gpg/core/containers/WriteArchive.h"
#include "gpg/core/reflection/SerializationError.h"
#include "gpg/core/utils/Global.h"
#include "moho/sim/SimArchiveMode.h"
#include "moho/entity/EntityCategorySetVectorReflection.h"
#include "moho/resource/blueprints/RUnitBlueprint.h"
#include "moho/serialization/SBlackListInfoVectorReflection.h"
#include "moho/unit/core/CWeaponAttributes.h"
#include "gpg/core/reflection/Reflection.h"

namespace
{

  [[nodiscard]] moho::RUnitBlueprintWeapon* ReadRUnitBlueprintWeaponPointer(
    gpg::ReadArchive* archive,
    const gpg::RRef& ownerRef
  )
  {
    const gpg::TrackedPointerInfo& tracked = gpg::ReadRawPointer(archive, ownerRef);
    if (!tracked.object) {
      return nullptr;
    }

    gpg::RRef source{};
    source.mObj = tracked.object;
    source.mType = tracked.type;

    const gpg::RRef upcast = gpg::REF_UpcastPtr(source, gpg::RTypeOf<moho::RUnitBlueprintWeapon>());
    if (upcast.mObj) {
      return static_cast<moho::RUnitBlueprintWeapon*>(upcast.mObj);
    }

    const char* const expected = gpg::RTypeOf<moho::RUnitBlueprintWeapon>()
      ? gpg::RTypeOf<moho::RUnitBlueprintWeapon>()->GetName()
      : "RUnitBlueprintWeapon";
    const char* const actual = source.GetTypeName();
    const fa::string msg = gpg::STR_Printf(
      "Error detected in archive: expected a pointer to an object of type \"%s\" but got an object of type \"%s\" "
      "instead",
      expected ? expected : "RUnitBlueprintWeapon",
      actual ? actual : "null"
    );
    throw gpg::SerializationError(msg.c_str());
  }

  [[nodiscard]] gpg::RRef MakeRUnitBlueprintWeaponRef(
    moho::RUnitBlueprintWeapon* value
  )
  {
    gpg::RRef ref{};
    ref.mObj = value;
    ref.mType = gpg::RTypeOf<moho::RUnitBlueprintWeapon>();
    return ref;
  }

} // namespace

namespace moho
{
} // namespace moho

namespace
{
} // namespace

namespace moho
{
  void CWeaponAttributes::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    if (archive == nullptr || static_cast<const void*>(this) == nullptr) {
      return;
    }

    const gpg::RRef owner{};
    mBlueprint = ReadRUnitBlueprintWeaponPointer(archive, owner);
    archive->ReadFloat(&mFiringTolerance);
    archive->ReadFloat(&mRateOfFire);
    archive->ReadFloat(&mMinRadius);
    archive->ReadFloat(&mMaxRadius);
    archive->ReadFloat(&mMinRadiusSq);
    archive->ReadFloat(&mMaxRadiusSq);
    archive->ReadString(&mType);
    archive->ReadFloat(&mDamageRadius);
    archive->ReadFloat(&mDamage);
    archive->ReadFloat(&mUnknown_0044);
    archive->ReadFloat(&mUnknown_0048);
    if (moho::gSimExactArchive.load(std::memory_order_relaxed)) {
      archive->ReadFloat(&mMaxHeightDiff);
    }
  }

  /**
   * Saves the reflected pointer/string/float lanes for `CWeaponAttributes`.
   */
  void CWeaponAttributes::MemberSerialize(
    gpg::WriteArchive* const archive
  )
  {
    const gpg::RRef owner{};

    gpg::RRef blueprintRef = MakeRUnitBlueprintWeaponRef(mBlueprint);
    gpg::WriteRawPointer(archive, blueprintRef, gpg::TrackedPointerState::Unowned, owner);
    archive->WriteFloat(mFiringTolerance);
    archive->WriteFloat(mRateOfFire);
    archive->WriteFloat(mMinRadius);
    archive->WriteFloat(mMaxRadius);
    archive->WriteFloat(mMinRadiusSq);
    archive->WriteFloat(mMaxRadiusSq);
    archive->WriteString(const_cast<fa::string*>(&mType));
    archive->WriteFloat(mDamageRadius);
    archive->WriteFloat(mDamage);
    archive->WriteFloat(mUnknown_0044);
    archive->WriteFloat(mUnknown_0048);
    if (moho::gSimExactArchive.load(std::memory_order_relaxed)) {
      archive->WriteFloat(mMaxHeightDiff);
    }
  }
} // namespace moho

namespace moho
{
  struct CWeaponAttributesSerializer : gpg::SerSaveLoadHelper<CWeaponAttributes>
  {};
} // namespace moho

namespace
{
  moho::CWeaponAttributesSerializer gCWeaponAttributesSerializer;
} // namespace

namespace
{

  template <typename TObject>
  [[nodiscard]] gpg::RType* ResolveCachedArchiveType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::LookupRType(typeid(TObject));
    }
    return cached;
  }

  template <typename TObject>
  void ReadObjectByCachedType(
    gpg::ReadArchive* const archive,
    void* const objectPtr,
    gpg::RRef* const ownerRef
  )
  {
    if (archive == nullptr) {
      return;
    }

    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    if (gpg::RType* const type = ResolveCachedArchiveType<TObject>()) {
      archive->Read(type, objectPtr, owner);
    }
  }

  template <typename TObject>
  void WriteObjectByCachedType(
    gpg::WriteArchive* const archive,
    void* const objectPtr,
    const gpg::RRef* const ownerRef
  )
  {
    if (archive == nullptr) {
      return;
    }

    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    if (gpg::RType* const type = ResolveCachedArchiveType<TObject>()) {
      archive->Write(type, objectPtr, owner);
    }
  }

} // namespace
