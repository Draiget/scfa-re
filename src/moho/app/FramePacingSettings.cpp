// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Added in our engine implementation: the console variables of the frame pacing (see scfa/gal/FramePacing.h).

#include "moho/console/CConCommand.h"
#include "platform/PlatformDefines.h"
#include "scfa/gal/FramePacing.h"

namespace moho
{
  namespace
  {
    // The Direct3D 12 backend's switches; it is Windows-only.
#if SCFA_PLATFORM_WINDOWS

    /** Added in our engine implementation: `d3d_SlowFrameLog` (see scfa/gal/FramePacing.h). */
    TConVar<int> gTConVar_d3d_SlowFrameLog(
      "d3d_SlowFrameLog",
      "Direct3D 12: a frame that takes longer than this many milliseconds (30 is a good value) gets a log line that "
      "says where its time went: the frame thread's work, Present, the wait for the card, the card standing still. "
      "0 (default) is off. Taken up between frames.",
      &scfa::gal::gD3D12SlowFrameLog
    );

    /** Added in our engine implementation: `d3d_SwapImages` (see scfa/gal/FramePacing.h). */
    TConVar<int> gTConVar_d3d_SwapImages(
      "d3d_SwapImages",
      "Direct3D 12 without vsync: how many images the window's swap chain has, 2 to 8 (default 5). With 3 the card "
      "often waits until the desktop gives one back at the display's next refresh. 0 is as many as frames in flight, "
      "3. A change makes the swap chain again.",
      &scfa::gal::gD3D12SwapImages
    );
#endif
  } // namespace
} // namespace moho
