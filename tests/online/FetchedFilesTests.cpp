// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
// Added in our engine implementation: which maps and mods the launcher puts into the app's cache on Android
// (moho/app/FetchedFiles.h).

#include <gtest/gtest.h>

#include <filesystem>
#include <string>
#include <vector>

#include "moho/app/FetchedFiles.h"

namespace
{
  class FetchedFiles : public ::testing::Test
  {
  protected:
    void SetUp() override
    {
      mRoot = std::filesystem::path(::testing::TempDir()) / "scfa_fetched_files";
      std::filesystem::remove_all(mRoot);
      mFolders = {mRoot / "vault", mRoot / "cache"};
      std::filesystem::create_directories(mFolders.own);
      std::filesystem::create_directories(mFolders.cache);
    }

    void TearDown() override
    {
      std::error_code error;
      std::filesystem::remove_all(mRoot, error);
    }

    [[nodiscard]] std::filesystem::path Place(
      const std::vector<std::string>& files,
      const bool forGame = true
    ) const
    {
      return moho::fetched::Place(mFolders, files, forGame);
    }

    std::filesystem::path mRoot;
    moho::fetched::Folders mFolders;
  };

  TEST_F(
    FetchedFiles,
    OnlyWhatAGameNeedsGoesIntoTheCache
  )
  {
    const std::vector<std::string> files{"mod_info.lua", "hook/lua/sim/unit.lua", ""};
    EXPECT_EQ(Place(files), mFolders.cache);
    EXPECT_EQ(Place(files, false), mFolders.own) << "the player chose it";
  }

  // FAF's init file mounts these for the maps and mods in the player's folders, and knows no other folder.
  TEST_F(
    FetchedFiles,
    WhatTheInitFileMountsOnTheSideStaysWithThePlayer
  )
  {
    EXPECT_EQ(Place({"mod_info.lua", "Sounds/Units.xwb"}), mFolders.own);
    EXPECT_EQ(Place({"Mission_scenario.lua", "movies/intro.sfd"}), mFolders.own);
    EXPECT_EQ(Place({"mod_info.lua", "custom-strategic-icons\\a.dds"}), mFolders.own);
    EXPECT_EQ(Place({"mod_info.lua", "custom-strategic-icons.scd"}), mFolders.own);
    EXPECT_EQ(Place({"mod_info.lua", "lua/sounds/list.lua", "sounds.lua"}), mFolders.cache);
  }

  TEST_F(
    FetchedFiles,
    AMapIsFoundInEitherFolderAndThePlayersFirst
  )
  {
    std::filesystem::create_directories(mFolders.cache / "seton");
    EXPECT_EQ(moho::fetched::Find(mFolders, "seton"), mFolders.cache / "seton");
    std::filesystem::create_directories(mFolders.own / "seton");
    EXPECT_EQ(moho::fetched::Find(mFolders, "seton"), mFolders.own / "seton");
    EXPECT_EQ(moho::fetched::Find(mFolders, "nowhere"), mFolders.own / "nowhere");
  }

  // Windows, Linux and macOS have one folder for both.
  TEST_F(
    FetchedFiles,
    WithoutACacheAllIsThePlayers
  )
  {
    mFolders.cache = mFolders.own;
    EXPECT_EQ(Place({"mod_info.lua"}), mFolders.own);
    EXPECT_EQ(moho::fetched::Find(mFolders, "Balance"), mFolders.own / "Balance");
  }
} // namespace
