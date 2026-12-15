// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/terrain/TerrainCommon.h"
#include "moho/sim/STIMap.h"

#include <unordered_map>
#include "moho/terrain/SplatBudget.h"

#include "moho/console/CConCommand.h"

#include "moho/misc/ID3DDeviceResources.h"
#include "moho/render/d3d/CD3DDevice.h"

namespace moho
{
  int ren_SplatBudgetTier = 0;
  namespace
  {
    TConVar<int> gTConVar_ren_SplatBudgetTier(
      "ren_SplatBudgetTier",
      "Visible ground splats per view: 0 original (2499 high/medium, 249 low), "
      "1 enhanced (10000/1000), 2 very high (25000/2500), 3 extreme (50000/5000). "
      "Higher settings use more memory and GPU time. Changes apply to the next view; "
      "invalid values use original limits.",
      &ren_SplatBudgetTier
    );
  } // namespace

  /**
   * Loads the shared decal mask texture from the active D3D device resource manager. `TerrainCommon.h` models the pure
   * interface and `TerrainCommon` as a single class (all 15 IRenTerrain slots are `_purecall`).
   */
  TerrainCommon::TerrainCommon()
  {
    ID3DDeviceResources* const resources = D3D_GetDevice()->GetResources();
    resources->GetTexture(mDecalMask, "/textures/engine/decalMask.dds", 0, true);
  }

  /**
   * Releases the shared decal-mask texture handle and restores the terrain
   * base vtable lane during teardown.
   */
  TerrainCommon::~TerrainCommon()
  {
    mDecalMask.reset();
  }
  bool TerrainHeightsMoved(
    const void* const terrain
  )
  {
    // Render thread only. A terrain object's slot stays after it is gone (a few per session).
    static std::unordered_map<const void*, std::uint64_t> seen;
    const std::uint64_t now = HeightFieldRevision();
    const auto [it, added] = seen.try_emplace(terrain, now);
    if (added) {
      return true;
    }
    if (it->second == now) {
      return false;
    }
    it->second = now;
    return true;
  }
} // namespace moho
