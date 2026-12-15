// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstdint>

namespace moho
{
  /**
   * Grid-walk line state shared by the occupancy grid, the terrain influence
   * map and the path navigator.
   */
  struct GridTraversalLine
  {
    float x0;           // +0x00
    float z0;           // +0x04
    float x1;           // +0x08
    float z1;           // +0x0C
    float dx;           // +0x10
    float dz;           // +0x14
    std::int32_t step;  // +0x18
    std::int32_t xEdge; // +0x1C
    std::int32_t zEdge; // +0x20
    std::int32_t xMask; // +0x24
    std::int32_t zMask; // +0x28
  };

  SCFA_LAYOUT_ASSERT(sizeof(GridTraversalLine) == 0x2C, "GridTraversalLine size must be 0x2C");

  /**
   * Initializes grid-walker line state from segment endpoints and step size. Each axis whose end lies before its start
   * is negated so the walk always runs in the increasing direction, and the flip is recorded in that axis' mask.
   */
  void InitGridTraversalLine(
    GridTraversalLine& line,
    std::int32_t step,
    float xEnd,
    float xStart,
    float zStart,
    float zEnd
  ) noexcept;

  /**
   * Steps the walker one cell along whichever axis the segment crosses first,
   * by comparing the two cross-multiplied edge metrics.
   */
  void AdvanceGridTraversalEdge(GridTraversalLine& line) noexcept;

  /**
   * Decodes the current signed cell coordinates from the masked edge state,
   * undoing the per-axis negation `InitGridTraversalLine` recorded.
   */
  void GetGridTraversalCell(const GridTraversalLine& line, std::int32_t& outX, std::int32_t& outZ) noexcept;

  /**
   * True once the walk has stepped past the segment end on either axis.
   */
  [[nodiscard]] bool IsGridTraversalBeyondEnd(const GridTraversalLine& line) noexcept;
} // namespace moho
