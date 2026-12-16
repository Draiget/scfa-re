// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstdint>

#include "CMessage.h"
#include "scfa/core/streams/PipeStream.h"
#include "scfa/core/time/Timer.h"
#include "INetConnection.h"
#include "scfa/core/containers/DList.h"
#include "NetConstants.h"
#include "NetTransportEnums.h"
#include "platform/Net.h"
#include "platform/Platform.h"

namespace moho
{
  class CNetTCPConnector;

  /**
   * `noncopyable` base at the same offset -- the connector's ring node.
   */
  class CNetTCPConnection : public INetConnection, public scfa::DListItem<CNetTCPConnection>
  {
  public:
    /**
     * Returns remote IPv4 address in host byte order.
     */
    u_long GetAddr() override;

    /**
     * Returns remote TCP port in host byte order.
     */
    u_short GetPort() override;

    /**
     * Returns current TCP connection state enum lane.
     */
    [[nodiscard]] ENetConnectionState GetState() const noexcept;

    /**
     * Attaches an accepted socket and transitions state to establishing.
     */
    void AdoptSocketAndSetEstablishing(platform::net::Socket socket) noexcept;

    /**
     * Returns fixed placeholder ping value used by legacy TCP path.
     */
    float GetPing() override;

    /**
     * Returns elapsed time in milliseconds since last timer reset.
     */
    float GetTime() override;

    /**
     * Queues span bytes into outbound pipe stream.
     */
    void Write(NetDataSpan* data) override;

    /**
     * Closes outbound direction for this connection.
     */
    void Close() override;

    /**
     * Returns "host:port" textual identity for logs/debug.
     */
    fa::string ToString() override;

    /**
     * Marks connection for deferred destroy.
     */
    void ScheduleDestroy() override;

    /**
     * Initializes TCP connection object and links it into connector list.
     */
    CNetTCPConnection(
      CNetTCPConnector* connector,
      platform::net::Socket socket,
      u_long address,
      u_short port,
      ENetConnectionState state
    );

    /**
     * Closes socket/streams and unlinks from connector intrusive list.
     */
    ~CNetTCPConnection();

    /**
     * Polls socket input/connect state and dispatches buffered messages.
     */
    void Pull();

    /**
     * Flushes outbound stream bytes to socket and handles send-side shutdown.
     */
    void Push();

  public:
    CNetTCPConnector* mConnector{nullptr};                        // +0x418
    platform::net::Socket mSocket{platform::net::kInvalidSocket}; // +0x41C
    u_long mAddr{0};                                              // +0x420
    u_short mPort{0};                                             // +0x424
    std::uint16_t mPad0x426{0};                                   // +0x426
    ENetConnectionState mState{kNetStatePending};                 // +0x428
    std::uint32_t mPad0x42C{0};                                   // +0x42C
    scfa::time::Timer mTimer;                                     // +0x430
    scfa::PipeStream mInputStream;                                // +0x438
    scfa::PipeStream mOutputStream;                               // +0x480
    char mSendBuffer[kNetIoBufferSize]{};                         // +0x4C8
    std::uint32_t mSendBufferSize{0};                             // +0xCC8
    std::uint8_t mHasShutdownOutput{0};                           // +0xCCC
    std::uint8_t mPad0xCCD[3]{};                                  // +0xCCD
    CMessage mDatagram;                                           // +0xCD0 (+0xD24 is its tail padding)
    std::uint8_t mPushFailed{0};                                  // +0xD28
    std::uint8_t mPullFailed{0};                                  // +0xD29
    std::uint8_t mScheduleDestroy{0};                             // +0xD2A
    // Set once the locally injected LOBMSG_ConnMade has been dispatched; the
    // binary leaves +0xD2B unwritten.
    std::uint8_t mDispatchedConnMade{0}; // +0xD2B
    std::uint8_t mPad0xD2C[4]{};         // +0xD2C
  };
  SCFA_LAYOUT_ASSERT(sizeof(CNetTCPConnection) == 0xD30, "CNetTCPConnection size must be 0xD30");
} // namespace moho
