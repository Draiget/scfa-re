// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "legacy/containers/String.h"

namespace gpg
{
  class RType;
}

namespace gpg
{
  class ReadArchive;
  class WriteArchive;
} // namespace gpg

namespace moho
{
  /**
   * Hash key used by the sound-parameter cache lane.
   */
  struct SParamKey
  {
    /**
     * Saves this object's members. Inlined into
     * `gpg::SerSaveLoadHelper<SParamKey>::Serialize`.
     */
    void MemberSerialize(gpg::WriteArchive* archive);

    /**
     * Loads this object's members. Inlined into
     * `gpg::SerSaveLoadHelper<SParamKey>::Deserialize`.
     */
    void MemberDeserialize(gpg::ReadArchive* archive);

    inline static gpg::RType* sType = nullptr;

    fa::string mCueName;               // +0x00
    fa::string mBankName;              // +0x1C
    fa::string mLodCutoffVariableName; // +0x38
    fa::string mRpcLoopVariableName;   // +0x54
  };

  SCFA_LAYOUT_ASSERT(offsetof(SParamKey, mCueName) == 0x00, "SParamKey::mCueName offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(SParamKey, mBankName) == 0x1C, "SParamKey::mBankName offset must be 0x1C");
  SCFA_LAYOUT_ASSERT(
    offsetof(SParamKey, mLodCutoffVariableName) == 0x38,
    "SParamKey::mLodCutoffVariableName offset must be 0x38"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SParamKey, mRpcLoopVariableName) == 0x54,
    "SParamKey::mRpcLoopVariableName offset must be 0x54"
  );
  SCFA_LAYOUT_ASSERT(sizeof(SParamKey) == 0x70, "SParamKey size must be 0x70");
} // namespace moho
