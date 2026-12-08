// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Vladislav Smetannikov and contributors. No license is granted; see LEGAL.md.
#include "gpg/core/profiling/Profiler.h"
#include <gtest/gtest.h>
#include <string>

TEST(
  Existing_ProfilerFacade,
  FacadeMacros
)
{
  FAF_PROFILE_FRAME("TestFrame");
  FAF_PROFILE_FRAME_DEFAULT();
  {
    FAF_PROFILE_ZONE();
    FAF_PROFILE_ZONE_NAMED("TestZone");
    const char* tag = "info";
    FAF_PROFILE_ZONE_TEXT(tag, 4);
  }
  FAF_PROFILE_SET_THREAD_NAME("MainTestThread");

  // Verify macros produce valid expressions in conditionals
  if (true)
    FAF_PROFILE_ZONE_NAMED("TrueBranch");
  else
    FAF_PROFILE_ZONE_NAMED("FalseBranch");

  SUCCEED();
}
