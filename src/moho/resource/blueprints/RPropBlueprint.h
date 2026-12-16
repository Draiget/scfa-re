// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "platform/FieldOrder.h"
#include <cstddef>
#include <cstdint>

#include "scfa/core/reflection/Reflection.h"
#include "moho/entity/REntityBlueprint.h"
#include "moho/resource/RResId.h"

namespace scfa
{
  class ReadArchive;
  class RRef;
  class SerConstructResult;
  class SerSaveConstructArgsResult;
  class WriteArchive;
} // namespace scfa

namespace moho
{
  /**
   * Reflection type init for `RPropBlueprintDisplay`
   * (`MeshBlueprint` at +0x00, `UniformScale` at +0x1C, size 0x20).
   */
  struct RPropBlueprintDisplay
  {
    RResId MeshBlueprint;
    float UniformScale;
  };

  /**
   * Reflection type init for `RPropBlueprintDefense`
   * (`MaxHealth` +0x00, `Health` +0x04, size 0x08).
   */
  struct RPropBlueprintDefense
  {
    float MaxHealth;
    float Health;
  };

  /**
   * Reflection type init for `RPropBlueprintEconomy`
   * (`ReclaimMassMax` +0x00, `ReclaimEnergyMax` +0x04, size 0x08).
   */
  struct RPropBlueprintEconomy
  {
    float ReclaimMassMax;
    float ReclaimEnergyMax;
  };

  /**
   * Reflection type init sets `sizeof(RPropBlueprint) = 0x1AC` and
   * registers nested fields: `Display` (+0x17C), `Defense` (+0x19C),
   * `Economy` (+0x1A4).
   */
  struct RPropBlueprint : public REntityBlueprint
  {
    /**
     * Reads the owning rules and the blueprint id and hands back the rules' own `RPropBlueprint` (owned by the rules,
     * so the archive may not delete it). Inlined into `SerConstructHelper<RPropBlueprint>::Construct`.
     */
    static void MemberConstruct(
      scfa::ReadArchive& archive,
      int version,
      const scfa::RRef& ownerRef,
      scfa::SerConstructResult& result
    );

    /**
     * Saves the owning rules (unowned) and the blueprint id for
     * `MemberConstruct` to look the blueprint up by.
     */
    void MemberSaveConstructArgs(
      scfa::WriteArchive& archive,
      int version,
      const scfa::RRef& ownerRef,
      scfa::SerSaveConstructArgsResult& result
    );

    SCFA_PACKED_PLACE(RPropBlueprintDefense Defense);
    SCFA_PACKED_PLACE(RPropBlueprintEconomy Economy);
    RPropBlueprintDisplay Display;
    SCFA_RETAIL_PLACE(RPropBlueprintDefense Defense);
    SCFA_RETAIL_PLACE(RPropBlueprintEconomy Economy);
    static scfa::RType* sType;

    /**
     * Runs base entity-blueprint construction with `(owner, resId)` and seeds
     * prop display/defense/economy defaults.
     */
    RPropBlueprint(RRuleGameRules* owner, const RResId& resId);

    /**
     * Local source-compat convenience constructor for scratch/default lanes.
     */
    RPropBlueprint();

    /**
     * Releases `Display.MeshBlueprint.name` storage (the only lane `RPropBlueprint` owns beyond its base), then chains
     * into `REntityBlueprint` destruction.
     */
    ~RPropBlueprint() override;

    /**
     * Returns cached reflection descriptor for `RPropBlueprint`.
     */
    [[nodiscard]] scfa::RType* GetClass() const override;

    /**
     * Packs `{this, GetClass()}` as a reflection reference handle.
     */
    scfa::RRef GetDerivedObjectRef() override;

    /**
     * Runs base entity-blueprint init and canonicalizes `Display.MeshBlueprint`
     * to a completed, lowercase, slash-normalized resource path.
     */
    void OnInitBlueprint() override;
  };
} // namespace moho
