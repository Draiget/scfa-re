// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ai/SPickUpInfo.h"

#include <cstdint>
#include <typeinfo>

#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/WriteArchive.h"
#include "gpg/core/reflection/Reflection.h"
#include "moho/unit/core/Unit.h"

namespace
{

} // namespace

namespace moho
{
  gpg::RType* SPickUpInfo::sType = nullptr;

  /**
   * Links `mUnit` at the head of `unit`'s weak chain and stores the squared
   * distance.
   */
  SPickUpInfo::SPickUpInfo(
    Unit* const unit,
    const float distanceSquared
  ) noexcept
    : mUnit(unit)
    , mDistanceSq(distanceSquared)
  {}

  Unit* SPickUpInfo::GetUnit() const noexcept
  {
    return mUnit.GetObjectPtr();
  }

  /**
   * Deserializes one pickup entry by reading weak-unit lane then distance.
   */
  void SPickUpInfo::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    GPG_ASSERT(archive != nullptr);
    if (!archive) {
      return;
    }

    gpg::RType* const weakUnitType = gpg::RTypeOf<moho::WeakPtr<moho::Unit>>();
    GPG_ASSERT(weakUnitType != nullptr);

    const gpg::RRef ownerRef{};
    if (weakUnitType) {
      archive->Read(weakUnitType, &mUnit, ownerRef);
    }
    archive->ReadFloat(&mDistanceSq);
  }

  /**
   * Serializes one pickup entry by writing weak-unit lane then distance.
   */
  void SPickUpInfo::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    GPG_ASSERT(archive != nullptr);
    if (!archive) {
      return;
    }

    gpg::RType* const weakUnitType = gpg::RTypeOf<moho::WeakPtr<moho::Unit>>();
    GPG_ASSERT(weakUnitType != nullptr);

    const gpg::RRef ownerRef{};
    if (weakUnitType) {
      archive->Write(weakUnitType, &mUnit, ownerRef);
    }
    archive->WriteFloat(mDistanceSq);
  }

} // namespace moho

namespace gpg
{
} // namespace gpg

namespace moho
{
  struct SPickUpInfoSerializer : gpg::SerSaveLoadHelper<SPickUpInfo>
  {};
} // namespace moho

namespace
{
  moho::SPickUpInfoSerializer gSPickUpInfoSerializer;
} // namespace
