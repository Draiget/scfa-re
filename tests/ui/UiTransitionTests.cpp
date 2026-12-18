// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
// Added in our engine implementation: the easing curves of the interface's transitions (moho/ui/UiTransition.h).

#include <algorithm>

#include <gtest/gtest.h>

#include "moho/ui/UiTransition.h"

namespace
{
  using moho::UiEase;
  using moho::UiEaseValue;

  TEST(
    UiTransition,
    EveryEaseRunsFromZeroToOne
  )
  {
    for (const UiEase ease : {UiEase::Linear, UiEase::In, UiEase::Out, UiEase::InOut, UiEase::Back}) {
      EXPECT_NEAR(UiEaseValue(ease, 0.0f), 0.0f, 1e-6f);
      EXPECT_NEAR(UiEaseValue(ease, 1.0f), 1.0f, 1e-6f);
      // outside the run it holds its ends
      EXPECT_NEAR(UiEaseValue(ease, -1.0f), 0.0f, 1e-6f);
      EXPECT_NEAR(UiEaseValue(ease, 2.0f), 1.0f, 1e-6f);
    }
  }

  TEST(
    UiTransition,
    OutIsFastFirstAndInSlowFirst
  )
  {
    EXPECT_GT(UiEaseValue(UiEase::Out, 0.25f), 0.25f);
    EXPECT_LT(UiEaseValue(UiEase::In, 0.25f), 0.25f);
    EXPECT_NEAR(UiEaseValue(UiEase::InOut, 0.5f), 0.5f, 1e-6f);
    EXPECT_FLOAT_EQ(UiEaseValue(UiEase::Linear, 0.3f), 0.3f);
  }

  TEST(
    UiTransition,
    BackOvershootsThenSettles
  )
  {
    float highest = 0.0f;
    for (int i = 0; i <= 100; ++i) {
      highest = std::max(highest, UiEaseValue(UiEase::Back, static_cast<float>(i) / 100.0f));
    }
    EXPECT_GT(highest, 1.05f);
  }

  TEST(
    UiTransition,
    CurvesNeverStepBackExceptBack
  )
  {
    for (const UiEase ease : {UiEase::Linear, UiEase::In, UiEase::Out, UiEase::InOut}) {
      float previous = 0.0f;
      for (int i = 0; i <= 100; ++i) {
        const float v = UiEaseValue(ease, static_cast<float>(i) / 100.0f);
        EXPECT_GE(v, previous - 1e-6f);
        previous = v;
      }
    }
  }
} // namespace
