// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/serialization/SBuildReserveInfo.h"

#include <typeinfo>

#include "gpg/core/utils/Global.h"
#include "moho/unit/CUnitCommandWeakPtrReflection.h"
#include "moho/unit/core/UnitWeakPtrReflection.h"
#include "gpg/core/reflection/Reflection.h"

namespace
{
  gpg::RType* gWeakPtrUnitType = nullptr;
  gpg::RType* gWeakPtrCUnitCommandType = nullptr;

  [[nodiscard]] gpg::RType* ResolveWeakPtrUnitType()
  {
    if (!gWeakPtrUnitType) {
      gWeakPtrUnitType = gpg::LookupRType(typeid(moho::WeakPtr<moho::Unit>));
      if (!gWeakPtrUnitType) {
        gWeakPtrUnitType = moho::register_WeakPtr_Unit_Type_00();
      }
    }

    GPG_ASSERT(gWeakPtrUnitType != nullptr);
    return gWeakPtrUnitType;
  }

  [[nodiscard]] gpg::RType* ResolveWeakPtrCUnitCommandType()
  {
    if (!gWeakPtrCUnitCommandType) {
      gWeakPtrCUnitCommandType = gpg::LookupRType(typeid(moho::WeakPtr<moho::CUnitCommand>));
      if (!gWeakPtrCUnitCommandType) {
        gWeakPtrCUnitCommandType = moho::register_WeakPtr_CUnitCommand_Type_00();
      }
    }

    GPG_ASSERT(gWeakPtrCUnitCommandType != nullptr);
    return gWeakPtrCUnitCommandType;
  }
} // namespace

namespace moho
{
  gpg::RType* SBuildReserveInfo::sType = nullptr;

  gpg::RType* SBuildReserveInfo::StaticGetClass()
  {
    if (!sType) {
      sType = gpg::LookupRType(typeid(SBuildReserveInfo));
    }
    return sType;
  }

  void SBuildReserveInfo::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    if (!archive) {
      return;
    }

    gpg::RRef unitOwnerRef{};
    archive->Read(ResolveWeakPtrUnitType(), &mUnit, unitOwnerRef);

    gpg::RRef commandOwnerRef{};
    archive->Read(ResolveWeakPtrCUnitCommandType(), &mCom, commandOwnerRef);
  }

  void SBuildReserveInfo::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    if (!archive) {
      return;
    }

    gpg::RRef unitOwnerRef{};
    archive->Write(ResolveWeakPtrUnitType(), &mUnit, unitOwnerRef);

    gpg::RRef commandOwnerRef{};
    archive->Write(ResolveWeakPtrCUnitCommandType(), &mCom, commandOwnerRef);
  }
} // namespace moho

namespace moho
{
  struct SBuildReserveInfoSerializer : gpg::SerSaveLoadHelper<SBuildReserveInfo>
  {};
} // namespace moho

namespace
{
  moho::SBuildReserveInfoSerializer gSBuildReserveInfoSerializer;
} // namespace
