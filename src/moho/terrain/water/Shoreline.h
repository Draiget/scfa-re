// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

#include <memory>
#include "legacy/containers/Vector.h"
#include "moho/mesh/Mesh.h"

namespace moho
{
  class ID3DVertexSheet;
  class ShoreCell;
  struct GeomCamera3;
  class IWldTerrainRes;

  /**
   * Global shoreline render enable lane toggled by shoreline generation.
   */
  extern bool ren_Shoreline;

  /**
   * Dissolve-cutoff value propagated into generated shoreline spatial-db cells.
   */
  extern float ren_ShorelineCutoff;

  /// Added in our engine implementation (water bodies): vertices
  /// `[firstVertex, firstVertex + vertexCount)` of the shoreline sheet whose water is at
  /// `level`.
  struct SShorelineLevelRun
  {
    float level;
    std::int32_t firstVertex;
    std::int32_t vertexCount;
  };

  /**
   * Terrain-water shoreline runtime owner.
   */
  class Shoreline
  {
  public:
    /**
     * Initializes shoreline runtime lanes, including spatial-db entry wrapper,
     * shoreline-cell vector storage, vertex-sheet shared owner, and triangle count.
     */
    Shoreline();

    /**
     * Destroys shoreline runtime state by calling `Destroy`, releasing shoreline
     * cell storage, and tearing down the spatial-db entry wrapper subobject.
     */
    virtual ~Shoreline();

    /**
     * Runs the non-deleting destructor and conditionally frees `this` when the
     * low delete-flag bit is set.
     */
    Shoreline* DeleteWithFlag(std::uint8_t deleteFlags);

    /**
     * Releases vertex-sheet ownership, erases shoreline-cell shared-pointer lanes,
     * and clears shoreline triangle-count state.
     */
    void Destroy();

    /**
     * Rebuilds shoreline cells from terrain-water heightfield masks, recreates
     * shoreline vertex-sheet ownership, and updates shoreline-cell stats.
     */
    void Generate(IWldTerrainRes* terrainResource);

    /**
     * Refreshes shoreline mesh geometry for the current camera view. Resets the `Shoreline_Vertices` /
     * `Shoreline_Triangles` engine stats to zero and clears `mShorelineTris`.
     */
    void Update(const GeomCamera3& camera);

    /**
     * Added in our engine implementation (water bodies, .plans/water-levels/PLAN.md): the vertices the last `Update`
     * wrote, grouped by the level of their water, in sheet order.
     */
    [[nodiscard]] const std::vector<SShorelineLevelRun>* LevelRuns() const;

  public:
    // The shoreline owns the database its cells register into: 0x90 bytes at
    // +0x04, which lands mCells exactly on +0x94. It used to be an 8-byte
    // handle plus an opaque mUnknown0C_93[0x88] tail.
    SpatialDB<ShoreCell> mSpatialDb;                 // +0x04
    fa::vector<std::shared_ptr<ShoreCell>> mCells;   // +0x94
    std::shared_ptr<ID3DVertexSheet> mVertexSheet;   // +0xA4
    std::int32_t mShorelineTris;                     // +0xAC
  };

  SCFA_LAYOUT_ASSERT(offsetof(Shoreline, mSpatialDb) == 0x04, "Shoreline::mSpatialDb offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(Shoreline, mCells) == 0x94, "Shoreline::mCells offset must be 0x94");
  SCFA_LAYOUT_ASSERT(offsetof(Shoreline, mVertexSheet) == 0xA4, "Shoreline::mVertexSheet offset must be 0xA4");
  SCFA_LAYOUT_ASSERT(offsetof(Shoreline, mShorelineTris) == 0xAC, "Shoreline::mShorelineTris offset must be 0xAC");
  SCFA_LAYOUT_ASSERT(sizeof(Shoreline) == 0xB0, "Shoreline size must be 0xB0");
} // namespace moho
