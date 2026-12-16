// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>
#include <vector>

#include <memory>
#include "scfa/core/containers/FastVector.h"
#include "scfa/gal/VertexBuffer.hpp"
#include "legacy/containers/Map.h"
#include "legacy/containers/String.h"
#include "legacy/containers/Vector.h"
#include "moho/entity/EntityCategoryLookupResolver.h"
#include "moho/misc/RangeExtractor.h"
#include "moho/misc/WeakPtr.h"
#include "moho/render/CRenFrame.h"
#include "moho/render/RenderGeometryBuffers.h"

namespace moho
{
  class CWldSession;
  class CameraImpl;

  struct RangeRingColor
  {
    float r; // +0x00
    float g; // +0x04
    float b; // +0x08
    float a; // +0x0C
  };
  SCFA_LAYOUT_ASSERT(sizeof(RangeRingColor) == 0x10, "RangeRingColor size must be 0x10");

  struct RangeRingRadiusParams
  {
    float radius;          // +0x00
    float thicknessScalar; // +0x04
  };
  SCFA_LAYOUT_ASSERT(sizeof(RangeRingRadiusParams) == 0x08, "RangeRingRadiusParams size must be 0x08");

  /**
   * Profile payload consumed by the three ring-render passes
   * (build/selected/highlighted) and by extract/submit chains.
   */
  /**
   * The implicit copy assignment MSVC emits for this record: the extractor
   * name's `_Tidy`-then-assign, the category filter's word-vector rebind, and
   * a straight copy of the three colours and two radius pairs. No source line
   * of its own - `mRangeProfiles[name] = profile` is what reaches it.
   */
  struct SRangeRenderProfile
  {
    fa::string mExtractorName;              // +0x00
    std::uint32_t mReserved1C = 0u;         // +0x1C
    EntityCategorySet mCategoryFilter;      // +0x20
    RangeRingColor mBuildRingColor;         // +0x48
    RangeRingColor mSelectedRingColor;      // +0x58
    RangeRingColor mHighlightedRingColor;   // +0x68
    RangeRingRadiusParams mInnerRingParams; // +0x78
    RangeRingRadiusParams mOuterRingParams; // +0x80
  };

  SCFA_LAYOUT_ASSERT(offsetof(SRangeRenderProfile, mExtractorName) == 0x00, "SRangeRenderProfile::mExtractorName");
  SCFA_LAYOUT_ASSERT(offsetof(SRangeRenderProfile, mCategoryFilter) == 0x20, "SRangeRenderProfile::mCategoryFilter");
  SCFA_LAYOUT_ASSERT(offsetof(SRangeRenderProfile, mBuildRingColor) == 0x48, "SRangeRenderProfile::mBuildRingColor");
  SCFA_LAYOUT_ASSERT(
    offsetof(SRangeRenderProfile, mSelectedRingColor) == 0x58,
    "SRangeRenderProfile::mSelectedRingColor"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SRangeRenderProfile, mHighlightedRingColor) == 0x68,
    "SRangeRenderProfile::mHighlightedRingColor"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SRangeRenderProfile, mInnerRingParams) == 0x78, "SRangeRenderProfile::mInnerRingParams");
  SCFA_LAYOUT_ASSERT(offsetof(SRangeRenderProfile, mOuterRingParams) == 0x80, "SRangeRenderProfile::mOuterRingParams");
  SCFA_LAYOUT_ASSERT(sizeof(SRangeRenderProfile) == 0x88, "SRangeRenderProfile size must be 0x88");

  /**
   * The registry of range profiles, keyed on the extractor name the profile
   * was registered under.
   *
   * The node is 0xC0 bytes (its allocator) with the key at `node+0x10` and the
   * profile at `node+0x30`: `_Lbound` hands `node+0x10` to the key comparison
   * as `this` and reads `_Mysize` at `this+0x14`, which is the 0x1C
   * `fa::string` layout. The value therefore starts four bytes past the end of
   * the key, and the node four past the end of the links -
   * `SRangeRenderProfile` is 8-aligned, because `EntityCategorySet` is.
   */
  using SRangeRenderProfileMap = fa::map<fa::string, SRangeRenderProfile>;
  SCFA_LAYOUT_ASSERT(sizeof(SRangeRenderProfileMap) == 0x0C, "SRangeRenderProfileMap size must be 0x0C");
  SCFA_LAYOUT_ASSERT(
    sizeof(SRangeRenderProfileMap::value_type) == 0xA8,
    "SRangeRenderProfileMap::value_type size must be 0xA8"
  );

  class RangeRenderer
  {
  public:
    /**
     * Initializes range-render profile containers and render resource ownership lanes.
     */
    RangeRenderer();

    /**
     * Tears down render resources and range-profile tree ownership state.
     */
    virtual ~RangeRenderer();

    /**
     * Builds static ring geometry buffers and uploads range ring index topology.
     */
    void Init();

    /**
     * Added in our engine implementation (`ren_GpuRanges`): counts the ring templates `Init` has written. The GPU path
     * keeps its own copy of the template and compares this count.
     */
    [[nodiscard]] static std::uint64_t TemplateGeneration() noexcept;

    /**
     * The camera parameter is `CameraImpl`, not `Cartographic`.
     */
    void Render(CWldSession* worldSession, CameraImpl* camera, unsigned int viewportHeadIndex, float alpha);

    /**
     * Rebuilds the visible-profile vector from category-name keys using the
     * profile map tree.
     */
    void MoveCategories(const fa::vector<fa::string>& categories);

    /**
     * Releases dynamic/static ring geometry resources and resets runtime counters.
     */
    void ResetRenderResources() noexcept;

  private:
  public:
    SRangeRenderProfileMap mRangeProfiles;                          // +0x04
    fa::vector<SRangeRenderProfile> mVisibleProfiles;               // +0x10
    std::uint32_t mIndexCount;                                      // +0x20
    std::uint32_t mVertexCount;                                     // +0x24
    RenderGeometryBuffers mGeometry;                                // +0x28
    std::uint32_t mDynamicRingVertexCount;                          // +0x40
    std::shared_ptr<scfa::gal::VertexBuffer> mDynamicVertexBuffer;  // +0x44
    CRenFrame mFrame;                                               // +0x4C
  };

  SCFA_LAYOUT_ASSERT(offsetof(RangeRenderer, mRangeProfiles) == 0x04, "RangeRenderer::mRangeProfiles");
  SCFA_LAYOUT_ASSERT(offsetof(RangeRenderer, mVisibleProfiles) == 0x10, "RangeRenderer::mVisibleProfiles");
  SCFA_LAYOUT_ASSERT(offsetof(RangeRenderer, mIndexCount) == 0x20, "RangeRenderer::mIndexCount");
  SCFA_LAYOUT_ASSERT(offsetof(RangeRenderer, mVertexCount) == 0x24, "RangeRenderer::mVertexCount");
  SCFA_LAYOUT_ASSERT(offsetof(RangeRenderer, mGeometry) == 0x28, "RangeRenderer::mGeometry");
  SCFA_LAYOUT_ASSERT(
    offsetof(RangeRenderer, mDynamicRingVertexCount) == 0x40,
    "RangeRenderer::mDynamicRingVertexCount"
  );
  SCFA_LAYOUT_ASSERT(offsetof(RangeRenderer, mDynamicVertexBuffer) == 0x44, "RangeRenderer::mDynamicVertexBuffer");
  SCFA_LAYOUT_ASSERT(offsetof(RangeRenderer, mFrame) == 0x4C, "RangeRenderer::mFrame");
  SCFA_LAYOUT_ASSERT(sizeof(RangeRenderer) == 0x94, "RangeRenderer size must be 0x94");

  /**
   * Finds-or-inserts one range-profile map entry by extractor name, copies one category-filter payload, and stores
   * packed build/selected/highlight colors plus inner/outer ring radius parameters.
   */
  void ApplyRangeProfileFilterToRenderer(
    std::uint32_t highlightedColorPacked,
    const EntityCategorySet* categoryFilter,
    RangeRenderer* rangeRenderer,
    std::string_view extractorName,
    std::uint32_t buildColorPacked,
    std::uint32_t selectedColorPacked,
    const RangeRingRadiusParams& innerRingParams,
    const RangeRingRadiusParams& outerRingParams
  );

  /**
   * Output ring extraction payload vector accepted by `func_ExtractRanges`.
   */
  using SRangeExtractionPayloadVector = fa::vector<SRangeExtractionPayload>;

  /**
   * Per-visible-profile extraction pass: resolves the registered range extractor for the profile's extractor name,
   * iterates over a pre-collected pool of candidate selection weak-refs to user entities.
   */
  void func_ExtractRanges(
    const scfa::fastvector<WeakPtr<UserEntity>>& candidatePool,
    float interpolationAlpha,
    const SRangeRenderProfile& profile,
    SRangeExtractionPayloadVector& outRingPayloadVector,
    const std::vector<const UserEntity*>* skippedUnits = nullptr
  );
} // namespace moho
