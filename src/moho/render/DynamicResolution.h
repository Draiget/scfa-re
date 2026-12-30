// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include <string>

// Added in our engine implementation: Adaptive, the 3D resolution that follows the frame time (`ren_RenderScale` 0).
// The temporal resolve and the upscale already bring a world drawn at a share of the view to its full size, and a
// larger one is averaged into it (TemporalAA.h, RenderScale.h). Adaptive chooses that share each frame, between 0.5 and
// the player's highest, from the last frames' length and from how long the frame thread waited for the card
// (scfa/gal/backends/common/DynamicResolution.h holds the rule and its tests).
namespace moho
{
  // ren_RenderScaleFps: the frame rate Adaptive holds, but no more than the frame rate limit; 0: none. Default 60.
  // /renderscalefps N on the command line, which chooses Adaptive too unless /renderscale stands beside it.
  extern float ren_RenderScaleFps;
  // ren_RenderScaleFpsFloor: the smallest share it may choose (0.5 to 1). Default 0.5.
  extern float ren_RenderScaleFpsFloor;
  // ren_RenderScaleHighest: the largest share it may choose, 1 to 2; above 1 only while the card holds the frame rate
  // limit at the view's size. 0, the default on Android: the share that leaves about 1.5 million pixels.
  // /renderscalehighest auto|100..200 on the command line.
  extern float ren_RenderScaleHighest;

  /// The share to draw at most: `ren_RenderScale`, and for Adaptive (0) its highest one. Below 0 (Default) for
  /// Adaptive on a device that does not measure its frames; 0 stays the share that leaves about 1.5 million pixels.
  [[nodiscard]] float REN_RenderScaleSetting();
  /// Whether Adaptive holds a frame rate now, so that the share may change in any frame.
  [[nodiscard]] bool REN_AdaptiveHoldsRate();
  // The share the next frame draws the world at, given the largest one for it (`ceiling`). Called by the view the
  // temporal resolve rebuilds, or for the scaled world of a head; `ceiling` itself while Adaptive holds no frame rate.
  // The first display that asks in a frame decides how far below its ceiling the picture goes, the others go as far
  // below theirs.
  [[nodiscard]] float REN_DynamicRenderScale(float ceiling);
  /// Whether a share above 1 may be drawn: always one the player picked, and Adaptive's while the card holds the frame
  /// rate limit at the view's size.
  [[nodiscard]] bool REN_MayDrawLargerWorld() noexcept;
  /// A world was drawn at the window's size without asking for a share: that is the one in use.
  void REN_NoteWholeWorld() noexcept;
  /// The share the world was last drawn at, for what tells the player of it.
  [[nodiscard]] float REN_RenderShareInUse() noexcept;

  // The shares chosen since the last call, for the log's pace line; empty when no frame rate was held.
  [[nodiscard]] std::string REN_DynamicRenderScaleReport();
} // namespace moho
