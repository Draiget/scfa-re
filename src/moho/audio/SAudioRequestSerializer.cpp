// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.

#include <cstddef>
#include "moho/audio/SAudioRequest.h"
#include <typeinfo>

#include "gpg/core/containers/ArchiveSerialization.h"
#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/WriteArchive.h"
#include "gpg/core/utils/Global.h"
#include "moho/audio/CSndParams.h"
#include "moho/audio/HSound.h"
#include "gpg/core/reflection/Reflection.h"

namespace
{

} // namespace

namespace moho
{
  void SAudioRequest::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    GPG_ASSERT(archive != nullptr);
    const gpg::RRef ownerRef{};
    archive->Read(gpg::RTypeOf<moho::math::Vector3f>(), &position, ownerRef);
    {
      int value{};
      archive->ReadInt(&value);
      layer = static_cast<decltype(layer)>(value);
    }
    (void)archive->ReadPointer(&params, &ownerRef);
    (void)archive->ReadPointer(&sound, &ownerRef);
  }

  void SAudioRequest::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    GPG_ASSERT(archive != nullptr);
    const gpg::RRef ownerRef{};
    archive->Write(gpg::RTypeOf<moho::math::Vector3f>(), &position, ownerRef);
    archive->WriteInt(static_cast<int>(layer));

    archive->WritePointer<moho::CSndParams>(params, gpg::TrackedPointerState::Unowned, ownerRef);

    archive->WritePointer<moho::HSound>(sound, gpg::TrackedPointerState::Unowned, ownerRef);
  }

} // namespace moho

namespace moho
{
  struct SAudioRequestSerializer : gpg::SerSaveLoadHelper<SAudioRequest>
  {};
} // namespace moho

namespace
{
  moho::SAudioRequestSerializer gSAudioRequestSerializer;
} // namespace
