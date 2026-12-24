// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

// Added in our engine implementation: a render resolution that follows the frame rate (`ren_RenderScaleFps`). The
// temporal resolve already rebuilds the full view from a world drawn at a share of it (TemporalAA.h,
// `ren_RenderScale`); with a frame rate to hold, that share is chosen each frame between 0.5 and the player's own
// setting, from the last frames' length and from how long the frame thread waited for the card
// (scfa/gal/backends/common/ DynamicResolution.h holds the rule and its tests).
namespace moho
{
  // ren_RenderScaleFps: the frame rate the share is chosen to hold; 0 (default) leaves the share the player's own.
  // /renderscalefps N on the command line.
  extern float ren_RenderScaleFps;
  // ren_RenderScaleFpsFloor: the smallest share it may choose (0.5 to 1). Default 0.5.
  extern float ren_RenderScaleFpsFloor;

  // The share the next frame of a temporally rebuilt view draws the world at, given the player's own share
  // (`ceiling`). Called once a frame by the view that is rebuilt; `ceiling` itself while no frame rate is set.
  [[nodiscard]] float REN_DynamicRenderScale(float ceiling);
} // namespace moho
