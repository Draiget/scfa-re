// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "legacy/containers/String.h"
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
   * Reflection type init for `RTrailBlueprint` (`sizeof = 0x80`) and fields:
   * `Lifetime` (+0x28), `TrailLength` (+0x2C), `StartSize` (+0x30),
   * `SortOrder` (+0x34), `BlendMode` (+0x38), `LODCutoff` (+0x3C),
   * `EmitIfVisible` (+0x40), `CatchupEmit` (+0x41),
   * `TextureRepeatRate` (+0x44), `RepeatTexture` (+0x48),
   * `RampTexture` (+0x64).
   */
  struct RTrailBlueprint : public REffectBlueprint
  {
    /**
     * Reads the owning rules and the blueprint id and hands back the rules' own `RTrailBlueprint` (owned by the rules,
     * so the archive may not delete it). Inlined into `SerConstructHelper<RTrailBlueprint>::Construct`.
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

    float Lifetime;                   // +0x28
    float TrailLength;                // +0x2C
    float StartSize;                  // +0x30
    float SortOrder;                  // +0x34
    std::int32_t BlendMode;           // +0x38
    float LODCutoff;                  // +0x3C
    std::uint8_t EmitIfVisible;       // +0x40
    std::uint8_t CatchupEmit;         // +0x41
    std::uint8_t pad_0042_0044[0x02]; // +0x42
    float TextureRepeatRate;          // +0x44
    fa::string RepeatTexture;         // +0x48
    fa::string RampTexture;           // +0x64
    static scfa::RType* sType;

    /**
     * Initializes trail-blueprint defaults and empty texture string storage.
     */
    RTrailBlueprint();

    /**
     * Releases trail texture string storage and resets base resource-id storage.
     */
    ~RTrailBlueprint() override;

    /**
     * Returns cached reflection descriptor for `RTrailBlueprint`.
     */
    [[nodiscard]] scfa::RType* GetClass() const override;

    /**
     * Packs `{this, GetClass()}` as a reflection reference handle.
     */
    scfa::RRef GetDerivedObjectRef() override;

    /**
     * Trail cast hook for effect-blueprint unions. Returns `this`.
     */
    [[nodiscard]] RTrailBlueprint* IsTrail() override;
  };

  SCFA_LAYOUT_ASSERT(offsetof(RTrailBlueprint, Lifetime) == 0x28, "RTrailBlueprint::Lifetime offset must be 0x28");
  SCFA_LAYOUT_ASSERT(
    offsetof(RTrailBlueprint, TrailLength) == 0x2C,
    "RTrailBlueprint::TrailLength offset must be 0x2C"
  );
  SCFA_LAYOUT_ASSERT(offsetof(RTrailBlueprint, StartSize) == 0x30, "RTrailBlueprint::StartSize offset must be 0x30");
  SCFA_LAYOUT_ASSERT(offsetof(RTrailBlueprint, SortOrder) == 0x34, "RTrailBlueprint::SortOrder offset must be 0x34");
  SCFA_LAYOUT_ASSERT(offsetof(RTrailBlueprint, BlendMode) == 0x38, "RTrailBlueprint::BlendMode offset must be 0x38");
  SCFA_LAYOUT_ASSERT(offsetof(RTrailBlueprint, LODCutoff) == 0x3C, "RTrailBlueprint::LODCutoff offset must be 0x3C");
  SCFA_LAYOUT_ASSERT(
    offsetof(RTrailBlueprint, EmitIfVisible) == 0x40,
    "RTrailBlueprint::EmitIfVisible offset must be 0x40"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RTrailBlueprint, CatchupEmit) == 0x41,
    "RTrailBlueprint::CatchupEmit offset must be 0x41"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RTrailBlueprint, TextureRepeatRate) == 0x44,
    "RTrailBlueprint::TextureRepeatRate offset must be 0x44"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RTrailBlueprint, RepeatTexture) == 0x48,
    "RTrailBlueprint::RepeatTexture offset must be 0x48"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RTrailBlueprint, RampTexture) == 0x64,
    "RTrailBlueprint::RampTexture offset must be 0x64"
  );
  SCFA_LAYOUT_ASSERT(sizeof(RTrailBlueprint) == 0x80, "RTrailBlueprint size must be 0x80");
} // namespace moho
