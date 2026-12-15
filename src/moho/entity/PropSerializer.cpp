// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/entity/PropSerializer.h"

#include <typeinfo>

#include "gpg/core/utils/Global.h"
#include "moho/entity/Prop.h"
#include "gpg/core/reflection/Reflection.h"

namespace
{
  template <typename T>
  [[nodiscard]] gpg::RType* ResolveSerializerType(
    gpg::RType*& cache
  )
  {
    if (cache == nullptr) {
      cache = gpg::LookupRType(typeid(T));
    }
    GPG_ASSERT(cache != nullptr);
    return cache;
  }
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
   * Inlined into `gpg::SerSaveLoadHelper<SPropPriorityInfo>::Deserialize`.
   */
  void SPropPriorityInfo::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    if (archive == nullptr) {
      return;
    }

    archive->ReadInt(&mPriority);
    archive->ReadInt(&mBoundedTick);
  }

  /**
   * Inlined into `gpg::SerSaveLoadHelper<SPropPriorityInfo>::Serialize`.
   */
  void SPropPriorityInfo::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    if (archive == nullptr) {
      return;
    }

    archive->WriteInt(mPriority);
    archive->WriteInt(mBoundedTick);
  }
} // namespace moho

namespace moho
{
  struct SPropPriorityInfoSerializer : gpg::SerSaveLoadHelper<SPropPriorityInfo>
  {};
} // namespace moho

namespace
{
  moho::SPropPriorityInfoSerializer gSPropPriorityInfoSerializer;
} // namespace
