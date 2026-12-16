// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "legacy/containers/Vector.h"
#include "moho/particles/BeamRenderHelpers.h"
#include "moho/particles/SWorldBeam.h"
#include "moho/particles/SWorldLight.h"
#include "moho/particles/SWorldParticle.h"
#include "moho/particles/SWorldTrail.h"

namespace moho
{
  /**
   * Layout: +0x00: particle lane +0x10: trail lane +0x20: beam lane +0x30:
   * dynamic light lane (added in our engine implementation)
   */
  struct SParticleBuffer
  {
    /**
     * Initializes the three submit lanes to empty legacy-vector state.
     */
    SParticleBuffer();

    fa::vector<SWorldParticle> mParticles;
    fa::vector<SWorldTrail> mTrails;
    fa::vector<SWorldBeam> mBeams;
    fa::vector<SWorldLight> mLights; // added in our engine implementation: Lua lights of this tick (visual only)
  };
} // namespace moho
