// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.

#include <cstddef>
#include <cstdlib>
#include <typeinfo>

#include "gpg/core/utils/Global.h"
#include "legacy/containers/Vector.h"
#include "moho/resource/CSimResources.h"
#include "moho/resource/ResourceDeposit.h"
#include "moho/resource/ResourceReflectionHelpers.h"
#include "gpg/core/reflection/Reflection.h"

namespace
{
  [[nodiscard]] const gpg::RRef& NullOwnerRef() noexcept
  {
    static const gpg::RRef kNullOwner{nullptr, nullptr};
    return kNullOwner;
  }

} // namespace

namespace moho
{
  /**
   * Inlined into `gpg::SerSaveLoadHelper<CSimResources>::Deserialize`.
   */
  void CSimResources::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    gpg::RType* const vectorType = gpg::RTypeOf<fa::vector<moho::ResourceDeposit>>();
    GPG_ASSERT(vectorType != nullptr);
    archive->Read(vectorType, &deposits_, NullOwnerRef());
    RES_NoteDepositsChanged(); // Added in our engine implementation (sim_DepositIndex)
  }

  /**
   * Inlined into `gpg::SerSaveLoadHelper<CSimResources>::Serialize`.
   */
  void CSimResources::MemberSerialize(
    gpg::WriteArchive* const archive
  )
  {
    gpg::RType* const vectorType = gpg::RTypeOf<fa::vector<moho::ResourceDeposit>>();
    GPG_ASSERT(vectorType != nullptr);
    archive->Write(vectorType, &deposits_, NullOwnerRef());
  }
} // namespace moho

namespace moho
{
  struct CSimResourcesSerializer : gpg::SerSaveLoadHelper<CSimResources>
  {};
} // namespace moho

namespace
{
  moho::CSimResourcesSerializer gCSimResourcesSerializer;
} // namespace
