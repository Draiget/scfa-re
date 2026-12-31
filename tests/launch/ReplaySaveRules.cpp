// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
/**
 * Save Replay copies the match that was played, from where its recording really went (issue #1473).
 *
 * It once put the file's name together from the profile and LastGame, and gave the player an older match whenever the
 * last one was recorded somewhere else or not at all. The tests of moho/misc/ReplaySource.h hold what it does; these
 * rules hold that the game asks it: the script's function names no file, and every session forgets the match before it
 * where its recording opens.
 */

#include "Rules.h"

using namespace rules;

namespace
{
  constexpr const char* kSave = "src/moho/sim/UserLuaFiles.cpp";
  constexpr const char* kSession = "src/moho/sim/WldSessionControl.cpp";

  Breaches SaveReplayAsksForTheMatchsOwnFile(
    const Texts& texts
  )
  {
    constexpr const char* kWhy = "the player gets an older match under the name of the one just played";
    Breaches breaches;
    const std::string& save = texts.at(kSave);
    if (save.contains("LastGame") || !save.contains("REPLAY_SaveMatchRecording(")) {
      breaches.push_back(
        {kSave, 1, "Save Replay goes by the name LastGame", kWhy, "Copy with REPLAY_SaveMatchRecording"}
      );
    }
    const std::string& session = texts.at(kSession);
    const std::string open = "VCR_CreateReplay(";
    const std::size_t at = session.find(open);
    const std::size_t forgets = session.find("REPLAY_SetMatchRecording(nullptr)");
    if (
      at == std::string::npos || forgets == std::string::npos || forgets > at ||
      session.find(open, at + 1) != std::string::npos
    ) {
      breaches.push_back(
        {kSession,
         1,
         "a recording opens without OpenReplaySink",
         kWhy,
         "Open every session's recording in OpenReplaySink, which forgets the last match's first"}
      );
    }
    return breaches;
  }

  const Texts& Engine()
  {
    static const Texts texts = [] {
      Texts all;
      Read(all, "src/moho/sim", std::regex(R"(.*/(UserLuaFiles|WldSessionControl)\.cpp)"));
      return all;
    }();
    return texts;
  }

  TEST(
    ReplaySaveRules,
    SaveReplayAsksForTheMatchsOwnFile
  )
  {
    const Breaches breaches = SaveReplayAsksForTheMatchsOwnFile(Engine());
    EXPECT_TRUE(breaches.empty()) << Tell(breaches);
  }

  TEST(
    ReplaySaveRules,
    SaveReplayAsksForTheMatchsOwnFile_FindsEachMistake
  )
  {
    ExpectFound(
      SaveReplayAsksForTheMatchsOwnFile,
      Planted(Engine(), kSave, "", "const fa::string last = Loc(state, \"<LOC Engine0030>LastGame\");\n"),
      kSave,
      "LastGame"
    );
    ExpectFound(
      SaveReplayAsksForTheMatchsOwnFile,
      Planted(Engine(), kSession, "", "void Planted() { sink = VCR_CreateReplay(info, name); }\n"),
      kSession,
      "OpenReplaySink"
    );
    ExpectFound(
      SaveReplayAsksForTheMatchsOwnFile,
      Planted(Engine(), kSession, "REPLAY_SetMatchRecording(nullptr);", ""),
      kSession,
      "OpenReplaySink"
    );
  }
} // namespace
