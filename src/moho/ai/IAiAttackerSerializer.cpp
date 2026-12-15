// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/ai/IAiAttacker.h"
#include "gpg/core/reflection/Reflection.h"

using namespace moho;

namespace
{

} // namespace

namespace moho
{
  void IAiAttacker::MemberDeserialize(
    gpg::ReadArchive* const archive,
    const int,
    const gpg::RRef&
  )
  {
    if (!archive) {
      return;
    }

    void* const broadcasterLane = (static_cast<const void*>(this) != nullptr)
      ? static_cast<void*>(static_cast<Broadcaster<EAiAttackerEvent>*>(this))
      : nullptr;
    gpg::RType* const broadcasterType = gpg::RTypeOf<Broadcaster<EAiAttackerEvent>>();
    GPG_ASSERT(broadcasterType != nullptr);
    const gpg::RRef ownerRef{};
    archive->Read(broadcasterType, broadcasterLane, ownerRef);
  }

  void IAiAttacker::MemberSerialize(
    gpg::WriteArchive* const archive,
    const int,
    const gpg::RRef&
  ) const
  {
    if (!archive) {
      return;
    }

    const void* const broadcasterLane = (static_cast<const void*>(this) != nullptr)
      ? static_cast<const void*>(static_cast<const Broadcaster<EAiAttackerEvent>*>(this))
      : nullptr;
    gpg::RType* const broadcasterType = gpg::RTypeOf<Broadcaster<EAiAttackerEvent>>();
    GPG_ASSERT(broadcasterType != nullptr);
    const gpg::RRef ownerRef{};
    archive->Write(broadcasterType, broadcasterLane, ownerRef);
  }
} // namespace moho

namespace moho
{
  struct IAiAttackerSerializer : gpg::SerSaveLoadHelper<IAiAttacker>
  {};
} // namespace moho

namespace
{
  moho::IAiAttackerSerializer gIAiAttackerSerializer;
} // namespace
