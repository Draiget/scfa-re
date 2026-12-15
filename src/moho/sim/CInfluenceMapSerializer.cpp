// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.

#include <cstddef>
#include <typeinfo>

#include "gpg/core/containers/ArchiveSerialization.h"
#include "moho/sim/CInfluenceMap.h"
#include "moho/sim/CArmyImpl.h"
#include "gpg/core/reflection/Reflection.h"

namespace
{

  gpg::RType* gCArmyImplType = nullptr;
  gpg::RType* gBlipCellMapType = nullptr;
  gpg::RType* gInfluenceGridVectorType = nullptr;

} // namespace

namespace moho
{
} // namespace moho

namespace
{
} // namespace

namespace moho
{
  void CInfluenceMap::MemberDeserialize(
    gpg::ReadArchive* const archive,
    const int,
    const gpg::RRef& /*ownerRef*/
  )
  {
    GPG_ASSERT(archive != nullptr);
    if (!archive) {
      return;
    }

    const gpg::RRef owner{};

    const gpg::TrackedPointerInfo tracked = gpg::ReadRawPointer(archive, owner);
    mArmy = nullptr;
    if (tracked.object) {
      gpg::RRef source{};
      source.mObj = tracked.object;
      source.mType = tracked.type;
      const gpg::RRef upcast = gpg::REF_UpcastPtr(source, gpg::CachedLookup<moho::CArmyImpl>(gCArmyImplType));
      mArmy = static_cast<moho::CArmyImpl*>(upcast.mObj);
    }

    archive->ReadInt(&mTotal);
    archive->ReadInt(&mWidth);
    archive->ReadInt(&mHeight);
    archive->ReadInt(&mGridSize);
    archive->Read(gpg::CachedLookup<fa::map<std::uint32_t, std::int32_t>>(gBlipCellMapType), &mBlipCells, owner);
    archive->Read(gpg::CachedLookup<fa::vector<moho::InfluenceGrid>>(gInfluenceGridVectorType), &mMapEntries, owner);
#if SCFA_ARCH_64BIT
    mBlipIndexValid = false;  // sim_ThreatBlipIndex: rebuilt from the loaded trees
    mCellThreatsZero.clear(); // sim_ThreatZeroCells: the loaded rows are unknown
#endif
  }

  void CInfluenceMap::MemberSerialize(
    gpg::WriteArchive* const archive,
    const int,
    const gpg::RRef& /*ownerRef*/
  )
  {
    GPG_ASSERT(archive != nullptr);
    if (!archive) {
      return;
    }

    const gpg::RRef owner{};
    gpg::RRef armyRef{};
    armyRef.mObj = mArmy;
    armyRef.mType = mArmy ? gpg::CachedLookup<moho::CArmyImpl>(gCArmyImplType) : nullptr;
    gpg::WriteRawPointer(archive, armyRef, gpg::TrackedPointerState::Unowned, owner);

    archive->WriteInt(mTotal);
    archive->WriteInt(mWidth);
    archive->WriteInt(mHeight);
    archive->WriteInt(mGridSize);
    archive->Write(gpg::CachedLookup<fa::map<std::uint32_t, std::int32_t>>(gBlipCellMapType), &mBlipCells, owner);
    archive->Write(gpg::CachedLookup<fa::vector<moho::InfluenceGrid>>(gInfluenceGridVectorType), &mMapEntries, owner);
  }
} // namespace moho

namespace moho
{
  struct CInfluenceMapSerializer : gpg::SerSaveLoadHelper<CInfluenceMap>
  {};
} // namespace moho

namespace
{
  moho::CInfluenceMapSerializer gCInfluenceMapSerializer;
} // namespace
