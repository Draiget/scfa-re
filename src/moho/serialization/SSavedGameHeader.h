// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "gpg/core/reflection/Reflection.h"
#include "gpg/core/utils/SharedPtrUtils.h"
#include "legacy/containers/String.h"
#include "legacy/containers/Vector.h"
#include "moho/serialization/SSavedGameArmyInfo.h"

namespace moho
{
  class LaunchInfoBase;

  /**
   * Address evidence:
   * - typeinfo size/version (size 0x58, version 3)
   *
   * Saved-game header payload persisted ahead of body archive data.
   */
  struct SSavedGameHeader
  {
    /**
     * Saves this object's members.
     */
    void MemberSerialize(gpg::WriteArchive* archive, int version, const gpg::RRef& ownerRef) const;

    /**
     * Loads this object's members.
     */
    void MemberDeserialize(gpg::ReadArchive* archive, int version, const gpg::RRef& ownerRef);

    static gpg::RType* sType;

    [[nodiscard]] static gpg::RType* StaticGetClass();

    /**
     * Initializes header defaults (`mVersion = 0x14`) and clears payload fields.
     */
    SSavedGameHeader();

    SSavedGameHeader(const SSavedGameHeader& other);
    SSavedGameHeader& operator=(const SSavedGameHeader& other);

    /**
     * Releases launch-info shared handle and clears owned fields.
     */
    ~SSavedGameHeader();

    std::int32_t mVersion;                           // +0x00
    fa::string mMapName;                             // +0x04
    std::int32_t mFocusArmy;                         // +0x20
    fa::vector<SSavedGameArmyInfo> mArmyInfo;        // +0x24
    fa::string mScenarioInfoText;                    // +0x34
    std::shared_ptr<LaunchInfoBase> mLaunchInfo;     // +0x50
  };

  SCFA_LAYOUT_ASSERT(offsetof(SSavedGameHeader, mVersion) == 0x00, "SSavedGameHeader::mVersion offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(SSavedGameHeader, mMapName) == 0x04, "SSavedGameHeader::mMapName offset must be 0x04");
  SCFA_LAYOUT_ASSERT(
    offsetof(SSavedGameHeader, mFocusArmy) == 0x20,
    "SSavedGameHeader::mFocusArmy offset must be 0x20"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SSavedGameHeader, mArmyInfo) == 0x24, "SSavedGameHeader::mArmyInfo offset must be 0x24");
  SCFA_LAYOUT_ASSERT(
    offsetof(SSavedGameHeader, mScenarioInfoText) == 0x34,
    "SSavedGameHeader::mScenarioInfoText offset must be 0x34"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSavedGameHeader, mLaunchInfo) == 0x50,
    "SSavedGameHeader::mLaunchInfo offset must be 0x50"
  );
  SCFA_LAYOUT_ASSERT(sizeof(SSavedGameHeader) == 0x58, "SSavedGameHeader size must be 0x58");

  class SSavedGameHeaderTypeInfo final : public gpg::RType
  {
  public:
    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(SSavedGameHeaderTypeInfo) == 0x64, "SSavedGameHeaderTypeInfo size must be 0x64");

} // namespace moho
