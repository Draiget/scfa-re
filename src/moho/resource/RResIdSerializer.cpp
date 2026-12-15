// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.

#include <cstddef>
#include <cstdlib>

#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/WriteArchive.h"
#include "gpg/core/utils/Global.h"
#include "moho/resource/RResId.h"
#include "gpg/core/reflection/Reflection.h"

namespace
{
} // namespace

namespace moho
{
  /**
   * Inlined into `gpg::SerSaveLoadHelper<RResId>::Deserialize`.
   */
  void RResId::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    GPG_ASSERT(archive != nullptr);
    if (!archive) {
      return;
    }

    archive->ReadString(&name);
  }

  /**
   * Inlined into `gpg::SerSaveLoadHelper<RResId>::Serialize`.
   */
  void RResId::MemberSerialize(
    gpg::WriteArchive* const archive
  )
  {
    GPG_ASSERT(archive != nullptr);
    if (!archive) {
      return;
    }

    archive->WriteString(&name);
  }
} // namespace moho

namespace moho
{
  struct RResIdSerializer : gpg::SerSaveLoadHelper<RResId>
  {};
} // namespace moho

namespace
{
  moho::RResIdSerializer gRResIdSerializer;
} // namespace
