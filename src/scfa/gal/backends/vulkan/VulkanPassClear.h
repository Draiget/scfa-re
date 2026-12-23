// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

// Added in our engine implementation: a clear as the start of a rendering pass. A phone's GPU draws a pass in tiles: it
// loads the attachments' old contents from memory first and stores them after, so contents that a clear replaces are
// loaded for nothing.

#include <cstdint>

#include <vulkan/vulkan.h>

namespace scfa::gal::vulkan
{
  /** What a pass begins with in place of its attachments' old contents. */
  struct PassClear
  {
    VkImageAspectFlags aspects = 0U; ///< colour, depth, stencil: the ones cleared; the others keep their contents
    VkClearColorValue color{};
    VkClearDepthStencilValue depthStencil{};
  };

  /** How a pass that begins with `clear` (null: with everything as it was) gets one of its aspects. */
  [[nodiscard]] inline VkAttachmentLoadOp LoadOpFor(
    const PassClear* const clear,
    const VkImageAspectFlagBits aspect
  ) noexcept
  {
    return (clear != nullptr && (clear->aspects & aspect) != 0U) ? VK_ATTACHMENT_LOAD_OP_CLEAR
                                                                 : VK_ATTACHMENT_LOAD_OP_LOAD;
  }

  /** Whether `area` is all of a pass of this size, which alone a load operation can clear. */
  [[nodiscard]] inline bool CoversPass(
    const VkRect2D& area,
    const std::uint32_t width,
    const std::uint32_t height
  ) noexcept
  {
    return area.offset.x == 0 && area.offset.y == 0 && area.extent.width == width && area.extent.height == height;
  }
} // namespace scfa::gal::vulkan
