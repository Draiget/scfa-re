// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "platform/FieldOrder.h"
#include <cstddef>

#include "scfa/core/reflection/Reflection.h"

namespace scfa
{
  class ReadArchive;
  class WriteArchive;
  struct SerHelperBase;
} // namespace scfa

namespace moho
{
  struct RProjectileBlueprint;

  /**
   * Address-backed projectile attribute payload used by projectile serialization.
   *
   * Layout from:
   */
  struct CProjectileAttributes
  {
    /**
     * Saves this object's members.
     */
    void MemberSerialize(scfa::WriteArchive* archive, int version, const scfa::RRef& ownerRef) const;

    /**
     * Loads this object's members.
     */
    void MemberDeserialize(scfa::ReadArchive* archive, int version, const scfa::RRef& ownerRef);

    /**
     * Initializes projectile zig-zag/detonation override lanes to unset
     * sentinel values and clears blueprint pointer ownership.
     */
    CProjectileAttributes() noexcept;

    /**
     * Initializes one projectile-attributes payload from a blueprint pointer
     * while keeping zig-zag/detonation override lanes unset.
     */
    explicit CProjectileAttributes(RProjectileBlueprint* blueprint) noexcept;

    SCFA_PACKED_PLACE(RProjectileBlueprint* mBlueprint); // +0x00
    SCFA_PACKED_PLACE(float mDetonateAboveHeight);       // +0x0C
    SCFA_PACKED_PLACE(float mDetonateBelowHeight);       // +0x10
    SCFA_RETAIL_PLACE(RProjectileBlueprint* mBlueprint); // +0x00
    float mMaxZigZag;                 // +0x04
    float mZigZagFrequency;           // +0x08
    SCFA_RETAIL_PLACE(float mDetonateAboveHeight); // +0x0C
    SCFA_RETAIL_PLACE(float mDetonateBelowHeight); // +0x10

    static scfa::RType* sType;
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(CProjectileAttributes, mBlueprint) == 0x00,
    "CProjectileAttributes::mBlueprint offset must be 0x00"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CProjectileAttributes, mMaxZigZag) == 0x04,
    "CProjectileAttributes::mMaxZigZag offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CProjectileAttributes, mZigZagFrequency) == 0x08,
    "CProjectileAttributes::mZigZagFrequency offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CProjectileAttributes, mDetonateAboveHeight) == 0x0C,
    "CProjectileAttributes::mDetonateAboveHeight offset must be 0x0C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CProjectileAttributes, mDetonateBelowHeight) == 0x10,
    "CProjectileAttributes::mDetonateBelowHeight offset must be 0x10"
  );
  SCFA_LAYOUT_ASSERT(sizeof(CProjectileAttributes) == 0x14, "CProjectileAttributes size must be 0x14");

  class CProjectileAttributesTypeInfo final : public scfa::RType
  {
  public:
    /**
     * Preregisters `CProjectileAttributes` reflection metadata at startup.
     */
    CProjectileAttributesTypeInfo();

    ~CProjectileAttributesTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(CProjectileAttributesTypeInfo) == 0x64, "CProjectileAttributesTypeInfo size must be 0x64");

  /**
   * Constructs/preregisters `CProjectileAttributesTypeInfo`.
   */
  void register_CProjectileAttributesTypeInfo();
} // namespace moho
