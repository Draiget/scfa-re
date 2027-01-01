// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Save Replay (src/moho/misc/ReplaySource.cpp, issue #1473): the copy is the match that played last, from where it was
// written, and never an older match's file.
#include <gtest/gtest.h>

#include <chrono>
#include <filesystem>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

#include "CoreTestSupport.h"
#include "moho/app/LauncherPaths.h"
#include "moho/misc/ReplaySource.h"
#include "platform/PlatformDefines.h"
#include "scfa/core/streams/FileStream.h"

namespace
{
  using scfa_core_tests::PatternBytes;
  using scfa_core_tests::ReadWholeFile;
  using scfa_core_tests::TempDir;
  using scfa_core_tests::WriteWholeFile;

  class ReplaySource : public ::testing::Test
  {
  protected:
    void SetUp() override
    {
      std::filesystem::create_directories(mDir.Path() / "player");
      WriteWholeFile(LastGame(), kOlder);
    }

    void TearDown() override
    {
      moho::REPLAY_SetMatchRecording(nullptr);
    }

    [[nodiscard]] std::string Folder() const
    {
      return (mDir.Path() / "player").string() + "/";
    }
    [[nodiscard]] std::string LastGame() const
    {
      return Folder() + "LastGame.SCFAReplay";
    }

    /**
     * A match loads and its recording opens at `target`, as OpenReplaySink and VCR_CreateReplay do it.
     */
    [[nodiscard]] static std::unique_ptr<scfa::Stream> LoadMatch(
      const std::string& target,
      moho::CMatchStart& start
    )
    {
      start.SetRecording(nullptr);
      auto recording = moho::REPLAY_Recording(target);
      std::unique_ptr<scfa::Stream> sink =
        std::make_unique<scfa::FileStream>(target.c_str(), scfa::Stream::ModeSend, 0u, 4096);
      sink = moho::REPLAY_WatchRecording(std::move(sink), recording);
      start.SetRecording(std::move(recording));
      return sink;
    }

    /**
     * The same, and a session takes its simulation.
     */
    [[nodiscard]] static std::unique_ptr<scfa::Stream> StartMatch(
      const std::string& target
    )
    {
      moho::CMatchStart start;
      auto sink = LoadMatch(target, start);
      start.Take();
      return sink;
    }

    /**
     * A match whose load is given up after its simulation started: the recording closes as it should, and no session
     * took it.
     */
    void GiveUpLoad(
      const std::string& target
    ) const
    {
      moho::CMatchStart start;
      auto sink = LoadMatch(target, start);
      sink->Write(kOlder.data(), kOlder.size());
      sink.reset();
    }

    [[nodiscard]] static std::string Refusal(
      const std::string& folder
    )
    {
      const auto saved = moho::REPLAY_SaveMatchRecording(folder, "kept.SCFAReplay");
      return saved ? "saved" : saved.error();
    }

    [[nodiscard]] bool NothingKept() const
    {
      return !std::filesystem::exists(Folder() + "kept.SCFAReplay");
    }

    const std::string kOlder = PatternBytes(9000u, 7u);
    const std::string kNothing;
    const std::string kPlayed = PatternBytes(10001u, 11u); // more than the file stream holds back at once
    TempDir mDir;
  };

  TEST_F(
    ReplaySource,
    AMatchRecordedElsewhereIsSavedFromThere
  )
  {
    const std::string target = mDir.File("chosen.SCFAReplay");
    auto sink = StartMatch(target);
    sink->Write(kPlayed.data(), kPlayed.size());
    sink.reset();
    const auto watching = moho::REPLAY_SaveMatchRecording(Folder(), "kept.SCFAReplay", true);
    EXPECT_EQ(watching ? "saved" : watching.error(), "The replay can be saved once you have left the game.");
    EXPECT_TRUE(NothingKept());
    EXPECT_EQ(Refusal(Folder()), "saved");
    EXPECT_EQ(ReadWholeFile(Folder() + "kept.SCFAReplay"), kPlayed);
    EXPECT_EQ(ReadWholeFile(target), kPlayed);
    EXPECT_EQ(ReadWholeFile(LastGame()), kOlder);
  }

  TEST_F(
    ReplaySource,
    AMatchRecordedUnderTheUsualNameIsSaved
  )
  {
    auto sink = StartMatch(LastGame());
    sink->Write(kPlayed.data(), kPlayed.size());
    sink.reset();
    EXPECT_EQ(Refusal(Folder()), "saved");
    EXPECT_EQ(ReadWholeFile(Folder() + "kept.SCFAReplay"), kPlayed);
    // The first save of a player whose replays all went elsewhere makes the folder.
    const std::string fresh = (mDir.Path() / "another").string() + "/";
    EXPECT_EQ(Refusal(fresh), "saved");
    EXPECT_EQ(ReadWholeFile(fresh + "kept.SCFAReplay"), kPlayed);
  }

  TEST_F(
    ReplaySource,
    AReplayThatIsStillWrittenIsNotSaved
  )
  {
    auto sink = StartMatch(mDir.File("chosen.SCFAReplay"));
    sink->Write(kPlayed.data(), kPlayed.size());
    EXPECT_EQ(Refusal(Folder()), "The replay can be saved once the game has ended.");
    EXPECT_TRUE(NothingKept());
    sink.reset();
    EXPECT_EQ(Refusal(Folder()), "saved");
  }

  TEST_F(
    ReplaySource,
    AMatchWithoutAReplayHereNeverGivesTheOneBefore
  )
  {
    auto before = StartMatch(mDir.File("chosen.SCFAReplay"));
    before->Write(kPlayed.data(), kPlayed.size());
    // The next match starts while the last one's file is still open, and isn't recorded: its file was refused.
    moho::REPLAY_SetMatchRecording(nullptr);
    before.reset();
    EXPECT_EQ(Refusal(Folder()), "This game has no replay on this computer.");
    EXPECT_TRUE(NothingKept());
  }

  /**
   * Issue #1477: the recording of a load given up was saved as the match that had been played.
   */
  TEST_F(
    ReplaySource,
    ALoadGivenUpLeavesTheMatchBeforeIt
  )
  {
    auto played = StartMatch(mDir.File("chosen.SCFAReplay"));
    played->Write(kPlayed.data(), kPlayed.size());
    played.reset();
    GiveUpLoad(mDir.File("given-up.SCFAReplay"));
    EXPECT_EQ(Refusal(Folder()), "saved");
    EXPECT_EQ(ReadWholeFile(Folder() + "kept.SCFAReplay"), kPlayed);
  }

  TEST_F(
    ReplaySource,
    ALoadGivenUpIsNoMatch
  )
  {
    GiveUpLoad(mDir.File("given-up.SCFAReplay"));
    EXPECT_EQ(Refusal(Folder()), "This game has no replay on this computer.");
    EXPECT_TRUE(NothingKept());
  }

  /**
   * Both recorded under one name: the match's file is gone, and what stands there now isn't it.
   */
  TEST_F(
    ReplaySource,
    ALoadGivenUpInTheMatchsOwnFileIsNotSaved
  )
  {
    using std::filesystem::last_write_time;
    StartMatch(LastGame()).reset();
    GiveUpLoad(LastGame());
    last_write_time(LastGame(), last_write_time(LastGame()) + std::chrono::seconds(5)); // the clock's step
    EXPECT_EQ(Refusal(Folder()), "The replay couldn't be copied.");
    EXPECT_TRUE(NothingKept());
  }

  TEST_F(
    ReplaySource,
    AMatchIsTheLastOneOnceASessionTakesIt
  )
  {
    StartMatch(mDir.File("chosen.SCFAReplay")).reset();
    moho::CMatchStart start;
    auto sink = LoadMatch(mDir.File("next.SCFAReplay"), start);
    moho::CMatchStart taken = std::move(start); // from the early simulation to its session
    start = moho::CMatchStart{};
    taken.Take();
    EXPECT_EQ(Refusal(Folder()), "The replay can be saved once the game has ended.");
    sink->Write(kPlayed.data(), kPlayed.size());
    sink.reset();
    EXPECT_EQ(Refusal(Folder()), "saved");
    EXPECT_EQ(ReadWholeFile(Folder() + "kept.SCFAReplay"), kPlayed);
    moho::CMatchStart{}.Take(); // the battle behind the launcher, or a replay
    EXPECT_EQ(Refusal(Folder()), "saved");
    moho::CMatchStart unrecorded;
    unrecorded.SetRecording(nullptr);
    unrecorded.Take();
    EXPECT_EQ(Refusal(Folder()), "This game has no replay on this computer.");
  }

  TEST_F(
    ReplaySource,
    AReplayThatIsGoneIsNotSaved
  )
  {
    const std::string target = mDir.File("chosen.SCFAReplay");
    StartMatch(target).reset();
    std::filesystem::remove(target);
    EXPECT_EQ(Refusal(Folder()), "The replay couldn't be copied.");
    EXPECT_TRUE(NothingKept());
  }

  /**
   * Two games of one player share the usual name, and the other one ends later.
   */
  TEST_F(
    ReplaySource,
    AFileThatAnotherGameWroteSinceIsNotSaved
  )
  {
    auto sink = StartMatch(LastGame());
    sink->Write(kPlayed.data(), kPlayed.size());
    sink.reset();
    WriteWholeFile(LastGame(), kOlder);
    std::filesystem::last_write_time(
      LastGame(), std::filesystem::last_write_time(LastGame()) + std::chrono::seconds(5)
    );
    EXPECT_EQ(Refusal(Folder()), "The replay couldn't be copied.");
    EXPECT_TRUE(NothingKept());
  }

  TEST_F(
    ReplaySource,
    AReplayRecordedUnderTheChosenNameStaysAsItIs
  )
  {
    auto sink = StartMatch(Folder() + "kept.SCFAReplay");
    sink->Write(kPlayed.data(), kPlayed.size());
    sink.reset();
    EXPECT_EQ(Refusal(Folder()), "saved");
    EXPECT_EQ(ReadWholeFile(Folder() + "kept.SCFAReplay"), kPlayed);
  }

  /**
   * The same file by another spelling: the command line's name against the profile folder's.
   */
  TEST_F(
    ReplaySource,
    AReplayRecordedThereByAnotherSpellingStaysAsItIs
  )
  {
    auto sink = StartMatch((mDir.Path() / "player" / ".." / "player" / "kept.SCFAReplay").string());
    sink->Write(kPlayed.data(), kPlayed.size());
    sink.reset();
    EXPECT_EQ(Refusal(Folder()), "saved");
    EXPECT_EQ(ReadWholeFile(Folder() + "kept.SCFAReplay"), kPlayed);
  }

  /**
   * A file on a full disk: it takes its first writes and no more.
   */
  class CFullDisk final : public scfa::Stream
  {
  public:
    explicit CFullDisk(
      const bool whenItCloses
    )
      : mWhenItCloses(whenItCloses)
    {}

    void VirtWrite(
      const char*,
      std::size_t
    ) override
    {
      if (!mWhenItCloses) {
        throw std::runtime_error("There is not enough space on the disk.");
      }
    }

    void VirtFlush() override
    {
      if (mWhenItCloses) {
        throw std::runtime_error("There is not enough space on the disk.");
      }
    }

  private:
    bool mWhenItCloses;
  };

  TEST_F(
    ReplaySource,
    AReplayThatWasCutShortIsNotSaved
  )
  {
    for (const bool whenItCloses : {false, true}) {
      const std::string target = mDir.File("chosen.SCFAReplay");
      WriteWholeFile(target, kPlayed.substr(0, 4096));
      auto recording = moho::REPLAY_Recording(target);
      auto sink = moho::REPLAY_WatchRecording(std::make_unique<CFullDisk>(whenItCloses), recording);
      moho::REPLAY_SetMatchRecording(recording);
      // The match plays on without its replay: nobody hears of it, then or at the next write (issue #1486).
      sink->Write(kPlayed.data(), kPlayed.size());
      EXPECT_EQ(recording->state, whenItCloses ? moho::ERecordingState::Written : moho::ERecordingState::Failed);
      sink->VirtFlush();
      EXPECT_EQ(recording->state, moho::ERecordingState::Failed);
      sink->Write(kPlayed.data(), kPlayed.size());
      sink->VirtFlush();
      sink.reset();
      EXPECT_EQ(Refusal(Folder()), "The replay couldn't be copied.") << whenItCloses;
      EXPECT_TRUE(NothingKept());
    }
  }

#if SCFA_PLATFORM_LINUX // /dev/full, a file that is always full
  TEST_F(
    ReplaySource,
    AFileOnAFullDiskEndsTheRecordingOnly
  )
  {
    for (const std::size_t size :
         {std::size_t{10u}, kPlayed.size()}) { // less than the file stream holds back, and more
      auto recording = moho::REPLAY_Recording("/dev/full");
      std::unique_ptr<scfa::Stream> file =
        std::make_unique<scfa::FileStream>("/dev/full", scfa::Stream::ModeSend, 0u, 4096);
      auto sink = moho::REPLAY_WatchRecording(std::move(file), recording);
      sink->Write(kPlayed.data(), size);
      sink->VirtFlush();
      EXPECT_EQ(recording->state, moho::ERecordingState::Failed) << size;
      sink->Write(kPlayed.data(), size);
      sink.reset();
      EXPECT_EQ(recording->state, moho::ERecordingState::Failed) << size;
    }
  }
#endif

  /**
   * The link to the launcher closes in the match.
   */
  TEST_F(
    ReplaySource,
    ALauncherThatIsGoneEndsTheRecordingOnly
  )
  {
    auto recording = moho::REPLAY_Recording("gpgnet://127.0.0.1:15000/28297458/One.SCFAreplay");
    auto sink = moho::REPLAY_WatchRecording(std::make_unique<CFullDisk>(false), recording);
    sink->Write(kPlayed.data(), kPlayed.size());
    sink->VirtFlush();
    EXPECT_EQ(recording->state, moho::ERecordingState::Failed);
  }

  TEST_F(
    ReplaySource,
    AReplaySentToALauncherIsNotSaved
  )
  {
    moho::REPLAY_SetMatchRecording(moho::REPLAY_Recording("gpgnet://127.0.0.1:15000/28297458/One.SCFAreplay"));
    EXPECT_EQ(Refusal(Folder()), "This game's replay went to its launcher, so it can't be saved here.");
    EXPECT_TRUE(NothingKept());
  }

  /**
   * The simulating program records under the usual name, where an older match's replay may stand.
   */
  TEST_F(
    ReplaySource,
    AProgramsReplayIsSavedOnlyWhenItWroteOne
  )
  {
    using std::filesystem::last_write_time;
    for (const std::string* const wrote : {static_cast<const std::string*>(nullptr), &kNothing, &kPlayed}) {
      last_write_time(LastGame(), last_write_time(LastGame()) - std::chrono::hours(1));
      {
        const moho::CProgramRecording program(LastGame());
        moho::REPLAY_SetMatchRecording(program.Get());
        if (wrote != nullptr) {
          WriteWholeFile(LastGame(), *wrote);
        }
        EXPECT_EQ(Refusal(Folder()), "The replay can be saved once you have left the game.");
      }
      EXPECT_EQ(Refusal(Folder()), wrote == &kPlayed ? "saved" : "The replay couldn't be copied.");
      EXPECT_EQ(NothingKept(), wrote != &kPlayed);
    }
    EXPECT_EQ(ReadWholeFile(Folder() + "kept.SCFAReplay"), kPlayed);
    moho::REPLAY_SetMatchRecording(moho::CProgramRecording(mDir.File("never.SCFAReplay")).Get());
    EXPECT_EQ(Refusal(Folder()), "The replay couldn't be copied.");
  }

  TEST_F(
    ReplaySource,
    OnlyAFileIsARecordingHere
  )
  {
    EXPECT_EQ(moho::REPLAY_Recording(""), nullptr);
    const auto stream = moho::REPLAY_Recording("gpgnet://127.0.0.1:15000/28297458/One.SCFAreplay");
    ASSERT_NE(stream, nullptr);
    EXPECT_EQ(stream->file, "");
    for (const char* const file : {"C:\\replays\\a.SCFAReplay", "replays/a.SCFAReplay", "a.SCFAReplay"}) {
      const auto recording = moho::REPLAY_Recording(file);
      ASSERT_NE(recording, nullptr) << file;
      const std::filesystem::path whole = moho::NativeFolder(recording->file);
      EXPECT_TRUE(whole.is_absolute()) << recording->file;
      EXPECT_EQ(whole.filename(), "a.SCFAReplay") << recording->file;
    }
  }
} // namespace
