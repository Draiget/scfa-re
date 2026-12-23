// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// What the system hears of a periodic work (src/platform/speed/WorkHint.h), with a system that writes down each call.
#include <gtest/gtest.h>

#include <chrono>
#include <string>
#include <vector>

#include "platform/speed/WorkHint.h"

namespace
{
  using namespace std::chrono_literals;
  using platform::speed::WorkHint;
  using platform::speed::WorkHintCalls;
  using platform::speed::WorkTime;

  std::vector<std::string> gHeard;
  bool gGives = true; ///< the system has a session to give
  bool gWorks = true; ///< the session is of use
  int gOpen = 0;

  std::string Millis(
    const WorkTime time
  )
  {
    return std::to_string(std::chrono::duration_cast<std::chrono::milliseconds>(time).count());
  }

  WorkHintCalls Calls()
  {
    WorkHintCalls calls;
    calls.open = [](const std::vector<int>& threads, const WorkTime target) -> void* {
      gHeard.push_back("open " + std::to_string(threads.size()) + " for " + Millis(target));
      if (!gGives) {
        return nullptr;
      }
      ++gOpen;
      return &gOpen;
    };
    calls.target = [](void*, const WorkTime target) {
      gHeard.push_back("target " + Millis(target));
      return gWorks;
    };
    calls.report = [](void*, const WorkTime work) {
      gHeard.push_back("report " + Millis(work));
      return gWorks;
    };
    calls.close = [](void*) {
      gHeard.push_back("close");
      --gOpen;
    };
    return calls;
  }

  class WorkHintTest : public ::testing::Test
  {
  protected:
    void SetUp() override
    {
      gHeard.clear();
      gGives = true;
      gWorks = true;
      gOpen = 0;
    }

    using Heard = std::vector<std::string>;
  };
} // namespace

TEST_F(
  WorkHintTest,
  OnlyAChangeReachesTheSystem
)
{
  WorkHint hint(Calls());
  hint.Follow({7}, 16ms);
  hint.Follow({7}, 16ms);
  hint.Report(9ms);
  hint.Follow({7}, 33ms);
  hint.Follow({7, 8}, 33ms);
  EXPECT_TRUE(hint.Active());
  EXPECT_EQ(gHeard, (Heard{"open 1 for 16", "report 9", "target 33", "close", "open 2 for 33"}));
}

TEST_F(
  WorkHintTest,
  RestEndsItAndWorkBeginsItAgain
)
{
  WorkHint hint(Calls());
  hint.Follow({7}, 16ms);
  hint.Stop();
  hint.Report(9ms); // nobody hears of work at rest
  hint.Follow({7}, 16ms);
  hint.Follow({7}, 0ms);
  hint.Follow({}, 16ms);
  EXPECT_FALSE(hint.Active());
  EXPECT_EQ(gHeard, (Heard{"open 1 for 16", "close", "open 1 for 16", "close"}));
}

TEST_F(
  WorkHintTest,
  ASystemWithoutHintsIsAskedOnce
)
{
  gGives = false;
  WorkHint hint(Calls());
  for (int frame = 0; frame < 5; ++frame) {
    hint.Follow({7}, 16ms);
    hint.Report(9ms);
  }
  hint.Follow({7}, 33ms);
  EXPECT_FALSE(hint.Active());
  EXPECT_EQ(gHeard, (Heard{"open 1 for 16"}));
}

TEST_F(
  WorkHintTest,
  ASessionThatFailsIsClosedAndNotAskedForAgain
)
{
  WorkHint hint(Calls());
  hint.Follow({7}, 16ms);
  gWorks = false;
  hint.Report(9ms);
  hint.Report(9ms);
  hint.Follow({7}, 16ms);
  EXPECT_FALSE(hint.Active());
  EXPECT_EQ(gHeard, (Heard{"open 1 for 16", "report 9", "close"}));
  EXPECT_EQ(gOpen, 0);
}

TEST_F(
  WorkHintTest,
  NoTimeIsNoReport
)
{
  WorkHint hint(Calls());
  hint.Follow({7}, 16ms);
  hint.Report(0ms);
  hint.Report(-1ms);
  EXPECT_EQ(gHeard, (Heard{"open 1 for 16"}));
}

TEST_F(
  WorkHintTest,
  ItsEndClosesTheSession
)
{
  {
    WorkHint hint(Calls());
    hint.Follow({7}, 16ms);
  }
  EXPECT_EQ(gOpen, 0);
}

TEST_F(
  WorkHintTest,
  WhereTheSystemTakesNoHintsNothingHappens
)
{
  WorkHint hint((WorkHintCalls()));
  hint.Follow({7}, 16ms);
  hint.Report(9ms);
  hint.Stop();
  EXPECT_FALSE(hint.Active());
}

TEST(
  FrameTarget,
  IsTheLongerOfTheGamesAndTheDisplaysFrame
)
{
  using platform::speed::FrameTarget;
  EXPECT_EQ(FrameTarget(50.0f, 100), 20ms);
  EXPECT_EQ(FrameTarget(200.0f, 100), 10ms); // the display shows no more
  EXPECT_EQ(FrameTarget(0.0f, 100), 10ms);
  EXPECT_EQ(FrameTarget(50.0f, 0), 20ms);
  EXPECT_EQ(FrameTarget(0.0f, 0), 0ms);
}
