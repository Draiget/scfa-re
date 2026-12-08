// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Vladislav Smetannikov and contributors. No license is granted; see LEGAL.md.
#include "headless/HeadlessMain.h"

namespace
{
  const bool sRegistered = (gGameReplayPlayerMain = &HEADLESS_Main, true);
}
