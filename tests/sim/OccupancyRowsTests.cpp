// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Which cells of a path cluster a footprint can stand on, read a row at a time (sim_PathOccupancyRows): the same as
// asked cell by cell, on any ground, water, terrain type, occupation and footprint, also over the map's edge.

#include "scfa/core/reflection/Reflection.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <random>

#include <gtest/gtest.h>

#include "moho/path/PathTables.h"
#include "moho/sim/COGrid.h"
#include "moho/sim/SRuleFootprintsBlueprint.h"
#include "moho/sim/STIMap.h"
#include "moho/sim/Sim.h"
#include "scfa/core/algorithms/Cluster.h"
#include "LoneUnit.h"

namespace
{
  constexpr int kCells = 64;

  struct RowsAsCells : ::testing::Test
  {
    RowsAsCells()
    {
      mSim->mMapData = &mMap;
      mGrid = std::make_unique<moho::COGrid>(mSim);
    }

    ~RowsAsCells() override
    {
      moho::sim_PathOccupancyRows = true;
    }

    [[nodiscard]] int Pick(
      const int from,
      const int below
    )
    {
      return std::uniform_int_distribution<int>(from, below - 1)(mRandom);
    }

    /**
     * Another ground of `roughness` words, with water, blocking types and structures.
     */
    void NewGround(
      const int roughness
    )
    {
      moho::CHeightField& field = *mMap.mHeightField;
      const int base = Pick(0, 3) == 0 ? 65535 - 2 * roughness : Pick(0, 4000);
      for (int at = 0; at < field.width * field.height; ++at) {
        field.data[at] = static_cast<std::uint16_t>(std::max(0, base + Pick(0, roughness + 1)));
      }
      for (int at = 0; at < mMap.mTerrainType.width * mMap.mTerrainType.height; ++at) {
        mMap.mTerrainType.data[at] = static_cast<std::uint8_t>(Pick(0, 40) == 0 ? 7 : 1);
      }
      mMap.mBlocking[7] = Pick(0, 2) != 0 ? 1u : 0u;
      mMap.mWaterEnabled = Pick(0, 3) != 0 ? 1u : 0u;
      mMap.mWaterElevation = static_cast<float>(base + Pick(-roughness, 2 * roughness + 1)) / 128.0f;
      for (scfa::BitArray2D* const structures : {&mGrid->terrainOccupation, &mGrid->waterOccupation}) {
        structures->FillRect(0, 0, kCells, kCells, false);
        for (int i = 0; i < 12; ++i) {
          structures->FillRect(Pick(0, kCells), Pick(0, kCells), Pick(1, 6), Pick(1, 6), true);
        }
      }
    }

    /**
     * A footprint whose limits lie where this ground has words, so that equality is met as well.
     */
    [[nodiscard]] moho::SNamedFootprint NewFootprint(
      const int roughness
    )
    {
      moho::SNamedFootprint footprint;
      footprint.mSizeX = static_cast<std::uint8_t>(Pick(1, 12));
      footprint.mSizeZ = static_cast<std::uint8_t>(Pick(1, 12));
      footprint.mOccupancyCaps = static_cast<moho::EOccupancyCaps>(Pick(1, 16));
      footprint.mFlags = Pick(0, 4) == 0 ? moho::EFootprintFlags::FPFLAG_IgnoreStructures : moho::EFootprintFlags{};
      footprint.mMaxSlope = Pick(0, 5) == 0 ? 0.0f : static_cast<float>(Pick(0, roughness + 1)) / 128.0f;
      footprint.mMinWaterDepth = static_cast<float>(Pick(-roughness, roughness + 1)) / 128.0f;
      footprint.mMaxWaterDepth = static_cast<float>(Pick(-roughness, roughness + 1)) / 128.0f;
      return footprint;
    }

    std::mt19937 mRandom{7u};
    std::unique_ptr<scfa::tests::SimStorage> mSimStorage = std::make_unique<scfa::tests::SimStorage>();
    moho::Sim* mSim = reinterpret_cast<moho::Sim*>(mSimStorage->bytes);
    moho::STIMap mMap{static_cast<std::uint32_t>(kCells), static_cast<std::uint32_t>(kCells)};
    std::unique_ptr<moho::COGrid> mGrid;
  };

  TEST_F(
    RowsAsCells,
    AnyGroundAndFootprint
  )
  {
    std::size_t open = 0;
    std::size_t closed = 0;
    for (int round = 0; round < 400; ++round) {
      const int roughness = std::array{0, 3, 60, 900}[static_cast<std::size_t>(round) % 4u];
      NewGround(roughness);
      for (int shape = 0; shape < 6; ++shape) {
        moho::SNamedFootprint footprint = NewFootprint(roughness);
        for (int place = 0; place < 12; ++place) {
          // Mostly the clusters the path tables read, and some over an edge of the map.
          const int x = Pick(0, 4) != 0 ? 8 * Pick(0, kCells / 8) : Pick(-12, kCells + 4);
          const int z = Pick(0, 4) != 0 ? 8 * Pick(0, kCells / 8) : Pick(-12, kCells + 4);
          scfa::HaStar::OccupationData cells{};
          scfa::HaStar::OccupationData rows{};
          moho::sim_PathOccupancyRows = false;
          moho::PATH_ReadOccupancy(*mGrid, footprint, x, z, cells);
          moho::sim_PathOccupancyRows = true;
          moho::PATH_ReadOccupancy(*mGrid, footprint, x, z, rows);
          for (std::size_t row = 0; row < 9u; ++row) {
            ASSERT_EQ(rows.mRows[row], cells.mRows[row])
              << "round " << round << " shape " << shape << " at " << x << "," << z << " row " << row;
            (cells.mRows[row] != 0u ? open : closed) += 1u;
          }
        }
      }
    }
    // Neither answer may be the only one seen.
    EXPECT_GT(open, 10000u);
    EXPECT_GT(closed, 10000u);
  }
} // namespace
