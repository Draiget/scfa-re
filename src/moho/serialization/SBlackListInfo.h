// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "scfa/core/reflection/Reflection.h"
#include "moho/misc/WeakPtr.h"

namespace moho
{
  class Entity;

  /**
   * One blacklist row containing an entity weak link and one integer payload.
   */
  struct SBlackListInfo
  {
    /**
     * Saves this object's members.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    /**
     * Loads this object's members.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    static scfa::RType* sType;
    [[nodiscard]] static scfa::RType* StaticGetClass();

    WeakPtr<Entity> mEntity; // +0x00
    std::int32_t mValue;     // +0x08
  };

  SCFA_LAYOUT_ASSERT(sizeof(SBlackListInfo) == 0x0C, "SBlackListInfo size must be 0x0C");
  SCFA_LAYOUT_ASSERT(offsetof(SBlackListInfo, mEntity) == 0x00, "SBlackListInfo::mEntity offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(SBlackListInfo, mValue) == 0x08, "SBlackListInfo::mValue offset must be 0x08");
} // namespace moho
