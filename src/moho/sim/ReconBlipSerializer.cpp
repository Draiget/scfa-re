// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.

#include <cstdint>
#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/sim/ReconBlip.h"
#include "moho/unit/core/Unit.h"
#include "moho/unit/core/UnitWeakPtrReflection.h"
#include "gpg/core/reflection/Reflection.h"

namespace
{
  gpg::RType* gWeakPtrUnitType = nullptr;

  [[nodiscard]] gpg::RType* ResolveWeakPtrUnitType()
  {
    if (!gWeakPtrUnitType) {
      gWeakPtrUnitType = gpg::LookupRType(typeid(moho::WeakPtr<moho::Unit>));
      if (!gWeakPtrUnitType) {
        gWeakPtrUnitType = moho::register_WeakPtr_Unit_Type_00();
      }
    }
    return gWeakPtrUnitType;
  }

  // `ReconBlipSerializer::Deserialize`/`Serialize` below already call
  // `DeserializeReconBlipMembers`/`SerializeReconBlipMembers` above directly.
} // namespace

namespace moho
{
} // namespace moho

namespace
{

} // namespace

namespace moho
{
  /**
   * Deserializes `ReconBlip` reflected member lanes in binary order.
   */
  void ReconBlip::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    const gpg::RRef ownerRef{};

    archive->Read(gpg::RTypeOf<moho::Entity>(), static_cast<moho::Entity*>(this), ownerRef);
    archive->Read(ResolveWeakPtrUnitType(), &mCreator, ownerRef);
    {
      bool value{};
      archive->ReadBool(&value);
      mDeleteWhenStale = static_cast<decltype(mDeleteWhenStale)>(value);
    }
    archive->Read(gpg::RTypeOf<moho::math::Vector3f>(), &mJamOffset, ownerRef);
    archive->Read(gpg::RTypeOf<moho::SSTIUnitConstantData>(), &mUnitConstDat, ownerRef);
    archive->Read(gpg::RTypeOf<moho::SSTIUnitVariableData>(), &mUnitVarDat, ownerRef);
#if SCFA_ARCH_64BIT
    {
      fa::vector<moho::SPerArmyReconInfo> records;
      archive->Read(gpg::RTypeOf<fa::vector<moho::SPerArmyReconInfo>>(), &records, ownerRef);
      mReconDat.AssignFrom(records);
    }
#else
    archive->Read(gpg::RTypeOf<fa::vector<moho::SPerArmyReconInfo>>(), &mReconDat, ownerRef);
#endif
    RebuildKnownByArmies();
  }

  /**
   * Serializes `ReconBlip` reflected member lanes in binary order.
   */
  void ReconBlip::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    const gpg::RRef ownerRef{};

    archive->Write(gpg::RTypeOf<moho::Entity>(), static_cast<const moho::Entity*>(this), ownerRef);
    archive->Write(ResolveWeakPtrUnitType(), &mCreator, ownerRef);
    archive->WriteBool(mDeleteWhenStale != 0u);
    archive->Write(gpg::RTypeOf<moho::math::Vector3f>(), &mJamOffset, ownerRef);
    archive->Write(gpg::RTypeOf<moho::SSTIUnitConstantData>(), &mUnitConstDat, ownerRef);
    archive->Write(gpg::RTypeOf<moho::SSTIUnitVariableData>(), &mUnitVarDat, ownerRef);
#if SCFA_ARCH_64BIT
    {
      const fa::vector<moho::SPerArmyReconInfo> records = mReconDat.ToVector();
      archive->Write(gpg::RTypeOf<fa::vector<moho::SPerArmyReconInfo>>(), &records, ownerRef);
    }
#else
    archive->Write(gpg::RTypeOf<fa::vector<moho::SPerArmyReconInfo>>(), &mReconDat, ownerRef);
#endif
  }
} // namespace moho

namespace moho
{
  struct ReconBlipSerializer : gpg::SerSaveLoadHelper<ReconBlip>
  {};
} // namespace moho

namespace
{
  moho::ReconBlipSerializer gReconBlipSerializer;
} // namespace
