// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.

#include <cstddef>
#include "moho/audio/SParamKey.h"
#include <typeinfo>

#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/WriteArchive.h"
#include "gpg/core/utils/Global.h"
#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  /**
   * Inlined into `gpg::SerSaveLoadHelper<SParamKey>::Deserialize`.
   */
  void SParamKey::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    if (archive == nullptr) {
      return;
    }

    archive->ReadString(&mCueName);
    archive->ReadString(&mBankName);
    archive->ReadString(&mLodCutoffVariableName);
    archive->ReadString(&mRpcLoopVariableName);
  }

  /**
   * Inlined into `gpg::SerSaveLoadHelper<SParamKey>::Serialize`.
   */
  void SParamKey::MemberSerialize(
    gpg::WriteArchive* const archive
  )
  {
    if (archive == nullptr) {
      return;
    }

    archive->WriteString(&mCueName);
    archive->WriteString(&mBankName);
    archive->WriteString(&mLodCutoffVariableName);
    archive->WriteString(&mRpcLoopVariableName);
  }
} // namespace moho

namespace moho
{
  struct SParamKeySerializer : gpg::SerSaveLoadHelper<SParamKey>
  {};
} // namespace moho

namespace
{
  moho::SParamKeySerializer gSParamKeySerializer;
} // namespace
