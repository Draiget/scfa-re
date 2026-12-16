// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "platform/FieldOrder.h"
#include <cstddef>
#include <cstdint>

#include "scfa/core/reflection/Reflection.h"
#include "moho/resource/RResId.h"

namespace moho
{
  class RRuleGameRules;
  struct RBeamBlueprint;
  struct REmitterBlueprint;
  struct RTrailBlueprint;

  /**
   * Reflection type init for the common effect-blueprint base (`sizeof = 0x28`)
   * and fields: `BlueprintId` (+0x08), fidelity flags (+0x24..+0x26).
   */
  struct REffectBlueprint : public scfa::RObject
  {
    SCFA_PACKED_PLACE(std::uint8_t HighFidelity{1}); // +0x24
    SCFA_PACKED_PLACE(std::uint8_t MedFidelity{1});  // +0x25
    SCFA_PACKED_PLACE(std::uint8_t LowFidelity{1});  // +0x26
    RRuleGameRules* mOwnerRules;  // +0x04
    RResId BlueprintId;           // +0x08
    SCFA_RETAIL_PLACE(std::uint8_t HighFidelity{1}); // +0x24
    SCFA_RETAIL_PLACE(std::uint8_t MedFidelity{1});  // +0x25
    SCFA_RETAIL_PLACE(std::uint8_t LowFidelity{1});  // +0x26
    std::uint8_t pad_0027{0};     // +0x27

    /**
     * Initializes the base effect-blueprint lane with null owner, empty
     * resource id, and all fidelity flags enabled.
     */
    REffectBlueprint();

    [[nodiscard]] scfa::RType* GetClass() const override = 0;

    scfa::RRef GetDerivedObjectRef() override = 0;

    /**
     * Releases `BlueprintId` storage and tears down to `scfa::RObject`.
     */
    ~REffectBlueprint() override;

    /**
     * Base effect-blueprint trail cast hook. Returns nullptr.
     */
    [[nodiscard]] virtual RTrailBlueprint* IsTrail();

    /**
     * Base effect-blueprint beam cast hook. Returns nullptr.
     */
    [[nodiscard]] virtual RBeamBlueprint* IsBeam();

    /**
     * Base effect-blueprint emitter cast hook. Returns nullptr.
     */
    [[nodiscard]] virtual REmitterBlueprint* IsEmitter();
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(REffectBlueprint, mOwnerRules) == 0x04,
    "REffectBlueprint::mOwnerRules offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(REffectBlueprint, BlueprintId) == 0x08,
    "REffectBlueprint::BlueprintId offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(REffectBlueprint, HighFidelity) == 0x24,
    "REffectBlueprint::HighFidelity offset must be 0x24"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(REffectBlueprint, MedFidelity) == 0x25,
    "REffectBlueprint::MedFidelity offset must be 0x25"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(REffectBlueprint, LowFidelity) == 0x26,
    "REffectBlueprint::LowFidelity offset must be 0x26"
  );
  SCFA_LAYOUT_ASSERT(sizeof(REffectBlueprint) == 0x28, "REffectBlueprint size must be 0x28");
} // namespace moho
