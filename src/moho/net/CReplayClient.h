// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "legacy/thread/Condition.h"
#include "legacy/thread/Thread.h"
#include "CClientBase.h"
#include "CMessage.h"

namespace scfa
{
  class Stream;
}

namespace moho
{
  class CClientManagerImpl;

  class CReplayClient : public CClientBase
  {
  public:
    /**
     * Builds a replay-backed client (`index=0`, nickname `"Replay"`) and
     * takes ownership of the replay stream pointer from `replayStream`.
     */
    CReplayClient(CClientManagerImpl* manager, BVIntSet& commandSources, scfa::Stream*& replayStream);

    /**
     * Scalar-deleting virtual teardown entry.
     */
    ~CReplayClient() override;

    /**
     * Returns constant `0.0f`.
     */
    float GetStatusMetricA() override;

    /**
     * Returns constant `0.0f`.
     */
    float GetStatusMetricB() override;

    /**
     * Handles replay-control opcodes (`0`, `51`, `52`, `53`) and forwards
     * synthesized client messages through shared `CClientBase` processing.
     */
    void Process(CMessage& msg) override;

    /**
     * Dumps replay-client state and forwards the base debug dump.
     */
    void Debug() override;

    /**
     * Drains replay stream messages into `CClientBase::Process(...)`,
     * handles replay EOF shutdown flow, and schedules/alerts replay worker.
     */
    void Start();

    /**
     * Reads past the messages of the first `beats` beats, before the session starts: the sim resuming from a keyframe
     * already has them. An advance that reaches past `beats` is queued for what is left of it.
     */
    void SkipBeats(std::int32_t beats);

  private:
    /**
     * Non-deleting teardown body used by scalar-deleting destructor path.
     */
    void DestroyNonDeleting();

  public:
    /**
     * Worker loop that polls replay stream readiness and signals manager event.
     */
    void ReplayThread();

    scfa::Stream* mReplayStream{nullptr};    // 0x0D8
    CMessage mReplayMessage;                 // 0x0E0, 8-aligned (0x0DC and 0x134 are padding)
    std::int32_t mReplayBeat{0};             // 0x138
    bool mCurrentSourceAllowed{false};       // 0x13C
    std::uint8_t mReserved13D[3]{};          // 0x13D
    fa::thread* mReplayThread{nullptr};      // 0x140
    fa::condition mReplayWorkerCondition;    // 0x144
    bool mReplayPollRequested{false};        // 0x15C
    bool mReplayThreadStopRequested{false};  // 0x15D
    std::uint8_t mReserved15E[2]{};          // 0x15E
  };

#if defined(MOHO_STRICT_LAYOUT_ASSERTS)
  SCFA_LAYOUT_ASSERT(
    offsetof(CReplayClient, mReplayStream) == 0x0D8,
    "CReplayClient::mReplayStream offset must be 0x0D8"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CReplayClient, mReplayMessage) == 0x0E0,
    "CReplayClient::mReplayMessage offset must be 0x0E0"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CReplayClient, mReplayBeat) == 0x138, "CReplayClient::mReplayBeat offset must be 0x138");
  SCFA_LAYOUT_ASSERT(
    offsetof(CReplayClient, mCurrentSourceAllowed) == 0x13C,
    "CReplayClient::mCurrentSourceAllowed offset must be 0x13C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CReplayClient, mReplayThread) == 0x140,
    "CReplayClient::mReplayThread offset must be 0x140"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CReplayClient, mReplayWorkerCondition) == 0x144,
    "CReplayClient::mReplayWorkerCondition offset must be 0x144"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CReplayClient, mReplayPollRequested) == 0x15C,
    "CReplayClient::mReplayPollRequested offset must be 0x15C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CReplayClient, mReplayThreadStopRequested) == 0x15D,
    "CReplayClient::mReplayThreadStopRequested offset must be 0x15D"
  );
  SCFA_LAYOUT_ASSERT(sizeof(CReplayClient) == 0x160, "CReplayClient size must be 0x160");
#endif
} // namespace moho
