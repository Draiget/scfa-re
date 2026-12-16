// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "scfa/core/containers/Rect2.h"
#include "scfa/core/reflection/Reflection.h"

namespace moho
{
  enum ELayer : std::int32_t;
  struct SOCellPos;

  /**
   * goal rectangle payload passed to land/air navigator goal evaluators.
   */
  struct SNavGoal
  {
    union
    {
      struct
      {
        std::int32_t minX;
        std::int32_t minZ;
        std::int32_t maxX;
        std::int32_t maxZ;
        std::int32_t aux0;
        std::int32_t aux1;
        std::int32_t aux2;
        std::int32_t aux3;
        std::int32_t aux4;
      };
      struct
      {
        scfa::Rect2i mPos1;
        scfa::Rect2i mPos2;
        ELayer mLayer;
      };
    };

    SNavGoal() = default;

    /**
     * Builds a one-cell navigation goal rectangle from one map cell coordinate
     * and clears secondary bounds/layer lanes.
     */
    explicit SNavGoal(SOCellPos cellPos) noexcept;

    static scfa::RType* sType;

    /**
     * Loads the first rectangle, secondary rectangle, and layer payload in
     * exact binary archive order.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Stores the first rectangle, secondary rectangle, and layer payload in
     * exact binary archive order.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;
  };

  using SAiNavigatorGoal = SNavGoal;

  SCFA_LAYOUT_ASSERT(sizeof(SNavGoal) == 0x24, "SNavGoal size must be 0x24");
  SCFA_LAYOUT_ASSERT(offsetof(SNavGoal, minX) == 0x00, "SNavGoal::minX offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(SNavGoal, minZ) == 0x04, "SNavGoal::minZ offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(SNavGoal, maxX) == 0x08, "SNavGoal::maxX offset must be 0x08");
  SCFA_LAYOUT_ASSERT(offsetof(SNavGoal, maxZ) == 0x0C, "SNavGoal::maxZ offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(offsetof(SNavGoal, aux0) == 0x10, "SNavGoal::aux0 offset must be 0x10");
  SCFA_LAYOUT_ASSERT(offsetof(SNavGoal, aux1) == 0x14, "SNavGoal::aux1 offset must be 0x14");
  SCFA_LAYOUT_ASSERT(offsetof(SNavGoal, aux2) == 0x18, "SNavGoal::aux2 offset must be 0x18");
  SCFA_LAYOUT_ASSERT(offsetof(SNavGoal, aux3) == 0x1C, "SNavGoal::aux3 offset must be 0x1C");
  SCFA_LAYOUT_ASSERT(offsetof(SNavGoal, aux4) == 0x20, "SNavGoal::aux4 offset must be 0x20");
  SCFA_LAYOUT_ASSERT(offsetof(SNavGoal, mPos1) == 0x00, "SNavGoal::mPos1 offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(SNavGoal, mPos2) == 0x10, "SNavGoal::mPos2 offset must be 0x10");
  SCFA_LAYOUT_ASSERT(offsetof(SNavGoal, mLayer) == 0x20, "SNavGoal::mLayer offset must be 0x20");

  /**
   * Owns reflected metadata for `SNavGoal`.
   */
  class SNavGoalTypeInfo final : public scfa::RType
  {
  public:
    /**
     * Preregisters the `SNavGoal` RTTI descriptor with the reflection map.
     */
    SNavGoalTypeInfo();

    /**
     * Releases the reflected field and base vector storage.
     */
    ~SNavGoalTypeInfo() override;

    /**
     * Returns the reflected type label for `SNavGoal`.
     */
    [[nodiscard]] const char* GetName() const override;

    /**
     * Sets the reflected size and finalizes the type.
     */
    void Init() override;
  };

  struct SNavGoalSerializer : scfa::SerSaveLoadHelper<SNavGoal>
  {};

  SCFA_LAYOUT_ASSERT(sizeof(SNavGoalTypeInfo) == 0x64, "SNavGoalTypeInfo size must be 0x64");

  /**
   * Constructs the static `SNavGoalTypeInfo` instance, which preregisters it.
   */
  void register_SNavGoalTypeInfo();

  /**
   * Forces this translation unit's global `SNavGoalSerializer` instance to link into the reflection bootstrap sequence
   * ahead of default-segment consumers that query SNavGoal RTTI during static initialization.
   */
  void register_SNavGoalSerializer();
} // namespace moho
