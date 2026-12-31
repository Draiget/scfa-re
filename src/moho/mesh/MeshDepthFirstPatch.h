// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include <string>

/**
 * Added in our engine implementation: copies of mesh.fx's techniques, `<name>DepthFirst`, that write the depth before
 * they light. The originals stay as they are, for the renderers and the batches that draw without the copies.
 *
 * Trees (ren_TreeDepthFirst): every pixel of the leaf cards was lit, and the ones the texture cuts out, most of them,
 * were dropped afterwards. The copy's first pass writes only the depth of the pixels that stay, the second lights
 * those at that depth. Both take their positions from one vertex shader marked `precise`, so the depths are equal.
 */
namespace moho::depthfirst
{
  struct PatchResult
  {
    bool patched = false;
    int techniques = 0; // techniques that got a copy
    std::string error;
  };

  /**
   * Adds the trees' copies to `text`; leaves it unchanged and says why when it isn't as expected.
   */
  PatchResult PatchTreesDepthFirst(std::string& text);
} // namespace moho::depthfirst
