// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.

#include <cstddef>
#include <typeinfo>

#include "gpg/core/containers/ArchiveSerialization.h"
#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/WriteArchive.h"
#include "gpg/core/utils/Global.h"
#include "moho/entity/Entity.h"
#include "moho/serialization/SBlackListInfo.h"
#include "gpg/core/reflection/Reflection.h"

namespace
{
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
   * Loads the reflected `WeakPtr<Entity>` lane and the trailing integer payload.
   */
  void SBlackListInfo::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    GPG_ASSERT(archive != nullptr);
    if (!archive) {
      return;
    }

    const gpg::RRef nullOwner{};
    archive->Read(gpg::RTypeOf<moho::WeakPtr<moho::Entity>>(), &mEntity, nullOwner);
    archive->ReadInt(&mValue);
  }

  /**
   * Saves the reflected `WeakPtr<Entity>` lane and the trailing integer payload.
   */
  void SBlackListInfo::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    GPG_ASSERT(archive != nullptr);
    if (!archive) {
      return;
    }

    const gpg::RRef nullOwner{};
    archive->Write(gpg::RTypeOf<moho::WeakPtr<moho::Entity>>(), &mEntity, nullOwner);
    archive->WriteInt(mValue);
  }
} // namespace moho

namespace moho
{
  struct SBlackListInfoSerializer : gpg::SerSaveLoadHelper<SBlackListInfo>
  {};
} // namespace moho

namespace
{
  moho::SBlackListInfoSerializer gSBlackListInfoSerializer;
} // namespace
