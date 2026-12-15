// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.

#include <cstddef>
#include <bit>
#include <cstdint>
#include <cstdlib>
#include <typeinfo>

#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/WriteArchive.h"
#include "gpg/core/utils/Global.h"
#include "moho/ai/CAiPathFinder.h"
#include "gpg/core/reflection/Reflection.h"

namespace
{
} // namespace

namespace moho
{

  /**
   * Inlined into `gpg::SerSaveLoadHelper<HPathCell>::Deserialize`.
   */
  void HPathCell::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    static_assert(
      sizeof(moho::HPathCell) == sizeof(unsigned int), "HPathCell must pack to one unsigned int for archive I/O"
    );

    unsigned int packed = 0;
    archive->ReadUInt(&packed);
    *this = std::bit_cast<moho::HPathCell>(packed);
  }

  /**
   * Inlined into `gpg::SerSaveLoadHelper<HPathCell>::Serialize`.
   */
  void HPathCell::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    archive->WriteUInt(std::bit_cast<unsigned int>(*this));
  }
} // namespace moho

namespace moho
{
  struct HPathCellSerializer : gpg::SerSaveLoadHelper<HPathCell>
  {};
} // namespace moho

namespace
{
  moho::HPathCellSerializer gHPathCellSerializer;
} // namespace
