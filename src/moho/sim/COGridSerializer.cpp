// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.

#include <cstddef>
#include <cstdint>
#include <typeinfo>

#include "gpg/core/utils/Global.h"
#include "moho/sim/COGrid.h"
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
   * Inlined into `gpg::SerSaveLoadHelper<COGrid>::Deserialize`.
   */
  void COGrid::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    gpg::RRef selfRef{};
    selfRef = gpg::MakeRRef<moho::COGrid>(this);
    archive->TrackPointer(selfRef);
  }

  /**
   * Inlined into `gpg::SerSaveLoadHelper<COGrid>::Serialize`.
   */
  void COGrid::MemberSerialize(
    gpg::WriteArchive* const archive
  )
  {
    gpg::RRef selfRef{};
    selfRef = gpg::MakeRRef<moho::COGrid>(this);
    archive->PreCreatedPtr(selfRef);
  }
} // namespace moho

namespace moho
{
  struct COGridSerializer : gpg::SerSaveLoadHelper<COGrid>
  {};
} // namespace moho

namespace
{
  moho::COGridSerializer gCOGridSerializer;
} // namespace
