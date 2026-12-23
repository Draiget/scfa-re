// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Added in our engine implementation: which clears a rendering pass begins with (VulkanPassClear.h).
#include "scfa/gal/backends/vulkan/VulkanPassClear.h"

#include <gtest/gtest.h>

namespace
{
  using scfa::gal::vulkan::CoversPass;
  using scfa::gal::vulkan::LoadOpFor;
  using scfa::gal::vulkan::PassClear;

  TEST(
    VulkanPassClear,
    OnlyTheClearedAspectsAreNotLoaded
  )
  {
    EXPECT_EQ(LoadOpFor(nullptr, VK_IMAGE_ASPECT_COLOR_BIT), VK_ATTACHMENT_LOAD_OP_LOAD);
    // As after the fog of war (WRenViewport::RenderWorldView): the stencil alone, over a drawn world.
    PassClear clear;
    clear.aspects = VK_IMAGE_ASPECT_STENCIL_BIT;
    EXPECT_EQ(LoadOpFor(&clear, VK_IMAGE_ASPECT_COLOR_BIT), VK_ATTACHMENT_LOAD_OP_LOAD);
    EXPECT_EQ(LoadOpFor(&clear, VK_IMAGE_ASPECT_DEPTH_BIT), VK_ATTACHMENT_LOAD_OP_LOAD);
    EXPECT_EQ(LoadOpFor(&clear, VK_IMAGE_ASPECT_STENCIL_BIT), VK_ATTACHMENT_LOAD_OP_CLEAR);
  }

  TEST(
    VulkanPassClear,
    AClearOfAPartIsNoStartOfAPass
  )
  {
    EXPECT_TRUE(CoversPass({{0, 0}, {1582U, 949U}}, 1582U, 949U));
    EXPECT_FALSE(CoversPass({{0, 0}, {1582U, 900U}}, 1582U, 949U));
    EXPECT_FALSE(CoversPass({{0, 0}, {791U, 949U}}, 1582U, 949U)) << "the left view of a split screen";
    EXPECT_FALSE(CoversPass({{791, 0}, {791U, 949U}}, 1582U, 949U)) << "and the right one";
  }
} // namespace
