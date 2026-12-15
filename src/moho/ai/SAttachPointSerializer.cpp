// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.

#include <cstdint>
#include <cstdlib>
#include <typeinfo>

#include "moho/ai/CAiTransportImpl.h"
#include "gpg/core/reflection/Reflection.h"

using namespace moho;

namespace
{

} // namespace

namespace moho
{
  /**
   * Deserializes one `SAttachPoint` payload lane (`index`, `localPos`,
   * `distSq`) from the archive.
   */
  void SAttachPoint::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    archive->ReadUInt(&index);

    const gpg::RRef ownerRef{};
    gpg::RType* const vectorType = gpg::RTypeOf<moho::math::Vector3<float>>();
    GPG_ASSERT(vectorType != nullptr);
    archive->Read(vectorType, &localPos, ownerRef);

    archive->ReadFloat(&distSq);
  }

  /**
   * Serializes one `SAttachPoint` payload lane (`index`, `localPos`,
   * `distSq`) into the archive.
   */
  void SAttachPoint::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    archive->WriteUInt(index);

    const gpg::RRef ownerRef{};
    gpg::RType* const vectorType = gpg::RTypeOf<moho::math::Vector3<float>>();
    GPG_ASSERT(vectorType != nullptr);
    archive->Write(vectorType, &localPos, ownerRef);

    archive->WriteFloat(distSq);
  }
} // namespace moho

namespace moho
{
  struct SAttachPointSerializer : gpg::SerSaveLoadHelper<SAttachPoint>
  {};
} // namespace moho

namespace
{
  moho::SAttachPointSerializer gSAttachPointSerializer;
} // namespace
