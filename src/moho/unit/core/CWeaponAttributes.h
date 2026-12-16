// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "legacy/containers/String.h"
// `GetMaxRadius` below reads `RUnitBlueprintWeapon::MaxRadius` and has to stay
// inline -- so the full blueprint definition is needed here, not a forward
// declaration.
#include "moho/resource/blueprints/RUnitBlueprint.h"

namespace scfa
{
  class RType;
}

namespace moho
{
  /**
   * `CWeaponAttributes` layout.
   */
  struct CWeaponAttributes
  {
    /**
     * Saves this object's members.
     */
    void MemberSerialize(scfa::WriteArchive* archive);

    /**
     * Loads this object's members.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    RUnitBlueprintWeapon* mBlueprint; // +0x00
    /**
     * Negative means "not overridden": the getter falls back to the
     * blueprint's own value.
     */
    float mFiringTolerance; // +0x04
    float mRateOfFire;      // +0x08
    float mMinRadius;       // +0x0C
    float mMaxRadius;       // +0x10
    float mMinRadiusSq;     // +0x14
    float mMaxRadiusSq;     // +0x18
    float mMaxHeightDiff;   // +0x1C
    fa::string mType;       // +0x20
    float mDamageRadius;    // +0x3C
    float mDamage;          // +0x40
    float mUnknown_0044;    // +0x44
    float mUnknown_0048;    // +0x48

    /**
     * Initializes the weapon attribute lanes and derives radius squares when
     * a blueprint pointer is supplied.
     */
    explicit CWeaponAttributes(RUnitBlueprintWeapon* blueprint);

    /**
     * Replaces the stored type string with the provided value.
     */
    void SetType(fa::string type);

    /**
     * Returns the explicit local type string when present; otherwise returns
     * the backing blueprint damage-type string.
     */
    [[nodiscard]] fa::string GetName() const;

    /**
     * Three independent expansions carry the same three instructions - `CAiAttackerImpl::GetMaxWeaponRange` and again
     * -- once per loop iteration, twice per weapon; - `RDebugWeapons::OnTick`.
     */
    [[nodiscard]] float GetMaxRadius() const noexcept
    {
      return (mMaxRadius < 0.0f) ? mBlueprint->MaxRadius : mMaxRadius;
    }

    /**
     * Returns effective damage (`local` override or blueprint default).
     */
    [[nodiscard]] float GetDamage() const;
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(CWeaponAttributes, mBlueprint) == 0x00,
    "CWeaponAttributes::mBlueprint offset must be 0x00"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CWeaponAttributes, mFiringTolerance) == 0x04,
    "CWeaponAttributes::mFiringTolerance offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CWeaponAttributes, mRateOfFire) == 0x08,
    "CWeaponAttributes::mRateOfFire offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CWeaponAttributes, mMinRadius) == 0x0C,
    "CWeaponAttributes::mMinRadius offset must be 0x0C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CWeaponAttributes, mMaxRadius) == 0x10,
    "CWeaponAttributes::mMaxRadius offset must be 0x10"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CWeaponAttributes, mMinRadiusSq) == 0x14,
    "CWeaponAttributes::mMinRadiusSq offset must be 0x14"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CWeaponAttributes, mMaxRadiusSq) == 0x18,
    "CWeaponAttributes::mMaxRadiusSq offset must be 0x18"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CWeaponAttributes, mMaxHeightDiff) == 0x1C,
    "CWeaponAttributes::mMaxHeightDiff offset must be 0x1C"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CWeaponAttributes, mType) == 0x20, "CWeaponAttributes::mType offset must be 0x20");
  SCFA_LAYOUT_ASSERT(
    offsetof(CWeaponAttributes, mDamageRadius) == 0x3C,
    "CWeaponAttributes::mDamageRadius offset must be 0x3C"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CWeaponAttributes, mDamage) == 0x40, "CWeaponAttributes::mDamage offset must be 0x40");
  SCFA_LAYOUT_ASSERT(
    offsetof(CWeaponAttributes, mUnknown_0044) == 0x44,
    "CWeaponAttributes::mUnknown_0044 offset must be 0x44"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CWeaponAttributes, mUnknown_0048) == 0x48,
    "CWeaponAttributes::mUnknown_0048 offset must be 0x48"
  );
  SCFA_LAYOUT_ASSERT(sizeof(CWeaponAttributes) == 0x4C, "CWeaponAttributes size must be 0x4C");
} // namespace moho
