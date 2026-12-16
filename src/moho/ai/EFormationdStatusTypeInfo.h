// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "scfa/core/reflection/Reflection.h"

namespace moho
{
  enum EFormationdStatus : std::int32_t
  {
    FORMATIONSTATUS_FormationUpdated = 0,
    FORMATIONSTATUS_FormationAtGoal = 1,
  };

  SCFA_LAYOUT_ASSERT(sizeof(EFormationdStatus) == 0x4, "EFormationdStatus size must be 0x4");

  class EFormationdStatusTypeInfo final : public scfa::REnumType
  {
  public:
    /**
     * Preregisters the enum type descriptor for `EFormationdStatus` with the reflection registry.
     */
    EFormationdStatusTypeInfo();

    ~EFormationdStatusTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;

  private:
    void AddEnums();
  };

  SCFA_LAYOUT_ASSERT(sizeof(EFormationdStatusTypeInfo) == 0x78, "EFormationdStatusTypeInfo size must be 0x78");
  /**
   * Constructs and pre-registers the EFormationdStatus enum descriptor.
   */
  void register_EFormationdStatusTypeInfo();
} // namespace moho
