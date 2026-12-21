// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2026 Draiget and contributors. Source-available; see LICENSE.
// The network panel's own scale (Menu Settings' "ICE debug panel scale", src/moho/app/NetworkPanel.h): a percent
// picks the scale, 0 or no choice follows the profile's UI scale, and both stay in the range their options offer.

#include "moho/app/NetworkPanel.h"

#include <limits>
#include <optional>
#include <gtest/gtest.h>

namespace
{
  TEST(
    NetworkPanelScale,
    APercentPicksTheScaleAndZeroFollowsTheUiScale
  )
  {
    EXPECT_FLOAT_EQ(moho::NETPANEL_Scale(50.0, 1.5), 0.5f);
    EXPECT_FLOAT_EQ(moho::NETPANEL_Scale(100.0, 1.5), 1.0f);
    EXPECT_FLOAT_EQ(moho::NETPANEL_Scale(300.0, 1.5), 3.0f);
    EXPECT_FLOAT_EQ(moho::NETPANEL_Scale(0.0, 1.5), 1.5f);
    EXPECT_FLOAT_EQ(moho::NETPANEL_Scale(std::nullopt, 1.25), 1.25f);
    EXPECT_FLOAT_EQ(moho::NETPANEL_Scale(std::nullopt, std::nullopt), 1.0f);
  }

  TEST(
    NetworkPanelScale,
    AValueOutsideTheOptionsStaysInRange
  )
  {
    const double nan = std::numeric_limits<double>::quiet_NaN();
    EXPECT_FLOAT_EQ(moho::NETPANEL_Scale(10.0, 1.0), 0.5f);
    EXPECT_FLOAT_EQ(moho::NETPANEL_Scale(1000.0, 1.0), 3.0f);
    EXPECT_FLOAT_EQ(moho::NETPANEL_Scale(-50.0, 2.0), 2.0f);
    EXPECT_FLOAT_EQ(moho::NETPANEL_Scale(nan, 2.0), 2.0f);
    EXPECT_FLOAT_EQ(moho::NETPANEL_Scale(std::nullopt, 9.0), 4.0f);
    EXPECT_FLOAT_EQ(moho::NETPANEL_Scale(std::nullopt, nan), 1.0f);
  }
} // namespace
