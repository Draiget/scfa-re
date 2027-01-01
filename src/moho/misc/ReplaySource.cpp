// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#include "moho/misc/ReplaySource.h"

#include <cstddef>
#include <exception>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <system_error>
#include <utility>

#include "moho/app/LauncherPaths.h"
#include "moho/misc/StartupHelpers.h"
#include "moho/misc/StringUtils.h"
#include "platform/Platform.h"
#include "scfa/core/containers/String.h"
#include "scfa/core/streams/FileStream.h"
#include "scfa/core/streams/Stream.h"
#include "scfa/core/utils/Logging.h"

namespace
{
  /**
   * The match's own sink with a word at its end. One that refuses a write is given up, and the match plays on without a
   * replay: nothing is thrown at whoever records.
   */
  class CWatchedRecording final : public scfa::Stream
  {
  public:
    CWatchedRecording(
      std::unique_ptr<scfa::Stream> sink,
      std::shared_ptr<moho::SMatchRecording> recording
    )
      : mSink(std::move(sink))
      , mRecording(std::move(recording))
    {}

    ~CWatchedRecording() override
    {
      CWatchedRecording::VirtFlush(); // the sink's own end hides a failed write
      if (mSink != nullptr) {
        mSink.reset();
        mRecording->End(moho::ERecordingState::Whole);
      }
    }

    void VirtWrite(
      const char* const data,
      const std::size_t size
    ) override
    {
      if (mSink == nullptr) {
        return;
      }
      try {
        mSink->Write(data, size);
      } catch (const std::runtime_error& error) {
        GiveUp(error);
      }
    }

    void VirtFlush() override // at every beat, by CDecoder
    {
      if (mSink == nullptr) {
        return;
      }
      try {
        mSink->VirtFlush();
      } catch (const std::runtime_error& error) {
        GiveUp(error);
      }
    }

    void VirtClose(
      const Mode mode
    ) override
    {
      if (mSink != nullptr) {
        mSink->VirtClose(mode);
      }
    }

  private:
    void GiveUp(
      const std::runtime_error& error
    )
    {
      const char* const where = mRecording->file.empty() ? "sent to the launcher" : mRecording->file.c_str();
      scfa::Warnf("This match is recorded no further, its replay (%s) refused a write: %s", where, error.what());
      mSink.reset();
      mRecording->End(moho::ERecordingState::Failed);
    }

    std::unique_ptr<scfa::Stream> mSink; ///< null once it refused a write
    std::shared_ptr<moho::SMatchRecording> mRecording;
  };

  std::shared_ptr<moho::SMatchRecording> sMatchRecording;
} // namespace

moho::SMatchRecording::SMatchRecording(
  std::string path,
  const bool byProgram
)
  : file(std::move(path))
  , program(byProgram)
{}

std::optional<std::filesystem::file_time_type> moho::SMatchRecording::WrittenAt() const
{
  std::error_code none;
  const auto at = std::filesystem::last_write_time(NativeFolder(file), none);
  return none ? std::nullopt : std::optional(at);
}

void moho::SMatchRecording::End(
  const ERecordingState how
)
{
  closedAt = WrittenAt();
  state = how;
}

std::shared_ptr<moho::SMatchRecording> moho::REPLAY_Recording(
  const std::string& target,
  const bool program
)
{
  if (target.empty()) {
    return nullptr;
  }
  fa::string scheme;
  fa::string authority;
  fa::string path;
  fa::string query;
  fa::string fragment;
  // As the recording is opened (ReplaySessionSetup.cpp): what isn't an address is a file, and so is "C:\...".
  const bool address =
    URI_Split(target.c_str(), &scheme, &authority, &path, &query, &fragment) && !scheme.empty() && scheme.size() != 2u;
  if (address) {
    return std::make_shared<SMatchRecording>(std::string(), program);
  }
  const std::filesystem::path file = NativeFolder(target);
  return std::make_shared<SMatchRecording>(
    file.is_absolute() ? target : PathToUtf8(std::filesystem::absolute(file).lexically_normal()), program
  );
}

moho::CProgramRecording::CProgramRecording(
  const std::string& target
)
  : mRecording(REPLAY_Recording(target, true))
  , mBefore(mRecording != nullptr ? mRecording->WrittenAt() : std::nullopt)
{}

moho::CProgramRecording::~CProgramRecording()
{
  if (mRecording == nullptr || mRecording->file.empty()) {
    return;
  }
  const auto now = mRecording->WrittenAt();
  std::error_code unread;
  const bool written = now.has_value() && now != mBefore &&
    std::filesystem::file_size(NativeFolder(mRecording->file), unread) != 0 && !unread;
  if (!written) {
    scfa::Logf("The simulating program recorded nothing to \"%s\"", mRecording->file.c_str());
  }
  mRecording->End(written ? ERecordingState::Whole : ERecordingState::Failed);
}

std::unique_ptr<scfa::Stream> moho::REPLAY_WatchRecording(
  std::unique_ptr<scfa::Stream> sink,
  std::shared_ptr<SMatchRecording> recording
)
{
  if (sink == nullptr || recording == nullptr) {
    return sink;
  }
  return std::make_unique<CWatchedRecording>(std::move(sink), std::move(recording));
}

void moho::REPLAY_SetMatchRecording(
  std::shared_ptr<SMatchRecording> recording
)
{
  sMatchRecording = std::move(recording);
}

void moho::CMatchStart::SetRecording(
  std::shared_ptr<SMatchRecording> recording
)
{
  mRecording = std::move(recording);
}

void moho::CMatchStart::Take()
{
  if (mRecording.has_value()) {
    REPLAY_SetMatchRecording(std::move(*mRecording));
    mRecording.reset();
  }
}

std::expected<void, std::string> moho::REPLAY_SaveMatchRecording(
  const std::string& folder,
  const std::string& name,
  const bool watching
)
{
  if (watching) {
    scfa::Logf("Save Replay: a replay plays, no match");
    return std::unexpected("The replay can be saved once you have left the game.");
  }
  if (sMatchRecording == nullptr) {
    scfa::Logf("Save Replay: the last match wasn't recorded here");
    return std::unexpected("This game has no replay on this computer.");
  }
  if (sMatchRecording->file.empty()) {
    scfa::Logf("Save Replay: the last match's recording went to a launcher's stream");
    return std::unexpected("This game's replay went to its launcher, so it can't be saved here.");
  }
  switch (sMatchRecording->state) {
  case ERecordingState::Written:
    scfa::Logf("Save Replay: \"%s\" is still being written", sMatchRecording->file.c_str());
    return std::unexpected(
      sMatchRecording->program ? "The replay can be saved once you have left the game."
                               : "The replay can be saved once the game has ended."
    );
  case ERecordingState::Failed:
    scfa::Logf("Save Replay: the match isn't whole in \"%s\"", sMatchRecording->file.c_str());
    return std::unexpected("The replay couldn't be copied.");
  case ERecordingState::Whole:
    break;
  }
  if (sMatchRecording->WrittenAt() != sMatchRecording->closedAt) { // another game of the same player ended there
    scfa::Logf("Save Replay: \"%s\" was changed after the match", sMatchRecording->file.c_str());
    return std::unexpected("The replay couldn't be copied.");
  }
  const std::string target = folder + name;
  std::error_code apart; // also set when there is no file under that name
  if (std::filesystem::equivalent(NativeFolder(sMatchRecording->file), NativeFolder(target), apart) && !apart) {
    return {}; // the match was recorded under that very name
  }
  std::string why;
  try {
    MakeFolder(folder);
    if (
      ::CopyFileW(
        scfa::STR_Utf8ToWide(sMatchRecording->file.c_str()).c_str(), scfa::STR_Utf8ToWide(target.c_str()).c_str(), FALSE
      ) != FALSE
    ) {
      return {};
    }
    why = scfa::FileStream::IOError(::GetLastError()).what();
  } catch (const std::runtime_error& error) {
    why = error.what();
  }
  scfa::Logf("Could not copy replay file: %s", why.c_str());
  return std::unexpected("The replay couldn't be copied.");
}
