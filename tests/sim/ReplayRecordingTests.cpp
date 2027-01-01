// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// The replay that a match records is optional: a file that refuses its first bytes is the same as none (issue #1486).

#include <cstddef>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include <gtest/gtest.h>

#include "moho/misc/LaunchInfoBase.h"
#include "moho/misc/ReplaySource.h"
#include "moho/misc/SessionStartup.h"
#include "moho/net/CRejoinFeed.h"
#include "moho/net/NetConVars.h"
#include "moho/sim/WldSessionInfo.h"
#include "scfa/core/streams/Stream.h"

namespace
{
  /**
   * The launch of a small game.
   */
  [[nodiscard]] std::unique_ptr<moho::SWldSessionInfo> MakeLaunch(
    const bool multiplayer = false
  )
  {
    auto info = std::make_unique<moho::SWldSessionInfo>();
    auto launch = std::make_shared<moho::LaunchInfoNew>();
    launch->mScenarioInfo = "{}";
    launch->mInitSeed = 7;
    info->mLaunchInfo = launch;
    info->mMapName = "/maps/test/test.scmap";
    info->mIsBeingRecorded = true;
    info->mIsReplay = false;
    info->mIsMultiplayer = multiplayer;
    info->mClientManager = nullptr;
    info->mSourceId = 255u;
    return info;
  }

  /**
   * Takes `room` bytes, and then refuses, as a file on a full disk does.
   */
  class CSmallDisk final : public scfa::Stream
  {
  public:
    CSmallDisk(
      std::shared_ptr<std::string> taken,
      const std::size_t room
    )
      : mTaken(std::move(taken))
      , mRoom(room)
    {}

    void VirtWrite(
      const char* const data,
      const std::size_t size
    ) override
    {
      if (mTaken->size() + size > mRoom) {
        throw std::runtime_error("There is not enough space on the disk.");
      }
      mTaken->append(data, size);
    }

  private:
    std::shared_ptr<std::string> mTaken;
    std::size_t mRoom;
  };

  constexpr std::size_t kMuchRoom = 1u << 20;
  constexpr std::size_t kLittleRoom = 20u;

  class RecordedReplay : public ::testing::Test
  {
  protected:
    void SetUp() override
    {
      moho::net_RejoinAccept = 0;
      moho::net_SessionSave = 0;
      moho::REPLAY_SetMatchRecording(nullptr);
    }

    void TearDown() override
    {
      moho::net_RejoinAccept = mRejoin;
      moho::net_SessionSave = mSave;
      std::vector<char> bytes;
      int beats = 0;
      (void)moho::REJOIN_TakeReceivedRecording(bytes, beats);
    }

    [[nodiscard]] std::unique_ptr<scfa::Stream> Begin(
      const moho::SWldSessionInfo& match,
      const std::size_t room
    )
    {
      mTaken->clear();
      mRecording = moho::REPLAY_Recording("C:/replays/new.SCFAReplay");
      return moho::VCR_BeginReplay(std::make_unique<CSmallDisk>(mTaken, room), mRecording, match, mStart);
    }

    [[nodiscard]] static std::string Header(
      const moho::SWldSessionInfo& match
    )
    {
      const auto bytes = std::make_shared<std::string>();
      CSmallDisk stream(bytes, kMuchRoom);
      moho::VCR_WriteReplayHeader(stream, match);
      return *bytes;
    }

    /**
     * The copy in memory, for saves and players who come back.
     */
    [[nodiscard]] static std::string InMemory(
      int* const beatsOut = nullptr
    )
    {
      std::vector<char> bytes;
      int beats = 0;
      if (!moho::REJOIN_CopyRecording(bytes, beats)) {
        return "none";
      }
      if (beatsOut != nullptr) {
        *beatsOut = beats;
      }
      return std::string(bytes.begin(), bytes.end());
    }

    [[nodiscard]] static std::string SaveReplaySays()
    {
      const auto saved = moho::REPLAY_SaveMatchRecording("C:/replays/", "kept.SCFAReplay");
      return saved ? "saved" : saved.error();
    }

    const int mRejoin = moho::net_RejoinAccept;
    const int mSave = moho::net_SessionSave;
    std::shared_ptr<std::string> mTaken = std::make_shared<std::string>();
    std::shared_ptr<moho::SMatchRecording> mRecording;
    moho::CMatchStart mStart;
  };

  TEST_F(
    RecordedReplay,
    AFileThatTakesItHasTheHeader
  )
  {
    const auto match = MakeLaunch();
    const auto replay = Begin(*match, kMuchRoom);
    ASSERT_NE(replay, nullptr);
    EXPECT_EQ(*mTaken, Header(*match));
    mStart.Take();
    EXPECT_EQ(SaveReplaySays(), "The replay can be saved once the game has ended.");
  }

  TEST_F(
    RecordedReplay,
    AMatchStartsWithoutAFileThatRefusesTheHeader
  )
  {
    const auto before = moho::REPLAY_Recording("C:/replays/before.SCFAReplay");
    moho::REPLAY_SetMatchRecording(before);
    const auto match = MakeLaunch();
    EXPECT_EQ(Begin(*match, kLittleRoom), nullptr); // as when it can't be opened
    EXPECT_EQ(mRecording->state, moho::ERecordingState::Failed);
    mStart.Take(); // the cut off file is no match's replay: the one before is still the last
    EXPECT_EQ(SaveReplaySays(), "The replay can be saved once the game has ended.");
    EXPECT_EQ(before->state, moho::ERecordingState::Written);
  }

  TEST_F(
    RecordedReplay,
    AMatchThatTakesPlayersBackKeepsItInMemory
  )
  {
    moho::net_RejoinAccept = 1;
    const auto match = MakeLaunch(true);
    const auto replay = Begin(*match, kLittleRoom);
    ASSERT_NE(replay, nullptr);
    EXPECT_EQ(InMemory(), Header(*match));
    replay->Write("more", 4u);
    replay->VirtFlush();
    EXPECT_EQ(InMemory(), Header(*match) + "more");
    EXPECT_LE(mTaken->size(), kLittleRoom);
    mStart.Take();
    EXPECT_EQ(SaveReplaySays(), "This game has no replay on this computer.");
  }

  /**
   * Its saves take the replay so far from the same copy.
   */
  TEST_F(
    RecordedReplay,
    AMatchThatCanBeSavedKeepsItInMemory
  )
  {
    moho::net_SessionSave = 1;
    const auto match = MakeLaunch(true);
    ASSERT_NE(Begin(*match, kLittleRoom), nullptr);
    const auto replay = Begin(*match, kLittleRoom);
    EXPECT_EQ(InMemory(), Header(*match));
    EXPECT_EQ(Begin(*MakeLaunch(), kLittleRoom), nullptr); // a game alone is saved another way
    const auto unopened = moho::VCR_BeginReplay(nullptr, nullptr, *match, mStart);
    ASSERT_NE(unopened, nullptr);
    EXPECT_EQ(InMemory(), Header(*match));
  }

  /**
   * A match that goes on from a save starts its replay with the one so far.
   */
  TEST_F(
    RecordedReplay,
    TheReplaySoFarIsRefusedTheSameWay
  )
  {
    const std::string soFar(5000u, 'r');
    const auto match = MakeLaunch(true);
    for (const int rejoin : {0, 1}) {
      for (const std::size_t room : {kLittleRoom, kMuchRoom}) {
        moho::net_RejoinAccept = rejoin;
        moho::REJOIN_KeepReceivedRecording({soFar.begin(), soFar.end()}, 120);
        const auto replay = Begin(*match, room);
        EXPECT_EQ(replay != nullptr, rejoin != 0 || room == kMuchRoom) << rejoin << " " << room;
        EXPECT_EQ(*mTaken, room == kMuchRoom ? soFar : std::string()) << rejoin << " " << room;
        int beats = 0;
        EXPECT_EQ(InMemory(&beats), replay != nullptr ? soFar : std::string("none")) << rejoin << " " << room;
        EXPECT_EQ(beats, replay != nullptr ? 120 : 0) << rejoin << " " << room;
      }
    }
  }
} // namespace
