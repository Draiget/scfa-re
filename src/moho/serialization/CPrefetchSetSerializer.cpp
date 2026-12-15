// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.

#include <cstddef>
#include "gpg/core/utils/Global.h"
#include "moho/serialization/CPrefetchSet.h"
#include "moho/serialization/PrefetchHandleBaseVectorReflection.h"
#include "gpg/core/reflection/Reflection.h"

namespace moho
{
} // namespace moho

namespace
{
} // namespace

namespace moho
{
  /**
   * Inlined into `gpg::SerSaveLoadHelper<CPrefetchSet>::Deserialize`.
   */
  void CPrefetchSet::MemberDeserialize(
    gpg::ReadArchive* const archive,
    const int,
    const gpg::RRef& ownerRef
  )
  {
    GPG_ASSERT(archive != nullptr);
    if (!archive) {
      return;
    }

    archive->Read(gpg::ResolvePrefetchHandleBaseVectorType(), this, ownerRef);
  }

  /**
   * Inlined into `gpg::SerSaveLoadHelper<CPrefetchSet>::Serialize`.
   */
  void CPrefetchSet::MemberSerialize(
    gpg::WriteArchive* const archive,
    const int,
    const gpg::RRef& ownerRef
  )
  {
    GPG_ASSERT(archive != nullptr);
    if (!archive) {
      return;
    }

    archive->Write(gpg::ResolvePrefetchHandleBaseVectorType(), this, ownerRef);
  }
} // namespace moho

namespace moho
{
  struct CPrefetchSetSerializer : gpg::SerSaveLoadHelper<CPrefetchSet>
  {};
} // namespace moho

namespace
{
  moho::CPrefetchSetSerializer gCPrefetchSetSerializer;
} // namespace
