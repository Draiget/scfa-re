// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/sim/SMassInfo.h"

#include <typeinfo>

#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/WriteArchive.h"
#include "gpg/core/reflection/Reflection.h"
#include "moho/containers/SCoordsVec2.h"

namespace
{
} // namespace

namespace moho
{
  /**
   * Reads the embedded `SCoordsVec2 mPosition` (`+0x00`, 8 bytes) via reflection-driven `gpg::ReadArchive::Read`
   * against the cached `SCoordsVec2` RType, then reads the trailing `float mVal` (`+0x08`).
   */
  void SMassInfo::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    if (archive == nullptr) {
      return;
    }

    gpg::RType* const coordsType = gpg::RTypeOf<moho::SCoordsVec2>();
    gpg::RRef ownerRef{};
    archive->Read(coordsType, &mPosition, ownerRef);
    archive->ReadFloat(&mVal);
  }

  /**
   * Mirror of `MemberDeserialize`: writes the `SCoordsVec2 mPosition` payload via reflection, then writes the trailing
   * `float mVal`.
   */
  void SMassInfo::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    if (archive == nullptr) {
      return;
    }

    gpg::RType* const coordsType = gpg::RTypeOf<moho::SCoordsVec2>();
    gpg::RRef ownerRef{};
    archive->Write(coordsType, &mPosition, ownerRef);
    archive->WriteFloat(mVal);
  }
} // namespace moho

namespace moho
{
  struct SMassInfoSerializer : gpg::SerSaveLoadHelper<SMassInfo>
  {};
} // namespace moho

namespace
{
  moho::SMassInfoSerializer gSMassInfoSerializer;
} // namespace
