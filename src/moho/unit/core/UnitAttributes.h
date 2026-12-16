// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "platform/FieldOrder.h"
#include <cstddef>
#include <cstdint>

#include "moho/entity/EntityCategoryReflection.h"

namespace scfa
{
  class ReadArchive;
  class WriteArchive;
  class RType;
} // namespace scfa

namespace moho
{
  struct RUnitBlueprint;
  class RRuleGameRulesImpl;

  /**
   * `UnitAttributes` layout.
   */
  struct UnitAttributes
  {
    SCFA_PACKED_PLACE(const RUnitBlueprint* blueprint);
    SCFA_PACKED_PLACE(EntityCategorySet restrictionCategory);
    SCFA_PACKED_PLACE(float spawnElevationOffset); // also written by Unit:SetElevation
    SCFA_PACKED_PLACE(float moveSpeedMult);        // also written by Unit:SetSpeedMult
    SCFA_PACKED_PLACE(float accelerationMult);
    SCFA_PACKED_PLACE(float turnMult);
    SCFA_PACKED_PLACE(float breakOffTriggerMult);
    SCFA_PACKED_PLACE(float breakOffDistanceMult);
    SCFA_PACKED_PLACE(float consumptionPerSecondEnergy);
    SCFA_PACKED_PLACE(float consumptionPerSecondMass);
    SCFA_PACKED_PLACE(float productionPerSecondEnergy);
    SCFA_PACKED_PLACE(float productionPerSecondMass);
    SCFA_PACKED_PLACE(float buildRate);
    SCFA_PACKED_PLACE(float regenRate);
    SCFA_PACKED_PLACE(std::uint32_t commandCapsMask); // RULEUCC_* bits, e.g. Pause=0x20000
    SCFA_PACKED_PLACE(std::uint32_t toggleCapsMask);  // RULEUTC_* bits, e.g. GenericToggle=0x40
    SCFA_PACKED_PLACE(bool mReclaimable);
    SCFA_PACKED_PLACE(bool mCapturable);
    SCFA_PACKED_PLACE(std::uint8_t unknown_006A);
    SCFA_PACKED_PLACE(std::uint8_t unknown_006B);
    SCFA_PACKED_PLACE(std::uint32_t unknown_006C);
    SCFA_RETAIL_PLACE(const RUnitBlueprint* blueprint);
    std::uint32_t unknown_0004;
    SCFA_RETAIL_PLACE(EntityCategorySet restrictionCategory);
    SCFA_RETAIL_PLACE(float spawnElevationOffset); // also written by Unit:SetElevation
    SCFA_RETAIL_PLACE(float moveSpeedMult);        // also written by Unit:SetSpeedMult
    SCFA_RETAIL_PLACE(float accelerationMult);
    SCFA_RETAIL_PLACE(float turnMult);
    SCFA_RETAIL_PLACE(float breakOffTriggerMult);
    SCFA_RETAIL_PLACE(float breakOffDistanceMult);
    SCFA_RETAIL_PLACE(float consumptionPerSecondEnergy);
    SCFA_RETAIL_PLACE(float consumptionPerSecondMass);
    SCFA_RETAIL_PLACE(float productionPerSecondEnergy);
    SCFA_RETAIL_PLACE(float productionPerSecondMass);
    SCFA_RETAIL_PLACE(float buildRate);
    SCFA_RETAIL_PLACE(float regenRate);
    SCFA_RETAIL_PLACE(std::uint32_t commandCapsMask); // RULEUCC_* bits, e.g. Pause=0x20000
    SCFA_RETAIL_PLACE(std::uint32_t toggleCapsMask);  // RULEUTC_* bits, e.g. GenericToggle=0x40
    SCFA_RETAIL_PLACE(bool mReclaimable);
    SCFA_RETAIL_PLACE(bool mCapturable);
    SCFA_RETAIL_PLACE(std::uint8_t unknown_006A);
    SCFA_RETAIL_PLACE(std::uint8_t unknown_006B);
    SCFA_RETAIL_PLACE(std::uint32_t unknown_006C);

    static scfa::RType* sType;
    UnitAttributes() = default;

    /**
     * Seeds runtime attribute lanes from blueprint defaults, initializes the category universe from rules
     * empty-category lookup, and restores command/ toggle capability masks.
     */
    UnitAttributes(const RUnitBlueprint* blueprint, const RRuleGameRulesImpl* rules);

    /**
     * Returns the cached reflection descriptor for `UnitAttributes`.
     */
    [[nodiscard]] static scfa::RType* StaticGetClass();

    /**
     * Deserializes pointer/category/float/caps/bool lanes into one
     * `UnitAttributes` object.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Serializes pointer/category/float/caps/bool lanes from one
     * `UnitAttributes` object.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;
  };

  /**
   * Constructs/preregisters RTTI metadata for `UnitAttributes`.
   */
  [[nodiscard]] scfa::RType* preregister_UnitAttributesTypeInfo();
} // namespace moho
