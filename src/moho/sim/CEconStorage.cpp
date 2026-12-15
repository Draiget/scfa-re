// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/sim/CEconStorage.h"

#include <new>
#include <typeinfo>

#include "gpg/core/containers/ArchiveSerialization.h"
#include "gpg/core/containers/WriteArchive.h"
#include "gpg/core/reflection/Reflection.h"
#include "gpg/core/utils/Global.h"
#include "moho/sim/CEconomy.h"

namespace
{
} // namespace

namespace moho
{
  gpg::RType* CEconStorage::sType = nullptr;

  /**
   * Binds one economy owner pointer, copies amount lanes, and applies this
   * storage lane into economy max-storage totals.
   */
  CEconStorage::CEconStorage(
    const SEconValue& amount,
    CEconomy* const economy
  )
  {
    mEconomy = economy;
    mAmt = amount;
    Chng(1);
  }

  /**
   * Removes previous amount contribution, copies new amount lanes, then
   * reapplies contribution to economy max-storage totals.
   */
  void CEconStorage::ChangeAmt(
    const SEconValue& amount
  )
  {
    Chng(-1);
    mAmt = amount;
    Chng(1);
  }

  CEconStorage::~CEconStorage()
  {
    if (mEconomy != nullptr) {
      Chng(-1);
    }
  }

  /**
   * Allocates one `CEconStorage`, zero-initializes owner/value lanes, and
   * publishes the object as an unowned construct result.
   */
  void CEconStorage::MemberConstruct(
    gpg::ReadArchive&,
    const int,
    const gpg::RRef&,
    gpg::SerConstructResult& result
  )
  {
    result.SetUnowned(gpg::MakeRRef(new CEconStorage()), 0u);
  }

  /**
   * Applies this storage lane as a signed delta (`direction` is typically
   * `+1` or `-1`) into owning economy max-storage counters.
   */
  void CEconStorage::Chng(
    const std::int32_t direction
  )
  {
    SEconStoragePair& maxStorage = mEconomy->mTotals.mMaxStorage;
    maxStorage.ENERGY += static_cast<std::int64_t>(mAmt.energy) * direction;
    maxStorage.MASS += static_cast<std::int64_t>(mAmt.mass) * direction;
  }

  /**
   * Deserializes referenced economy owner pointer, then reads one reflected
   * `SEconValue` payload lane.
   */
  void CEconStorage::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    if (archive == nullptr) {
      return;
    }

    const gpg::RRef nullOwner{};

    (void)archive->ReadPointer(&mEconomy, &nullOwner);

    gpg::RType* const econValueType = gpg::RTypeOf<moho::SEconValue>();
    GPG_ASSERT(econValueType != nullptr);
    archive->Read(econValueType, &mAmt, nullOwner);
  }

  /**
   * Serializes referenced economy owner as an unowned pointer, then writes
   * one reflected `SEconValue` payload lane.
   */
  void CEconStorage::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    if (archive == nullptr) {
      return;
    }

    const gpg::RRef nullOwner{};

    archive->WritePointer(mEconomy, gpg::TrackedPointerState::Unowned, nullOwner);

    gpg::RType* const econValueType = gpg::RTypeOf<moho::SEconValue>();
    GPG_ASSERT(econValueType != nullptr);
    archive->Write(econValueType, &mAmt, nullOwner);
  }

} // namespace moho

namespace moho
{
  struct CEconStorageConstruct : gpg::SerConstructHelper<CEconStorage>
  {};

  struct CEconStorageSerializer : gpg::SerSaveLoadHelper<CEconStorage>
  {};
} // namespace moho

namespace
{
  moho::CEconStorageConstruct gCEconStorageConstruct;

  moho::CEconStorageSerializer gCEconStorageSerializer;
} // namespace
