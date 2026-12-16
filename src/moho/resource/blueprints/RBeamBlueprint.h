// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "legacy/containers/String.h"
#include "moho/math/Vector4f.h"
#include "moho/resource/blueprints/REffectBlueprint.h"

namespace scfa
{
  class RRef;
  class RType;
} // namespace scfa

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
   * Reflection type init for `RBeamBlueprint` (`sizeof = 0x84`) and fields:
   * `Length` (+0x28), `Lifetime` (+0x2C), `Thickness` (+0x30),
   * `UShift` (+0x34), `VShift` (+0x38), `TextureName` (+0x3C),
   * `StartColor` (+0x58), `EndColor` (+0x68), `LODCutoff` (+0x78),
   * `RepeatRate` (+0x7C), `BlendMode` (+0x80).
   */
  struct RBeamBlueprint : public REffectBlueprint
  {
    /**
     * Reads the owning rules and the blueprint id and hands back the rules' own `RBeamBlueprint` (owned by the rules,
     * so the archive may not delete it). Inlined into `SerConstructHelper<RBeamBlueprint>::Construct`.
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

    /**
     * Initializes base effect-blueprint ownership lanes and beam defaults:
     * length/lifetime/thickness, texture/color ramps, LOD cutoff, and blend mode.
     */
    RBeamBlueprint();

    /**
     * Releases beam texture string storage and resets base resource-id storage.
     */
    ~RBeamBlueprint() override;

    float Length{10.0f};                         // +0x28
    float Lifetime{1.0f};                        // +0x2C
    float Thickness{1.0f};                       // +0x30
    float UShift{0.0f};                          // +0x34
    float VShift{0.0f};                          // +0x38
    fa::string TextureName;                      // +0x3C
    Vector4f StartColor{1.0f, 1.0f, 1.0f, 0.0f}; // +0x58
    Vector4f EndColor{1.0f, 1.0f, 1.0f, 0.0f};   // +0x68
    float LODCutoff{200.0f};                     // +0x78
    float RepeatRate{0.0f};                      // +0x7C
    std::int32_t BlendMode{3};                   // +0x80
    static scfa::RType* sType;

    /**
     * Returns cached reflection descriptor for `RBeamBlueprint`.
     */
    [[nodiscard]] scfa::RType* GetClass() const override;

    /**
     * Packs `{this, GetClass()}` as a reflection reference handle.
     */
    scfa::RRef GetDerivedObjectRef() override;

    /**
     * Beam cast hook for effect-blueprint unions. Returns `this`.
     */
    [[nodiscard]] RBeamBlueprint* IsBeam() override;
  };

  SCFA_LAYOUT_ASSERT(offsetof(RBeamBlueprint, Length) == 0x28, "RBeamBlueprint::Length offset must be 0x28");
  SCFA_LAYOUT_ASSERT(offsetof(RBeamBlueprint, Lifetime) == 0x2C, "RBeamBlueprint::Lifetime offset must be 0x2C");
  SCFA_LAYOUT_ASSERT(offsetof(RBeamBlueprint, Thickness) == 0x30, "RBeamBlueprint::Thickness offset must be 0x30");
  SCFA_LAYOUT_ASSERT(offsetof(RBeamBlueprint, UShift) == 0x34, "RBeamBlueprint::UShift offset must be 0x34");
  SCFA_LAYOUT_ASSERT(offsetof(RBeamBlueprint, VShift) == 0x38, "RBeamBlueprint::VShift offset must be 0x38");
  SCFA_LAYOUT_ASSERT(offsetof(RBeamBlueprint, TextureName) == 0x3C, "RBeamBlueprint::TextureName offset must be 0x3C");
  SCFA_LAYOUT_ASSERT(offsetof(RBeamBlueprint, StartColor) == 0x58, "RBeamBlueprint::StartColor offset must be 0x58");
  SCFA_LAYOUT_ASSERT(offsetof(RBeamBlueprint, EndColor) == 0x68, "RBeamBlueprint::EndColor offset must be 0x68");
  SCFA_LAYOUT_ASSERT(offsetof(RBeamBlueprint, LODCutoff) == 0x78, "RBeamBlueprint::LODCutoff offset must be 0x78");
  SCFA_LAYOUT_ASSERT(offsetof(RBeamBlueprint, RepeatRate) == 0x7C, "RBeamBlueprint::RepeatRate offset must be 0x7C");
  SCFA_LAYOUT_ASSERT(offsetof(RBeamBlueprint, BlendMode) == 0x80, "RBeamBlueprint::BlendMode offset must be 0x80");
  SCFA_LAYOUT_ASSERT(sizeof(RBeamBlueprint) == 0x84, "RBeamBlueprint size must be 0x84");
} // namespace moho
