// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "scfa/core/containers/FastVector.h"
#include "scfa/core/reflection/Reflection.h"
#include "legacy/containers/String.h"
#include "moho/containers/BVSet.h"
#include "moho/entity/EntityCategoryHelper.h"

namespace scfa
{
  class ReadArchive;
  class WriteArchive;
} // namespace scfa

namespace moho
{
  class CArmyStatItem;
  struct RBlueprint;
  struct RUnitBlueprint;

  enum ETriggerOperator : std::int32_t
  {
    TRIGGER_GreaterThan = 0,
    TRIGGER_GreaterThanOrEqual = 1,
    TRIGGER_LessThan = 2,
    TRIGGER_LessThanOrEqual = 3,
  };

  struct SCondition
  {
    static scfa::RType* sType;
    [[nodiscard]] static scfa::RType* StaticGetClass();

    void MemberDeserialize(scfa::ReadArchive* archive);

    void MemberSerialize(scfa::WriteArchive* archive) const;

    CArmyStatItem* mItem;                                // +0x00
    ETriggerOperator mOp;                                // +0x04
    BVSet<const RBlueprint*, EntityCategoryHelper> mCat; // +0x08
    float mVal;                                          // +0x30
    std::uint8_t mPad34[0x04];                           // +0x34
  };

  struct STrigger
  {
    static scfa::RType* sType;
    [[nodiscard]] static scfa::RType* StaticGetClass();

    /**
     * Initializes trigger string state and binds inline fastvector storage for two SCondition lanes.
     */
    STrigger();

    /**
     * Releases condition category bit-storage lanes, resets fastvector storage to inline, and clears trigger name.
     */
    ~STrigger();

    void MemberDeserialize(scfa::ReadArchive* archive);

    void MemberSerialize(scfa::WriteArchive* archive) const;

    fa::string mName;                             // +0x00
    std::uint32_t mUnk1C;                         // +0x1C
    scfa::fastvector_n<SCondition, 2> mConditions; // +0x20 (0x10 header + two inline conditions)
  };
  SCFA_LAYOUT_ASSERT(
    sizeof(scfa::fastvector_n<SCondition, 2>) == 0x80,
    "fastvector_n<SCondition, 2> size must be 0x80"
  );

  SCFA_LAYOUT_ASSERT(sizeof(SCondition) == 0x38, "SCondition size must be 0x38");
  SCFA_LAYOUT_ASSERT(offsetof(SCondition, mItem) == 0x00, "SCondition::mItem offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(SCondition, mOp) == 0x04, "SCondition::mOp offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(SCondition, mCat) == 0x08, "SCondition::mCat offset must be 0x08");
  SCFA_LAYOUT_ASSERT(offsetof(SCondition, mVal) == 0x30, "SCondition::mVal offset must be 0x30");

  SCFA_LAYOUT_ASSERT(sizeof(STrigger) == 0xA0, "STrigger size must be 0xA0");
  SCFA_LAYOUT_ASSERT(offsetof(STrigger, mName) == 0x00, "STrigger::mName offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(STrigger, mConditions) == 0x20, "STrigger::mConditions offset must be 0x20");

  void register_ETriggerOperatorTypeInfo();

  void register_ETriggerOperatorPrimitiveSerializer();

  void register_SConditionTypeInfo();

  void register_STriggerTypeInfo();

  void register_desktop_path_string();

  void register_fastvector_SCondition_type();

  void register_shared_ptr_STrigger_type();

  void register_map_RUnitBlueprintFloat_type();

  void register_stats_CArmyStatItem_type();

  void register_map_StringCArmyStatItemPtr_type();
} // namespace moho
