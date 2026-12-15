// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstdint>

namespace moho
{
  /**
   * command-event domain routed through command broadcasters.
   *
   * Enumerator names/values are not promoted yet from current FA evidence.
   */
  enum ECommandEvent : std::int32_t;

  SCFA_LAYOUT_ASSERT(sizeof(ECommandEvent) == 0x04, "ECommandEvent size must be 0x04");
} // namespace moho
