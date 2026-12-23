// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// One function may give the display another mode (platform::window::SetFullscreenMode), and not on macOS, where the
// resolution and refresh rate of the whole display changed with the game: https://github.com/Draiget/scfa-re/issues/876
// Read from the sources, as a mode switch can't be tried without a player's display.

#include <cctype>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <string_view>
#include <vector>

#include <gtest/gtest.h>

#include "platform/Window.h"

namespace
{
  struct Source
  {
    std::string path; ///< from src/, with '/'
    std::string text; ///< without white space, so that a line break inside a call doesn't matter
  };

  const std::vector<Source>& Sources()
  {
    static const std::vector<Source> sources = [] {
      std::vector<Source> read;
      const std::filesystem::path root = SCFA_TEST_SRC_DIR;
      for (const auto& entry : std::filesystem::recursive_directory_iterator(root)) {
        const std::string extension = entry.path().extension().string();
        if (
          extension != ".cpp" && extension != ".h" && extension != ".hpp" && extension != ".inl" && extension != ".mm"
        ) {
          continue;
        }
        std::ifstream file(entry.path(), std::ios::binary);
        std::string text{std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>()};
        std::erase_if(text, [](const unsigned char c) {
          return std::isspace(c) != 0;
        });
        read.push_back({entry.path().lexically_relative(root).generic_string(), std::move(text)});
      }
      return read;
    }();
    return sources;
  }

  /** Where `text` (Source::text) gives SDL a display mode; `nullptr` there is full screen at the display's own. */
  std::vector<std::size_t> CallsWithAMode(
    const std::string& text
  )
  {
    constexpr std::string_view kCall = "SDL_SetWindowFullscreenMode(";
    std::vector<std::size_t> calls;
    for (std::size_t at = text.find(kCall); at != std::string::npos; at = text.find(kCall, at + 1)) {
      if (!text.substr(at, text.find(')', at) - at).ends_with(",nullptr")) {
        calls.push_back(at);
      }
    }
    return calls;
  }

  TEST(
    DisplayModeRule,
    TheWindowSystemIsAskedForAModeInOnePlaceOnly
  )
  {
    std::vector<std::string> places;
    for (const Source& source : Sources()) {
      places.insert(places.end(), CallsWithAMode(source.text).size(), source.path);
    }
    EXPECT_EQ(places, std::vector<std::string>{"platform/sdl/WindowSdl.cpp"});
  }

  TEST(
    DisplayModeRule,
    ThatPlaceLeavesFirstWhereTheModeIsNotTheGames
  )
  {
    for (const Source& source : Sources()) {
      if (source.path != "platform/sdl/WindowSdl.cpp") {
        continue;
      }
      const std::size_t function = source.text.find("boolSetFullscreenMode(");
      ASSERT_NE(function, std::string::npos);
      const std::size_t body = source.text.find('{', function);
      EXPECT_EQ(
        source.text.find(
          "{if(!ChangesDisplayMode()||window==nullptr||sdl::IsChild(AsWindow(window))){returnfalse;}", function
        ),
        body
      );
      // The calls that name a mode are in this function, behind that way out.
      std::size_t end = body;
      for (int depth = 0; end < source.text.size(); ++end) {
        depth += source.text[end] == '{' ? 1 : source.text[end] == '}' ? -1 : 0;
        if (depth == 0) {
          break;
        }
      }
      for (const std::size_t call : CallsWithAMode(source.text)) {
        EXPECT_TRUE(call > body && call < end) << "at character " << call << " of the file without white space";
      }
      return;
    }
    FAIL() << "platform/sdl/WindowSdl.cpp was not read";
  }

  TEST(
    DisplayModeRule,
    NothingAsksTheSystemBesideTheWindowSystem
  )
  {
    for (const Source& source : Sources()) {
      for (const std::string_view call :
           {"CGDisplaySetDisplayMode(",
            "CGConfigureDisplayWithDisplayMode(",
            "CGDisplayCapture",
            "CGCaptureAllDisplays",
            "ChangeDisplaySettings",
            "XRRSet"}) {
        EXPECT_EQ(source.text.find(call), std::string::npos) << source.path << " has " << call;
      }
    }
  }

  // A size or a rate that changes while the game runs has to reach the lists, and the list the mode in use.
  TEST(
    DisplayModeRule,
    TheWindowSystemTellsOfEveryChangeAndTheModeInUse
  )
  {
    for (const Source& source : Sources()) {
      if (source.path != "platform/sdl/WindowSdl.cpp") {
        continue;
      }
      const std::size_t taken = source.text.find("++gDisplaysVersion;");
      ASSERT_NE(taken, std::string::npos);
      const std::string cases = source.text.substr(taken > 500 ? taken - 500 : 0, taken > 500 ? 500 : taken);
      for (const std::string_view event : {"ADDED", "REMOVED", "DESKTOP_MODE_CHANGED"}) {
        EXPECT_NE(cases.find("caseSDL_EVENT_DISPLAY_" + std::string(event) + ":"), std::string::npos) << event;
      }
      EXPECT_NE(source.text.find("returnWithModeInUse("), std::string::npos);
      return;
    }
    FAIL() << "platform/sdl/WindowSdl.cpp was not read";
  }

  TEST(
    DisplayModeRule,
    OnMacosTheModeStays
  )
  {
#if SCFA_PLATFORM_MACOS // the one system whose displays keep their mode
    EXPECT_FALSE(platform::window::ChangesDisplayMode());
#else
    EXPECT_TRUE(platform::window::ChangesDisplayMode());
#endif
  }
} // namespace
