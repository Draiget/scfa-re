// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace moho::lights
{
  // How many frames a cell's visibility is averaged over at most: while units move, and while none does (a paused
  // game).
  inline constexpr float kFieldFramesMoving = 16.0f;
  inline constexpr float kFieldFramesStill = 255.0f;
  // How long after a unit moved, died or stopped the short average goes on: until the old shadow has left it.
  inline constexpr int kFieldFramesSettling = 48;

  /**
   * HLSL of the light field's memory. A frame tests four lights a cell, picked at random, so one frame's answer is
   * noise; with a fixed share of each new frame the cell never came to rest, and units flickered in a paused game.
   * The mean over the frames does. The more the cell's light changed, the fewer of them it keeps: a shot is not late.
   * Light is held against the light the mean was made in, not the last frame's, so a slow change counts as well.
   *
   * A word a cell: the visibility in 16 bits, the cell's light in sixteenths of an octave in 8, the frames in 8.
   */
  inline constexpr char kFieldHistorySource[] = R"HLSL(
uint FieldLightStep(float light)
{
    return light > 0.0009765625 ? (uint)clamp(log2(light) * 16.0 + 161.5, 1.0, 255.0) : 0u;
}

float FieldKeptVisibility(uint kept)
{
    return (float)(kept & 0xFFFFu) / 65535.0;
}

// `kept`: the cell's word of the last frame, when `known`; `vis`: what this frame found; `most`: frames at most.
uint KeepFieldVisibility(uint kept, bool known, float vis, float light, float most)
{
    uint now = FieldLightStep(light);
    uint was = (kept >> 16) & 0xFFu;
    float frames = 0.0;
    if (known && was != 0u)
    {
        float counted = (float)(kept >> 24);
        float octaves = max(abs((float)now - (float)was) - 1.0, 0.0) / 16.0;
        // light that moves past keeps three frames, light twice as strong or weak and more none of them
        frames = max(min(counted, most) * saturate(1.0 - 4.0 * octaves), min(counted, 3.0 * saturate(2.0 - octaves)));
        vis = lerp(FieldKeptVisibility(kept), vis, 1.0 / (frames + 1.0));
        now = octaves > 0.0 ? now : was;
    }
    return (uint)(saturate(vis) * 65535.0 + 0.5) | (now << 16) | ((uint)min(frames + 1.5, 255.0) << 24);
}
)HLSL";
} // namespace moho::lights
