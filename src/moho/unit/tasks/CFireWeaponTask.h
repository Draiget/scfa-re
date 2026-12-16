// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "moho/core/PartSlab.h"
#include "platform/FieldOrder.h"
#include <cstddef>
#include <cstdint>

#include "moho/ai/CAiTarget.h"
#include "moho/task/CTask.h"

namespace moho
{
  class Unit;
  class UnitWeapon;

  class MOHO_CLANG_EMPTY_BASE_LAYOUT CFireWeaponTask : public CTask, public InstanceCounter<CFireWeaponTask>
  {
  public:
    // Added in our engine implementation (sim_UnitParts, 64-bit): one made for a unit while its part scope is
    // open sits in the block behind the unit (moho/core/PartSlab.h).
    SCFA_PART_SLAB_ALLOCATED
    /**
     * Initializes a reflected fire-task object with null unit/weapon lanes.
     */
    CFireWeaponTask();

    /**
     * Binds this task to a unit weapon, captures its owning unit, and resets
     * the fire clock.
     */
    explicit CFireWeaponTask(UnitWeapon* weapon);

    /**
     * Base teardown only: `InstanceCounter<CFireWeaponTask>`'s -1, then `CTask`.
     */
    ~CFireWeaponTask() override;

    /**
     * Services weapon-fire cooldown, checks target/weapon gates, and triggers
     * a weapon fire when the task is ready.
     */
    int Execute() override;

    /**
     * Loads the reflected base task, weapon pointer, unit pointer, and fire
     * clock from archive storage.
     */
    void MemberDeserialize(scfa::ReadArchive* archive, int version, const scfa::RRef& ownerRef);

    /**
     * Saves the reflected base task, weapon pointer, unit pointer, and fire
     * clock into archive storage.
     */
    void MemberSerialize(scfa::WriteArchive* archive, int version, const scfa::RRef& ownerRef) const;

  public:
    SCFA_PACKED_PLACE(Unit* mUnit);             // 0x1C
    SCFA_PACKED_PLACE(UnitWeapon* mWeapon);     // 0x20
    SCFA_PACKED_PLACE(std::int32_t mFireClock); // 0x24
    std::uint32_t mReserved18;
    SCFA_RETAIL_PLACE(Unit* mUnit);             // 0x1C
    SCFA_RETAIL_PLACE(UnitWeapon* mWeapon);     // 0x20
    SCFA_RETAIL_PLACE(std::int32_t mFireClock); // 0x24
  };

  SCFA_LAYOUT_ASSERT(sizeof(CFireWeaponTask) == 0x28, "CFireWeaponTask size must be 0x28");
  SCFA_LAYOUT_ASSERT(
    offsetof(CFireWeaponTask, mReserved18) == 0x18,
    "CFireWeaponTask::mReserved18 offset must be 0x18"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CFireWeaponTask, mUnit) == 0x1C, "CFireWeaponTask::mUnit offset must be 0x1C");
  SCFA_LAYOUT_ASSERT(offsetof(CFireWeaponTask, mWeapon) == 0x20, "CFireWeaponTask::mWeapon offset must be 0x20");
  SCFA_LAYOUT_ASSERT(offsetof(CFireWeaponTask, mFireClock) == 0x24, "CFireWeaponTask::mFireClock offset must be 0x24");
} // namespace moho
