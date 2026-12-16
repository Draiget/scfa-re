// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "scfa/core/reflection/Reflection.h"

namespace moho
{
  struct SCoordsVec2
  {
    static scfa::RType* sType;

    /**
     * Reads `x`, `z`. Inlined into
     * `scfa::SerSaveLoadHelper<SCoordsVec2>::Deserialize`.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Writes `x`, `z`. Inlined into
     * `scfa::SerSaveLoadHelper<SCoordsVec2>::Serialize`.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    float x;
    float z;
  };

  /**
   * Owns reflected metadata for `SCoordsVec2`.
   */
  class SCoordsVec2TypeInfo final : public scfa::RType
  {
  public:
    /**
     * Preregisters the `SCoordsVec2` RTTI descriptor with the reflection map.
     */
    SCoordsVec2TypeInfo();

    /**
     * Releases the reflected field and base vector storage.
     */
    ~SCoordsVec2TypeInfo() override;

    /**
     * Returns the reflected type label for `SCoordsVec2`.
     */
    [[nodiscard]] const char* GetName() const override;

    /**
     * Sets the reflected size and finalizes the type.
     */
    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(SCoordsVec2TypeInfo) == 0x64, "SCoordsVec2TypeInfo size must be 0x64");
  SCFA_LAYOUT_ASSERT(sizeof(SCoordsVec2) == 0x08, "SCoordsVec2 size must be 0x08");
  SCFA_LAYOUT_ASSERT(offsetof(SCoordsVec2, x) == 0x00, "SCoordsVec2::x offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(SCoordsVec2, z) == 0x04, "SCoordsVec2::z offset must be 0x04");

  /**
   * Constructs the static `SCoordsVec2TypeInfo` instance.
   */
  void register_SCoordsVec2TypeInfo();
} // namespace moho
