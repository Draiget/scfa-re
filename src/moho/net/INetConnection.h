// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "IMessageReceiver.h"
#include "legacy/containers/String.h"

namespace moho
{
  struct CMessage;

  struct NetDataSpan
  {
    uint8_t* start{nullptr};
    uint8_t* end{nullptr};

    /**
     * Stores a caller-provided byte span [start, end).
     */
    NetDataSpan(uint8_t* begin, uint8_t* finish) noexcept;

    /**
     * Creates a span over a message's whole wire buffer (header + payload).
     */
    explicit NetDataSpan(const CMessage& message) noexcept;

    /**
     * Returns byte length of [start, end).
     */
    [[nodiscard]]
    size_t size() const noexcept;

    /**
     * Returns span start pointer.
     */
    [[nodiscard]]
    uint8_t* data() const noexcept;
  };

  class INetConnection : public CMessageDispatcher
  {
  public:
    virtual u_long GetAddr() = 0;

    virtual u_short GetPort() = 0;

    virtual float GetPing() = 0;

    virtual float GetTime() = 0;

    virtual void Write(NetDataSpan* data) = 0;

    virtual void Close() = 0;

    virtual fa::string ToString() = 0;

    virtual void ScheduleDestroy() = 0;

    /**
     * Queues one whole message (3-byte header + payload) through Write(NetDataSpan*).
     */
    void Write(const CMessage& message);
  };
  // The vtable and `CMessageDispatcher` (+0x04, 0x408). A derived connection's
  // own `scfa::DListItem` then starts at +0x410, not +0x40C: its empty
  // `noncopyable` base may not share an address with the one inside
  // `CMessageDispatcher::mLinkages`.
  SCFA_LAYOUT_ASSERT(sizeof(INetConnection) == 0x40C, "INetConnection size must be 0x40C");
} // namespace moho
