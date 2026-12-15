// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/sim/SPhysConstantsSerializer.h"

#include <typeinfo>

#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/WriteArchive.h"
#include "gpg/core/utils/Global.h"
#include "moho/sim/SPhysConstants.h"
#include "moho/sim/SPhysConstantsTypeInfo.h"

namespace
{
} // namespace

namespace moho
{
  gpg::RType* SPhysConstants::sType = nullptr;

  void SPhysConstants::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    GPG_ASSERT(archive != nullptr);
    if (!archive) {
      return;
    }

    const gpg::RRef nullOwner{};
    archive->Read(gpg::RTypeOf<moho::math::Vector3f>(), &mGravity, nullOwner);
  }

  void SPhysConstants::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    GPG_ASSERT(archive != nullptr);
    if (!archive) {
      return;
    }

    const gpg::RRef nullOwner{};
    archive->Write(gpg::RTypeOf<moho::math::Vector3f>(), &mGravity, nullOwner);
  }
} // namespace moho

namespace
{
  moho::SPhysConstantsSerializer gSPhysConstantsSerializer;
} // namespace
