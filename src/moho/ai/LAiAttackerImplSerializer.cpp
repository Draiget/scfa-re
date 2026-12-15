// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <typeinfo>

#include "gpg/core/containers/ArchiveSerialization.h"
#include "gpg/core/reflection/SerializationError.h"
#include "gpg/core/utils/Global.h"
#include "moho/ai/CAiAttackerImpl.h"
#include "moho/ai/LAiAttackerImpl.h"
#include "gpg/core/reflection/Reflection.h"

using namespace moho;

namespace
{

} // namespace

namespace moho
{
  /**
   * Inlined into `gpg::SerSaveLoadHelper<LAiAttackerImpl>::Deserialize`.
   */
  void LAiAttackerImpl::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    if (!archive) {
      return;
    }

    gpg::RRef owner{};
    gpg::TrackedPointerInfo& tracked = gpg::ReadRawPointer(archive, owner);
    if (!tracked.object) {
      cImpl = nullptr;
      return;
    }

    gpg::RRef source{};
    source.mObj = tracked.object;
    source.mType = tracked.type;

    const gpg::RRef upcast = gpg::REF_UpcastPtr(source, gpg::RTypeOf<CAiAttackerImpl>());
    if (upcast.mObj) {
      cImpl = static_cast<CAiAttackerImpl*>(upcast.mObj);
      return;
    }

    cImpl = static_cast<CAiAttackerImpl*>(tracked.object);
  }

  /**
   * Inlined into `gpg::SerSaveLoadHelper<LAiAttackerImpl>::Serialize`.
   */
  void LAiAttackerImpl::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    if (!archive) {
      return;
    }

    const gpg::RRef objectRef = gpg::MakeDerivedRef(cImpl, gpg::RTypeOf<CAiAttackerImpl>());
    gpg::WriteRawPointer(archive, objectRef, gpg::TrackedPointerState::Unowned, gpg::RRef{});
  }
} // namespace moho

namespace moho
{
  struct LAiAttackerImplSerializer : gpg::SerSaveLoadHelper<LAiAttackerImpl>
  {};
} // namespace moho

namespace
{
  moho::LAiAttackerImplSerializer gLAiAttackerImplSerializer;
} // namespace
