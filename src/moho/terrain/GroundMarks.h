// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include "moho/terrain/SplatBudget.h"

namespace moho::groundmarks
{
  /** Sample visible units once per game tick and camera, before collecting the
   * terrain atlas. The decal manager owns the resulting client history. */
  void Prepare(
    CDecalManager& manager,
    const GeomCamera3& camera,
    scfa::fastvector<CWldTerrainDecal*>& visible,
    std::size_t outputLimit
  );

  /** Use the slots left by ordinary splats. Only the atlas UVs live for one view. */
  template <std::size_t N>
  void Append(
    CDecalManager& manager,
    const GeomCamera3& camera,
    CD3DTextureBatcher* atlas,
    scfa::core::FastVectorN<CWldSplat::SplatVertex, N>& output,
    SplatOutputBudget& budget
  );
} // namespace moho::groundmarks
