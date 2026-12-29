// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

/**
 * Added in our engine implementation (issue #560): the parts of the Steam client's interfaces that online::SteamLink
 * calls, laid out as Valve's public headers declare them (ValveSoftware/source-sdk-2013, src/public/steam:
 * isteamclient.h for "SteamClient020", isteamapps.h for "STEAMAPPS_INTERFACE_VERSION008"; CallbackMsg_t from the
 * Steamworks SDK's steam_api_internal.h; the networking from ValveSoftware/GameNetworkingSockets, include/steam:
 * isteamnetworkingsockets.h, isteamnetworkingutils.h, steamnetworkingtypes.h). Only the order of the virtual functions
 * matters: each is a slot in the table the Steam client fills, so every function before the last one called is
 * declared, with Valve's signature. The steamclient library's exports are plain C (CreateInterface, Steam_BGetCallback,
 * Steam_FreeLastCallback), cdecl on 32-bit Windows.
 *
 * Shared with the stand-in steamclient of the tests (tests/online/FakeSteamClient.cpp).
 */

#include "platform/PlatformDefines.h"

#include <cstdint>

#if SCFA_PLATFORM_WINDOWS
#define SCFA_STEAM_CALL __cdecl
#else
#define SCFA_STEAM_CALL
#endif

namespace scfa::online::steamapi
{
  using HSteamPipe = std::int32_t;
  using HSteamUser = std::int32_t;
  using AppId = std::uint32_t;

  inline constexpr const char* kClientVersion = "SteamClient020";
  inline constexpr const char* kAppsVersion = "STEAMAPPS_INTERFACE_VERSION008";

  /** k_iSteamFriendsCallbacks + 31: the overlay opened or closed; its first byte is m_bActive. */
  inline constexpr int kGameOverlayActivated = 331;
  /** k_iSteamUtilsCallbacks + 4: Steam is closing. */
  inline constexpr int kSteamShutdown = 704;

  // Valve packs its callback structures to 8 on Windows and to 4 elsewhere (steamclientpublic.h,
  // VALVE_CALLBACK_PACK_LARGE / _SMALL).
#if SCFA_PLATFORM_WINDOWS
#pragma pack(push, 8)
#else
#pragma pack(push, 4)
#endif
  struct CallbackMsg
  {
    HSteamUser user;
    int callback;
    std::uint8_t* param;
    int paramSize;
  };
#pragma pack(pop)

  /** ISteamClient, "SteamClient020": slots 0 to 23. */
  class [[clang::lto_visibility_public]] ISteamClient
  {
  public:
    virtual HSteamPipe CreateSteamPipe() = 0;
    virtual bool BReleaseSteamPipe(HSteamPipe pipe) = 0;
    virtual HSteamUser ConnectToGlobalUser(HSteamPipe pipe) = 0;
    virtual HSteamUser CreateLocalUser(HSteamPipe* pipe, int accountType) = 0;
    virtual void ReleaseUser(HSteamPipe pipe, HSteamUser user) = 0;
    virtual void* GetISteamUser(HSteamUser user, HSteamPipe pipe, const char* version) = 0;
    virtual void* GetISteamGameServer(HSteamUser user, HSteamPipe pipe, const char* version) = 0;
    virtual void SetLocalIPBinding(const void* address, std::uint16_t port) = 0;
    virtual void* GetISteamFriends(HSteamUser user, HSteamPipe pipe, const char* version) = 0;
    virtual void* GetISteamUtils(HSteamPipe pipe, const char* version) = 0;
    virtual void* GetISteamMatchmaking(HSteamUser user, HSteamPipe pipe, const char* version) = 0;
    virtual void* GetISteamMatchmakingServers(HSteamUser user, HSteamPipe pipe, const char* version) = 0;
    virtual void* GetISteamGenericInterface(HSteamUser user, HSteamPipe pipe, const char* version) = 0;
    virtual void* GetISteamUserStats(HSteamUser user, HSteamPipe pipe, const char* version) = 0;
    virtual void* GetISteamGameServerStats(HSteamUser user, HSteamPipe pipe, const char* version) = 0;
    virtual void* GetISteamApps(HSteamUser user, HSteamPipe pipe, const char* version) = 0;
    virtual void* GetISteamNetworking(HSteamUser user, HSteamPipe pipe, const char* version) = 0;
    virtual void* GetISteamRemoteStorage(HSteamUser user, HSteamPipe pipe, const char* version) = 0;
    virtual void* GetISteamScreenshots(HSteamUser user, HSteamPipe pipe, const char* version) = 0;
    virtual void* GetISteamGameSearch(HSteamUser user, HSteamPipe pipe, const char* version) = 0;
    virtual void RunFrame() = 0;
    virtual std::uint32_t GetIPCCallCount() = 0;
    virtual void SetWarningMessageHook(void* hook) = 0;
    virtual bool BShutdownIfAllPipesClosed() = 0;

  protected:
    ~ISteamClient() = default;
  };

  /** ISteamApps, "STEAMAPPS_INTERFACE_VERSION008": slots 0 to 6. */
  class [[clang::lto_visibility_public]] ISteamApps
  {
  public:
    virtual bool BIsSubscribed() = 0;
    virtual bool BIsLowViolence() = 0;
    virtual bool BIsCybercafe() = 0;
    virtual bool BIsVACBanned() = 0;
    virtual const char* GetCurrentGameLanguage() = 0;
    virtual const char* GetAvailableGameLanguages() = 0;
    virtual bool BIsSubscribedApp(AppId app) = 0;

  protected:
    ~ISteamApps() = default;
  };

  inline constexpr const char* kNetworkingSocketsVersion = "SteamNetworkingSockets012";
  inline constexpr const char* kNetworkingUtilsVersion = "SteamNetworkingUtils004";

  using HSteamListenSocket = std::uint32_t;
  using HSteamNetConnection = std::uint32_t;
  using HSteamNetPollGroup = std::uint32_t;

  /** ESteamNetworkingAvailability: below 0 a problem, 100 ready, between them on the way. */
  inline constexpr int kAvailabilityNeverTried = 1;
  inline constexpr int kAvailabilityCurrent = 100;

  /** ESteamNetworkingConnectionState. */
  inline constexpr int kConnectionConnecting = 1;
  inline constexpr int kConnectionFindingRoute = 2;
  inline constexpr int kConnectionConnected = 3;

  /** SteamNetConnectionInfo_t::m_nFlags: the packets go through Valve's relays. */
  inline constexpr int kConnectionRelayed = 16;

  /** k_nSteamNetworkingSend_*. */
  inline constexpr int kSendUnreliableNoNagle = 1;
  inline constexpr int kSendReliableNoNagle = 9;

  /** ESteamNetworkingConfigValue, those set here, and k_ESteamNetworkingConfig_Int32. */
  inline constexpr int kConfigTimeoutInitial = 24;
  inline constexpr int kConfigTimeoutConnected = 25;
  inline constexpr int kConfigSymmetricConnect = 37;
  inline constexpr int kConfigIceEnable = 104; ///< Int32; 0: no way but Valve's relays, and no address to the peer
  inline constexpr int kConfigInt32 = 1;

#pragma pack(push, 1)
  /** SteamNetworkingIdentity: who a peer is. */
  struct NetIdentity
  {
    static constexpr int kSteamId = 16;

    int type;
    int size;
    std::uint64_t steamId;
    std::uint8_t rest[120];
  };
#pragma pack(pop)
  static_assert(sizeof(NetIdentity) == 136);

#if SCFA_PLATFORM_WINDOWS
#pragma pack(push, 8)
#else
#pragma pack(push, 4)
#endif
  /** SteamNetConnectionInfo_t. */
  struct NetConnectionInfo
  {
    NetIdentity remote;
    std::int64_t userData;
    HSteamListenSocket listenSocket;
    std::uint8_t remoteAddress[18];
    std::uint16_t pad;
    std::uint32_t remoteDataCentre;
    std::uint32_t relayDataCentre;
    int state;
    int endReason;
    char endText[128];
    char description[128];
    int flags;
    std::uint32_t reserved[63];
  };
  static_assert(sizeof(NetConnectionInfo) == 696);

  /** SteamNetConnectionRealTimeStatus_t. */
  struct NetConnectionStatus
  {
    int state;
    int ping; ///< ms
    float qualityLocal;
    float qualityRemote;
    std::uint8_t rest[104];
  };
  static_assert(sizeof(NetConnectionStatus) == 120);

  /** SteamNetworkingMessage_t: Steam's memory, given back with release(message). */
  struct NetMessage
  {
    void* data;
    int size;
    HSteamNetConnection connection;
    NetIdentity peer;
    std::int64_t connectionUserData;
    std::int64_t received;
    std::int64_t number;
    void (*freeData)(NetMessage* message);
    void (*release)(NetMessage* message);
    int channel;
    int flags;
    std::int64_t userData;
    std::uint16_t lane;
    std::uint16_t pad;
  };
#if SCFA_PLATFORM_WINDOWS
  static_assert(sizeof(NetMessage) == (sizeof(void*) == 8 ? 216 : 208));
#endif

  /** SteamNetworkingConfigValue_t. */
  struct NetConfigValue
  {
    int value;
    int type;
    union
    {
      std::int32_t int32;
      std::int64_t int64;
    };
  };
  static_assert(sizeof(NetConfigValue) == 16);
#pragma pack(pop)

  /** ISteamNetworkingSockets, "SteamNetworkingSockets012": slots 0 to 23. */
  class [[clang::lto_visibility_public]] ISteamNetworkingSockets
  {
  public:
    virtual HSteamListenSocket CreateListenSocketIP(const void* address, int count, const NetConfigValue* options) = 0;
    virtual HSteamNetConnection ConnectByIPAddress(const void* address, int count, const NetConfigValue* options) = 0;
    virtual HSteamListenSocket CreateListenSocketP2P(int port, int count, const NetConfigValue* options) = 0;
    virtual HSteamNetConnection
    ConnectP2P(const NetIdentity& remote, int remotePort, int count, const NetConfigValue* options) = 0;
    virtual int AcceptConnection(HSteamNetConnection connection) = 0;
    virtual bool CloseConnection(HSteamNetConnection connection, int reason, const char* text, bool linger) = 0;
    virtual bool CloseListenSocket(HSteamListenSocket socket) = 0;
    virtual bool SetConnectionUserData(HSteamNetConnection connection, std::int64_t data) = 0;
    virtual std::int64_t GetConnectionUserData(HSteamNetConnection connection) = 0;
    virtual void SetConnectionName(HSteamNetConnection connection, const char* name) = 0;
    virtual bool GetConnectionName(HSteamNetConnection connection, char* name, int size) = 0;
    virtual int SendMessageToConnection(
      HSteamNetConnection connection,
      const void* data,
      std::uint32_t size,
      int flags,
      std::int64_t* number
    ) = 0;
    virtual void SendMessages(int count, NetMessage** messages, std::int64_t* results, bool deleteFailed) = 0;
    virtual int FlushMessagesOnConnection(HSteamNetConnection connection) = 0;
    virtual int ReceiveMessagesOnConnection(HSteamNetConnection connection, NetMessage** messages, int count) = 0;
    virtual bool GetConnectionInfo(HSteamNetConnection connection, NetConnectionInfo* info) = 0;
    virtual int GetConnectionRealTimeStatus(
      HSteamNetConnection connection,
      NetConnectionStatus* status,
      int lanes,
      void* laneStatus
    ) = 0;
    virtual int GetDetailedConnectionStatus(HSteamNetConnection connection, char* text, int size) = 0;
    virtual bool GetListenSocketAddress(HSteamListenSocket socket, void* address) = 0;
    virtual bool CreateSocketPair(
      HSteamNetConnection* first,
      HSteamNetConnection* second,
      bool network,
      const NetIdentity* firstIdentity,
      const NetIdentity* secondIdentity
    ) = 0;
    virtual int ConfigureConnectionLanes(
      HSteamNetConnection connection,
      int count,
      const int* priorities,
      const std::uint16_t* weights
    ) = 0;
    virtual bool GetIdentity(NetIdentity* identity) = 0;
    virtual int InitAuthentication() = 0;
    virtual int GetAuthenticationStatus(void* details) = 0;

  protected:
    ~ISteamNetworkingSockets() = default;
  };

  /** ISteamNetworkingUtils, "SteamNetworkingUtils004": slots 0 to 7. */
  class [[clang::lto_visibility_public]] ISteamNetworkingUtils
  {
  public:
    virtual NetMessage* AllocateMessage(int size) = 0;
    virtual int GetRelayNetworkStatus(void* details) = 0;
    virtual float GetLocalPingLocation(void* location) = 0;
    virtual int EstimatePingTimeBetweenTwoLocations(const void* first, const void* second) = 0;
    virtual int EstimatePingTimeFromLocalHost(const void* location) = 0;
    virtual void ConvertPingLocationToString(const void* location, char* text, int size) = 0;
    virtual bool ParsePingLocationString(const char* text, void* location) = 0;
    virtual bool CheckPingDataUpToDate(float maxAgeSeconds) = 0; ///< a very large age only starts the relay network

  protected:
    ~ISteamNetworkingUtils() = default;
  };

  using CreateInterfaceFn = void*(SCFA_STEAM_CALL*)(const char* version, int* returnCode);
  using GetCallbackFn = bool(SCFA_STEAM_CALL*)(HSteamPipe pipe, CallbackMsg* message, std::int32_t* ignored);
  using FreeLastCallbackFn = bool(SCFA_STEAM_CALL*)(HSteamPipe pipe);
} // namespace scfa::online::steamapi
