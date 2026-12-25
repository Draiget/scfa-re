// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

// Added in our engine implementation: how the Direct3D 12 device paces its frames, set by the console variables in
// moho/app/FramePacingSettings.cpp.
namespace scfa::gal
{
  /**
   * The slow frame log (backends/d3d12/FramePacingLogD3D12.h): a frame that took longer than this many milliseconds is
   * written to the log with where its time went. 0: off, and nothing is measured. Console variable
   * `d3d_SlowFrameLog`, taken up between frames.
   */
  extern int gD3D12SlowFrameLog;
} // namespace scfa::gal
