// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.

#include <cstddef>
#include <typeinfo>

#include "moho/sim/CArmyStats.h"
#include "gpg/core/reflection/Reflection.h"

namespace
{

  gpg::RType* gStatItemType = nullptr;
  gpg::RType* gBlueprintStatsType = nullptr;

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
   * Deserializes one `CArmyStatItem` lane by loading `StatItem` base state and
   * the blueprint-weight map payload.
   */
  void CArmyStatItem::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    if (!archive) {
      return;
    }

    const gpg::RRef owner{};
    archive->Read(gpg::CachedLookup<moho::StatItem>(gStatItemType), static_cast<moho::StatItem*>(this), owner);
    archive->Read(gpg::CachedLookup<moho::ArmyBlueprintStatTree>(gBlueprintStatsType), &mBlueprintStats, owner);
  }

  /**
   * Serializes one `CArmyStatItem` lane by saving `StatItem` base state and
   * the blueprint-weight map payload.
   */
  void CArmyStatItem::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    if (!archive) {
      return;
    }

    const gpg::RRef owner{};
    archive->Write(
      gpg::CachedLookup<moho::StatItem>(gStatItemType),
      const_cast<moho::StatItem*>(static_cast<const moho::StatItem*>(this)),
      owner
    );
    archive->Write(gpg::CachedLookup<moho::ArmyBlueprintStatTree>(gBlueprintStatsType), &mBlueprintStats, owner);
  }
} // namespace moho

namespace moho
{
  struct CArmyStatItemSerializer : gpg::SerSaveLoadHelper<CArmyStatItem>
  {};
} // namespace moho

namespace
{
  moho::CArmyStatItemSerializer gCArmyStatItemSerializer;
} // namespace
