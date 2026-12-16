// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "scfa/core/reflection/Reflection.h"
#include "legacy/containers/String.h"

namespace moho
{
  /**
   * Address evidence:
   * - typeinfo size init (size 0x1C)
   *
   * One saved-army label row serialized into saved-game header payload.
   */
  struct SSavedGameArmyInfo
  {
    /**
     * Saves this object's members. Inlined into
     * `scfa::SerSaveLoadHelper<SSavedGameArmyInfo>::Serialize`.
     */
    void MemberSerialize(scfa::WriteArchive* archive);

    /**
     * Loads this object's members. Inlined into
     * `scfa::SerSaveLoadHelper<SSavedGameArmyInfo>::Deserialize`.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    static scfa::RType* sType;

    [[nodiscard]] static scfa::RType* StaticGetClass();

    fa::string mPlayerName; // +0x00
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(SSavedGameArmyInfo, mPlayerName) == 0x00,
    "SSavedGameArmyInfo::mPlayerName offset must be 0x00"
  );
  SCFA_LAYOUT_ASSERT(sizeof(SSavedGameArmyInfo) == 0x1C, "SSavedGameArmyInfo size must be 0x1C");

  class SSavedGameArmyInfoTypeInfo final : public scfa::RType
  {
  public:
    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(SSavedGameArmyInfoTypeInfo) == 0x64, "SSavedGameArmyInfoTypeInfo size must be 0x64");

} // namespace moho
