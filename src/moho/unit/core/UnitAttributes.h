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
    SCFA_PACKED_PLACE(const RUnitBlueprint* blueprint);       // +0x00
    SCFA_PACKED_PLACE(EntityCategorySet restrictionCategory); // +0x08
    SCFA_PACKED_PLACE(float spawnElevationOffset);            // +0x30 (also written by Unit:SetElevation)
    SCFA_PACKED_PLACE(float moveSpeedMult);                   // +0x34 (also written by Unit:SetSpeedMult)
    SCFA_PACKED_PLACE(float accelerationMult);                // +0x38
    SCFA_PACKED_PLACE(float turnMult);                        // +0x3C
    SCFA_PACKED_PLACE(float breakOffTriggerMult);             // +0x40
    SCFA_PACKED_PLACE(float breakOffDistanceMult);            // +0x44
    SCFA_PACKED_PLACE(float consumptionPerSecondEnergy);      // +0x48
    SCFA_PACKED_PLACE(float consumptionPerSecondMass);        // +0x4C
    SCFA_PACKED_PLACE(float productionPerSecondEnergy);       // +0x50
    SCFA_PACKED_PLACE(float productionPerSecondMass);         // +0x54
    SCFA_PACKED_PLACE(float buildRate);                       // +0x58
    SCFA_PACKED_PLACE(float regenRate);                       // +0x5C
    SCFA_PACKED_PLACE(std::uint32_t commandCapsMask);         // +0x60 (RULEUCC_* bits, e.g. Pause=0x20000)
    SCFA_PACKED_PLACE(std::uint32_t toggleCapsMask);          // +0x64 (RULEUTC_* bits, e.g. GenericToggle=0x40)
    SCFA_PACKED_PLACE(bool mReclaimable);                     // +0x68
    SCFA_PACKED_PLACE(bool mCapturable);                      // +0x69
    SCFA_PACKED_PLACE(std::uint8_t unknown_006A);             // +0x6A
    SCFA_PACKED_PLACE(std::uint8_t unknown_006B);             // +0x6B
    SCFA_PACKED_PLACE(std::uint32_t unknown_006C);            // +0x6C
    SCFA_RETAIL_PLACE(const RUnitBlueprint* blueprint);       // +0x00
    std::uint32_t unknown_0004;            // +0x04
    SCFA_RETAIL_PLACE(EntityCategorySet restrictionCategory); // +0x08
    SCFA_RETAIL_PLACE(float spawnElevationOffset);            // +0x30 (also written by Unit:SetElevation)
    SCFA_RETAIL_PLACE(float moveSpeedMult);                   // +0x34 (also written by Unit:SetSpeedMult)
    SCFA_RETAIL_PLACE(float accelerationMult);                // +0x38
    SCFA_RETAIL_PLACE(float turnMult);                        // +0x3C
    SCFA_RETAIL_PLACE(float breakOffTriggerMult);             // +0x40
    SCFA_RETAIL_PLACE(float breakOffDistanceMult);            // +0x44
    SCFA_RETAIL_PLACE(float consumptionPerSecondEnergy);      // +0x48
    SCFA_RETAIL_PLACE(float consumptionPerSecondMass);        // +0x4C
    SCFA_RETAIL_PLACE(float productionPerSecondEnergy);       // +0x50
    SCFA_RETAIL_PLACE(float productionPerSecondMass);         // +0x54
    SCFA_RETAIL_PLACE(float buildRate);                       // +0x58
    SCFA_RETAIL_PLACE(float regenRate);                       // +0x5C
    SCFA_RETAIL_PLACE(std::uint32_t commandCapsMask);         // +0x60 (RULEUCC_* bits, e.g. Pause=0x20000)
    SCFA_RETAIL_PLACE(std::uint32_t toggleCapsMask);          // +0x64 (RULEUTC_* bits, e.g. GenericToggle=0x40)
    SCFA_RETAIL_PLACE(bool mReclaimable);                     // +0x68
    SCFA_RETAIL_PLACE(bool mCapturable);                      // +0x69
    SCFA_RETAIL_PLACE(std::uint8_t unknown_006A);             // +0x6A
    SCFA_RETAIL_PLACE(std::uint8_t unknown_006B);             // +0x6B
    SCFA_RETAIL_PLACE(std::uint32_t unknown_006C);            // +0x6C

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

  SCFA_LAYOUT_ASSERT(offsetof(UnitAttributes, blueprint) == 0x00, "UnitAttributes::blueprint offset must be 0x00");
  SCFA_LAYOUT_ASSERT(
    offsetof(UnitAttributes, unknown_0004) == 0x04,
    "UnitAttributes::unknown_0004 offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UnitAttributes, restrictionCategory) == 0x08,
    "UnitAttributes::restrictionCategory offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UnitAttributes, spawnElevationOffset) == 0x30,
    "UnitAttributes::spawnElevationOffset offset must be 0x30"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UnitAttributes, moveSpeedMult) == 0x34,
    "UnitAttributes::moveSpeedMult offset must be 0x34"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UnitAttributes, accelerationMult) == 0x38,
    "UnitAttributes::accelerationMult offset must be 0x38"
  );
  SCFA_LAYOUT_ASSERT(offsetof(UnitAttributes, turnMult) == 0x3C, "UnitAttributes::turnMult offset must be 0x3C");
  SCFA_LAYOUT_ASSERT(
    offsetof(UnitAttributes, breakOffTriggerMult) == 0x40,
    "UnitAttributes::breakOffTriggerMult offset must be 0x40"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UnitAttributes, breakOffDistanceMult) == 0x44,
    "UnitAttributes::breakOffDistanceMult offset must be 0x44"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UnitAttributes, consumptionPerSecondEnergy) == 0x48,
    "UnitAttributes::consumptionPerSecondEnergy offset must be 0x48"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UnitAttributes, consumptionPerSecondMass) == 0x4C,
    "UnitAttributes::consumptionPerSecondMass offset must be 0x4C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UnitAttributes, productionPerSecondEnergy) == 0x50,
    "UnitAttributes::productionPerSecondEnergy offset must be 0x50"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UnitAttributes, productionPerSecondMass) == 0x54,
    "UnitAttributes::productionPerSecondMass offset must be 0x54"
  );
  SCFA_LAYOUT_ASSERT(offsetof(UnitAttributes, buildRate) == 0x58, "UnitAttributes::buildRate offset must be 0x58");
  SCFA_LAYOUT_ASSERT(offsetof(UnitAttributes, regenRate) == 0x5C, "UnitAttributes::regenRate offset must be 0x5C");
  SCFA_LAYOUT_ASSERT(
    offsetof(UnitAttributes, commandCapsMask) == 0x60,
    "UnitAttributes::commandCapsMask offset must be 0x60"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UnitAttributes, toggleCapsMask) == 0x64,
    "UnitAttributes::toggleCapsMask offset must be 0x64"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UnitAttributes, mReclaimable) == 0x68,
    "UnitAttributes::mReclaimable offset must be 0x68"
  );
  SCFA_LAYOUT_ASSERT(offsetof(UnitAttributes, mCapturable) == 0x69, "UnitAttributes::mCapturable offset must be 0x69");
  SCFA_LAYOUT_ASSERT(
    offsetof(UnitAttributes, unknown_006A) == 0x6A,
    "UnitAttributes::unknown_006A offset must be 0x6A"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UnitAttributes, unknown_006B) == 0x6B,
    "UnitAttributes::unknown_006B offset must be 0x6B"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UnitAttributes, unknown_006C) == 0x6C,
    "UnitAttributes::unknown_006C offset must be 0x6C"
  );
  SCFA_LAYOUT_ASSERT(sizeof(UnitAttributes) == 0x70, "UnitAttributes size must be 0x70");

  /**
   * Constructs/preregisters RTTI metadata for `UnitAttributes`.
   */
  [[nodiscard]] scfa::RType* preregister_UnitAttributesTypeInfo();
} // namespace moho
