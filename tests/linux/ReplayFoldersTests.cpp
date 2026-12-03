// Engine addition (issue #522): FAF's and the game's own folders as the launcher finds them on POSIX, where the
// engine's own paths keep Windows' backslashes and faf-launch starts the game with an init file outside FAF's data
// folder.

#include <gtest/gtest.h>

#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <optional>
#include <string>
#include <vector>

#include "moho/app/ReplayFolders.h"

namespace
{
  namespace fs = std::filesystem;

  /** A fresh home folder, HOME pointing at it, restored afterwards. */
  class ReplayFolders : public ::testing::Test
  {
  protected:
    void SetUp() override
    {
      char pattern[] = "/tmp/faf-replay-folders-XXXXXX";
      ASSERT_NE(::mkdtemp(pattern), nullptr);
      mHome = fs::canonical(pattern);
      const char* const home = std::getenv("HOME");
      mSavedHome = home != nullptr ? std::optional<std::string>(home) : std::nullopt;
      ::setenv("HOME", mHome.c_str(), 1);
    }

    void TearDown() override
    {
      if (mSavedHome) {
        ::setenv("HOME", mSavedHome->c_str(), 1);
      } else {
        ::unsetenv("HOME");
      }
      std::error_code ignored;
      fs::remove_all(mHome, ignored);
    }

    static void Touch(
      const fs::path& file
    )
    {
      fs::create_directories(file.parent_path());
      std::ofstream(file) << "x";
    }

    [[nodiscard]] static std::size_t Count(
      const std::vector<fs::path>& folders,
      const fs::path& folder
    )
    {
      return static_cast<std::size_t>(std::ranges::count(folders, folder));
    }

    fs::path mHome;
    std::optional<std::string> mSavedHome;
  };
} // namespace

TEST_F(
  ReplayFolders,
  TheGamesOwnFolderIsFoundByItsBackslashPath
)
{
  const fs::path profile =
    mHome / "Documents/My Games/Gas Powered Games/Supreme Commander Forged Alliance/replays/player";
  Touch(profile / "LastGame.SCFAReplay");
  // As USER_GetReplayDir() spells it (the log line of the report).
  const std::string engine =
    mHome.string() + "/Documents\\My Games\\Gas Powered Games\\Supreme Commander Forged Alliance\\replays\\";
  EXPECT_EQ(moho::NativeFolder(engine), profile.parent_path());
  EXPECT_TRUE(fs::exists(moho::NativeFolder(engine) / "player" / "LastGame.SCFAReplay"));
}

TEST_F(
  ReplayFolders,
  TheVaultBesideTheReplayFolderIsTheGamesOwn
)
{
  // The default vault (maps, mods) is the folder the replay folder is in, never the home folder.
  const std::string engine = mHome.string() + "/Documents\\My Games\\Company\\Product\\replays\\";
  EXPECT_EQ(moho::NativeFolder(engine).parent_path(), mHome / "Documents/My Games/Company/Product");
}

TEST_F(
  ReplayFolders,
  FafLaunchsInitFolderLeadsToFafsDataFolder
)
{
  // faf-launch: ~/.local/share/faf-re/init/bin/init_faf.lua, and gamedata a link into the client's data folder, which
  // a player may have moved out of ~/.faforever.
  const fs::path data = mHome / "games/fafdata";
  Touch(data / "gamedata/lua.nx2");
  Touch(data / "replays/1.fafreplay");
  const fs::path init = mHome / ".local/share/faf-re/init";
  Touch(init / "bin/init_faf.lua");
  fs::create_directory_symlink(data / "gamedata", init / "gamedata");
  const std::vector<fs::path> folders = moho::FafDataFolders(init / "bin/init_faf.lua");
  EXPECT_EQ(Count(folders, data), 1u);
  EXPECT_EQ(Count(folders, mHome / ".faforever"), 1u);
}

TEST_F(
  ReplayFolders,
  AGamedataOnAnotherDiskStillLeadsToFafsDataFolder
)
{
  // FAF's own gamedata may be a link to a bigger disk: the replays stay in FAF's data folder.
  const fs::path data = mHome / "games/fafdata";
  Touch(mHome / "disk2/gamedata/lua.nx2");
  Touch(data / "replays/1.fafreplay");
  fs::create_directory_symlink(mHome / "disk2/gamedata", data / "gamedata");
  const fs::path init = mHome / ".local/share/faf-re/init";
  Touch(init / "bin/init_faf.lua");
  fs::create_directory_symlink(data / "gamedata", init / "gamedata");
  EXPECT_EQ(Count(moho::FafDataFolders(init / "bin/init_faf.lua"), data), 1u);
}

TEST_F(
  ReplayFolders,
  TheClientsDefaultFolderIsListedOnce
)
{
  // A client that starts the game itself passes its own init file: the same folder by three ways.
  const fs::path data = mHome / ".faforever";
  Touch(data / "bin/init_faf.lua");
  Touch(data / "gamedata/lua.nx2");
  Touch(data / "replays/1.fafreplay");
  EXPECT_EQ(moho::FafDataFolders(data / "bin/init_faf.lua"), std::vector<fs::path>{data});
}

TEST_F(
  ReplayFolders,
  WithoutAnInitFileTheDefaultFolderIsLeft
)
{
  EXPECT_EQ(moho::FafDataFolders({}), std::vector<fs::path>{mHome / ".faforever"});
}
