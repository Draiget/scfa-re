// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <vector>

// Added in our engine implementation, server mode (issue #795): the route a server-mode client guesses for one of its
// own units the moment the player orders it, before the server's route for the order comes (wire/PathLane.h). A search
// on the map's cells, round what the client knows stands in the way (blocking terrain, slopes and water from the map,
// the structures it sees), from the unit's place to the order's point. The unit's prediction steers along it until the
// server's own route takes over (OwnUnitPredictor.h).
//
// Cells are the sim's: a footprint of `sizeX` x `sizeZ` cells stands at origin cell (x, z) and covers x .. x + sizeX -
// 1; its centre is (x + sizeX / 2, z + sizeZ / 2). Pure logic on a passability test, for the unit tests.

namespace scfa::remote::client
{
  /** Whether a unit's footprint may stand with its origin at cell (x, z). */
  using CellPassable = std::function<bool(std::int32_t x, std::int32_t z)>;

  struct SRouteRequest
  {
    float fromX = 0.0f;
    float fromZ = 0.0f;
    float toX = 0.0f;
    float toZ = 0.0f;
    std::int32_t sizeX = 1; // the unit's footprint in cells
    std::int32_t sizeZ = 1;
    std::size_t mostExpanded = 4000; // the search gives up past this many cells and goes to the nearest it reached
  };

  enum class ERouteResult : std::uint8_t
  {
    Straight, // nothing in the way: no route needed
    Found,    // a route to the order's point
    Nearest,  // the point can't be reached: a route to the nearest cell it can reach
    None,     // the unit's own cell is blocked all round
    Partial,  // the search ran out before reaching the point: a route to the nearest cell reached, then the point
  };

  inline constexpr std::size_t kMostGuessedCorners = 16;

  /**
   * The corners (world x, z) to go by from the unit's place to the order's point, the order's point last (with Found
   * and Partial), at most kMostGuessedCorners; empty with Straight and None.
   */
  ERouteResult
  PlanRoute(const SRouteRequest& request, const CellPassable& passable, std::vector<std::array<float, 2>>& corners);
} // namespace scfa::remote::client
