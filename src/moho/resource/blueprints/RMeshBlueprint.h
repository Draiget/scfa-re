// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include <memory>
#include "scfa/core/reflection/Reflection.h"
#include "legacy/containers/Vector.h"
#include "moho/resource/blueprints/RBlueprint.h"
#include "moho/resource/blueprints/RMeshBlueprintLODTypeInfo.h"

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
  class RScmResource;

  /**
   * Reflection type init for a single mesh LOD descriptor (`sizeof = 0xCC`).
   */
  struct RMeshBlueprintLOD
  {
    fa::string mMeshName;        // +0x00
    fa::string mAlbedoName;      // +0x1C
    fa::string mNormalsName;     // +0x38
    fa::string mSpecularName;    // +0x54
    fa::string mLookupName;      // +0x70
    fa::string mSecondaryName;   // +0x8C
    fa::string mShaderName;      // +0xA8
    float mLodCutoff{1000.0f};   // +0xC4
    std::uint8_t mScrolling{0};  // +0xC8
    std::uint8_t mOcclude{0};    // +0xC9
    std::uint8_t mSilhouette{0}; // +0xCA
    std::uint8_t mPadCB{0};      // +0xCB

    /**
     * Default-initializes one mesh LOD descriptor with empty string lanes,
     * default cutoff, and disabled bool flags.
     */
    RMeshBlueprintLOD();

    /**
     * Copy-constructs one mesh LOD descriptor including all path string lanes
     * and scalar flags.
     */
    RMeshBlueprintLOD(const RMeshBlueprintLOD& other);

    /**
     * Releases the seven path-name lanes.
     */
    ~RMeshBlueprintLOD();

    /**
     * Copy-assigns every LOD field in-place: 7 `fa::string` lanes via `std::string::assign(src, 0, npos)`, the
     * `mLodCutoff` float, and the three `{mScrolling, mOcclude, mSilhouette}` byte flags.
     */
    RMeshBlueprintLOD& operator=(const RMeshBlueprintLOD& other);

    /**
     * Resolves mesh/material texture names for this LOD from source path and fallback naming rules (`_lod%d.scm`,
     * `_albedo.dds`, `_normalsTS.dds`, `_SpecTeam.dds`, `_lookup.dds`).
     */
    void Init(const fa::string& sourcePath, std::uint32_t lodIndex);
  };

  /**
   * Reflection type init for `RMeshBlueprint` (`sizeof = 0x80`) and fields:
   * `LODs` (+0x60), `IconFadeInZoom` (+0x70), `SortOrder` (+0x74),
   * `UniformScale` (+0x78), `StraddleWater` (+0x7C).
   */
  struct RMeshBlueprint : public RBlueprint
  {
    /**
     * Reads the owning rules and the blueprint id and hands back the rules' own `RMeshBlueprint` (owned by the rules,
     * so the archive may not delete it). Inlined into `SerConstructHelper<RMeshBlueprint>::Construct`.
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

    fa::vector<RMeshBlueprintLOD> mLods; // +0x60
    float mIconFadeInZoom{0.0f};         // +0x70
    float mSortOrder{0.0f};              // +0x74
    float mUniformScale{1.0f};           // +0x78
    std::uint8_t mStraddleWater{0};      // +0x7C
    std::uint8_t mPad7D[3]{0, 0, 0};     // +0x7D
    static scfa::RType* sType;

    /**
     * Forwards to `RBlueprint` base ctor; all member defaults are handled by in-class initializers (`mLods` empty,
     * `mIconFadeInZoom/mSortOrder = 0`, `mUniformScale = 1.0`, `mStraddleWater = 0`).
     */
    RMeshBlueprint(RRuleGameRules* owner, const RResId& resId);

    /**
     * Tears down `mLods`' backing storage (`~vector<RMeshBlueprintLOD>`, destroying each live `RMeshBlueprintLOD`
     * element first), then chains into the `RBlueprint` base destructor.
     */
    ~RMeshBlueprint();

    /**
     * Returns cached reflection descriptor for `RMeshBlueprint`.
     */
    [[nodiscard]] scfa::RType* GetClass() const;

    /**
     * Packs `{this, GetClass()}` as a reflection reference handle.
     */
    scfa::RRef GetDerivedObjectRef();

    /**
     * Initializes each LOD entry using blueprint source-path derived rules.
     */
    void OnInitBlueprint();

    /**
     * Returns the first successfully loaded SCM model resource across this blueprint's LOD chain. Walks `mLods` in
     * order.
     */
    [[nodiscard]] std::shared_ptr<RScmResource> GetMesh() const;
  };

  SCFA_LAYOUT_ASSERT(sizeof(RMeshBlueprintLOD) == 0xCC, "RMeshBlueprintLOD size must be 0xCC");
  SCFA_LAYOUT_ASSERT(
    offsetof(RMeshBlueprintLOD, mMeshName) == 0x00,
    "RMeshBlueprintLOD::mMeshName offset must be 0x00"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RMeshBlueprintLOD, mAlbedoName) == 0x1C,
    "RMeshBlueprintLOD::mAlbedoName offset must be 0x1C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RMeshBlueprintLOD, mNormalsName) == 0x38,
    "RMeshBlueprintLOD::mNormalsName offset must be 0x38"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RMeshBlueprintLOD, mSpecularName) == 0x54,
    "RMeshBlueprintLOD::mSpecularName offset must be 0x54"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RMeshBlueprintLOD, mLookupName) == 0x70,
    "RMeshBlueprintLOD::mLookupName offset must be 0x70"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RMeshBlueprintLOD, mSecondaryName) == 0x8C,
    "RMeshBlueprintLOD::mSecondaryName offset must be 0x8C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RMeshBlueprintLOD, mShaderName) == 0xA8,
    "RMeshBlueprintLOD::mShaderName offset must be 0xA8"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RMeshBlueprintLOD, mLodCutoff) == 0xC4,
    "RMeshBlueprintLOD::mLodCutoff offset must be 0xC4"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RMeshBlueprintLOD, mScrolling) == 0xC8,
    "RMeshBlueprintLOD::mScrolling offset must be 0xC8"
  );
  SCFA_LAYOUT_ASSERT(offsetof(RMeshBlueprintLOD, mOcclude) == 0xC9, "RMeshBlueprintLOD::mOcclude offset must be 0xC9");
  SCFA_LAYOUT_ASSERT(
    offsetof(RMeshBlueprintLOD, mSilhouette) == 0xCA,
    "RMeshBlueprintLOD::mSilhouette offset must be 0xCA"
  );

  SCFA_LAYOUT_ASSERT(offsetof(RMeshBlueprint, mLods) == 0x60, "RMeshBlueprint::mLods offset must be 0x60");
  SCFA_LAYOUT_ASSERT(
    offsetof(RMeshBlueprint, mIconFadeInZoom) == 0x70,
    "RMeshBlueprint::mIconFadeInZoom offset must be 0x70"
  );
  SCFA_LAYOUT_ASSERT(offsetof(RMeshBlueprint, mSortOrder) == 0x74, "RMeshBlueprint::mSortOrder offset must be 0x74");
  SCFA_LAYOUT_ASSERT(
    offsetof(RMeshBlueprint, mUniformScale) == 0x78,
    "RMeshBlueprint::mUniformScale offset must be 0x78"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RMeshBlueprint, mStraddleWater) == 0x7C,
    "RMeshBlueprint::mStraddleWater offset must be 0x7C"
  );
  SCFA_LAYOUT_ASSERT(sizeof(RMeshBlueprint) == 0x80, "RMeshBlueprint size must be 0x80");
} // namespace moho
