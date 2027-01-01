// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// A file that takes only a free name (src/platform/NewFile.h).
#include <gtest/gtest.h>

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <expected>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <system_error>
#include <utility>

#include "platform/NewFile.h"
#include "platform/PlatformDefines.h"

namespace
{
  class NewFile : public ::testing::Test
  {
  protected:
    void SetUp() override
    {
      std::filesystem::remove_all(mFolder);
      std::filesystem::create_directories(mFolder);
    }

    void TearDown() override
    {
      std::error_code error;
      std::filesystem::remove_all(mFolder, error);
    }

    static void Write(
      const std::filesystem::path& file,
      const std::string& text
    )
    {
      std::ofstream(file, std::ios::binary) << text;
    }

    [[nodiscard]] static std::string Read(
      const std::filesystem::path& file
    )
    {
      std::ifstream in(file, std::ios::binary);
      return {std::istreambuf_iterator<char>(in), {}};
    }

    [[nodiscard]] std::ptrdiff_t Files() const
    {
      return std::ranges::distance(std::filesystem::directory_iterator(mFolder), std::filesystem::directory_iterator());
    }

    const std::filesystem::path mFolder = std::filesystem::path(::testing::TempDir()) / "scfa_new_file";
    const std::filesystem::path mName =
      mFolder / u8"\u0438\u0433\u0440\u0430.txt"; // outside ASCII, as a player's folder may be
  };

  TEST_F(
    NewFile,
    ATakenNameStaysAndTheSameFileTakesTheNextOne
  )
  {
    Write(mName, "older");
    auto file = platform::NewFile::In(mFolder);
    ASSERT_TRUE(file) << file.error().message();
    Write(file->Part(), "newer");

    const auto first = file->Publish(mName);
    ASSERT_TRUE(first) << first.error().message();
    EXPECT_FALSE(*first);
    EXPECT_EQ(Read(mName), "older");
    EXPECT_EQ(Read(file->Part()), "newer");

    const auto second = file->Publish(mFolder / "second");
    ASSERT_TRUE(second) << second.error().message();
    EXPECT_TRUE(*second);
    EXPECT_EQ(Read(mFolder / "second"), "newer");
    EXPECT_EQ(Files(), 2);
  }

  /**
   * The last two are for file systems without the system's own step.
   */
  TEST_F(
    NewFile,
    EachWayTakesAFreeNameOnlyAndLeavesBothFilesOtherwise
  )
  {
    using Way = std::expected<bool, std::error_code> (*)(const std::filesystem::path&, const std::filesystem::path&);
    constexpr Way kWays[] = {
      &platform::RenameToFree,
#if SCFA_PLATFORM_POSIX
      &platform::LinkToFree,
      &platform::ReserveFree,
#endif
    };
    const std::filesystem::path file = mFolder / "file";
    for (const Way way : kWays) {
      Write(file, "text");
      const auto free = way(file, mName);
      ASSERT_TRUE(free) << free.error().message();
      EXPECT_TRUE(*free);
      EXPECT_EQ(Read(mName), "text");
      EXPECT_EQ(Files(), 1);

      Write(file, "newer");
      const auto taken = way(file, mName);
      ASSERT_TRUE(taken) << taken.error().message();
      EXPECT_FALSE(*taken);
      EXPECT_EQ(Read(mName), "text");
      EXPECT_EQ(Read(file), "newer");
      std::filesystem::remove(mName);

      std::filesystem::create_directory(mName);
      const auto folder = way(file, mName);
      ASSERT_TRUE(folder) << folder.error().message();
      EXPECT_FALSE(*folder) << "a folder has the name";
      std::filesystem::remove(mName);

      EXPECT_FALSE(way(file, mFolder / "no folder" / "name")) << "no taken name, but an error";
      EXPECT_FALSE(way(mFolder / "no file", mName));
      EXPECT_EQ(Read(file), "newer");
      EXPECT_EQ(Files(), 1) << "a failure leaves something under the name";
      std::filesystem::remove(file);
    }
  }

  TEST_F(
    NewFile,
    ReplaceTakesTheNameFromAnOlderFile
  )
  {
    Write(mName, "older");
    auto file = platform::NewFile::In(mFolder);
    ASSERT_TRUE(file) << file.error().message();
    Write(file->Part(), "newer");
    EXPECT_TRUE(file->Replace(mFolder / "no folder" / "name"));
    EXPECT_EQ(Read(mName), "older");
    EXPECT_FALSE(file->Replace(mName));
    EXPECT_EQ(Read(mName), "newer");
    EXPECT_EQ(Files(), 1);
  }

  /**
   * The computer was switched off in the middle of a save.
   */
  TEST_F(
    NewFile,
    OneThatAProgramLeftGoesAfterADayAndNoOther
  )
  {
    const auto old = std::filesystem::file_time_type::clock::now() - std::chrono::hours(48);
    // A folder is looked at once in a program, so each run of this case has its own.
    const std::filesystem::path folder =
      mFolder / std::to_string(std::chrono::steady_clock::now().time_since_epoch() / std::chrono::nanoseconds(1));
    std::filesystem::create_directory(folder);
    for (const char* const name : {"scfa-00000001.part", "scfa-old.txt", "mine.part"}) {
      Write(folder / name, name);
      std::filesystem::last_write_time(folder / name, old);
    }
    Write(folder / "scfa-00000002.part", "another program writes it now");
    {
      const auto file = platform::NewFile::In(folder);
      ASSERT_TRUE(file) << file.error().message();
      EXPECT_LE(file->Part().filename().native().size(), 18u)
        << "a long name in the making may not fit where the last fits";
    }
    EXPECT_FALSE(std::filesystem::exists(folder / "scfa-00000001.part"));
    EXPECT_TRUE(std::filesystem::exists(folder / "scfa-00000002.part"));
    EXPECT_TRUE(std::filesystem::exists(folder / "scfa-old.txt"));
    EXPECT_TRUE(std::filesystem::exists(folder / "mine.part"));
  }

  TEST_F(
    NewFile,
    TwoInTheMakingAreTwoFilesAndEachGoesWithItsOwner
  )
  {
    {
      auto one = platform::NewFile::In(mFolder);
      const auto two = platform::NewFile::In(mFolder);
      ASSERT_TRUE(one && two);
      EXPECT_NE(one->Part(), two->Part());
      EXPECT_FALSE(std::filesystem::exists(mName));
      EXPECT_EQ(Files(), 2);
      const platform::NewFile moved = std::move(*one);
      EXPECT_TRUE(std::filesystem::exists(moved.Part()));
    }
    EXPECT_EQ(Files(), 0);
  }
} // namespace
