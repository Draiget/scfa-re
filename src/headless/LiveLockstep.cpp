#include "headless/LiveLockstep.h"

// The setup holds a unique_ptr to it, destroyed in both builds (with and without FAF_HEADLESS_LIVE).
#include "moho/sim/WldSessionInfo.h"

#if FAF_HEADLESS_LIVE

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <map>
#include <mutex>
#include <print>
#include <set>
#include <sstream>
#include <string_view>
#include <thread>
#include <vector>

#include "gpg/core/utils/Logging.h"
#include "headless/ReplayLuaState.h"
#include "lua/LuaObject.h"
#include "lua/LuaTableIterator.h"
#include "moho/ai/EAiTargetType.h"
#include "moho/command/SSTICommandIssueData.h"
#include "moho/containers/BVSet.h"
#include "moho/entity/Entity.h"
#include "moho/lua/CScrLuaObjectFactory.h"
#include "moho/misc/LaunchInfoBase.h"
#include "moho/net/CClientManagerImpl.h"
#include "moho/net/Common.h"
#include "moho/net/INetConnector.h"
#include "moho/net/LaunchInfoBuilder.h"
#include "moho/net/NetConVars.h"
#include "moho/net/NetPeerTransport.h"
#include "moho/sim/ISTIDriver.h"
#include "moho/sim/SimDriver.h"
#include "moho/net/INetConnection.h"
#include "netbridge/GpgNet.h"
#include "netbridge/Socket.h"
#include "netlink/EngineLinks.h"
#include "netlink/Json.h"
#include "netlink/Link.h"
#include "netlink/Signal.h"
#include "netlink/WebRtc.h"

#include <juice/juice.h>

namespace faf::headless
{
  namespace
  {
    namespace nl = faf::netlink;
    using Clock = std::chrono::steady_clock;

    struct SHuman
    {
      std::int32_t uid = 0;
      std::string name;
    };

    // The game's datagrams to one peer go into its link (as moho/net/NetlinkPeers.cpp does it).
    struct SLinkTransport final : moho::INetPeerTransport
    {
      std::shared_ptr<nl::Link> link;

      void SendDatagram(
        const void* data,
        const std::size_t size
      ) override
      {
        link->Send(data, size);
      }

      [[nodiscard]] bool OffersGameChannel(
        faf::remote::net::ChannelKeys& keys,
        bool& keyed
      ) const override
      {
        return link->GameChannelOffer(keys, keyed);
      }
    };

    struct SPeer
    {
      std::int32_t uid = 0;
      std::string name;
      nl::EngineAddress address;
      std::shared_ptr<nl::Link> link;
      std::atomic<bool> connected{false};
      double connectedAfter = -1.0; // seconds from the start of linking
      std::uint32_t outgoing = 0;   // signal files written to it
    };

    // One entry of the order schedule: at `at` seconds of play, `count` orders at once.
    struct SScheduled
    {
      double at = 0.0;
      int count = 0;
    };

    struct SOrder
    {
      std::uint32_t seq = 0;
      double givenAt = 0.0; // seconds of play
      int givenBeat = -1;   // the beat shown when it was given
      int issueBeat = -1;   // the beat it was put in (`ISTIDriver::IssueCommand`)
      double shownAt = -1.0;
      int shownBeat = -1;
      int burst = 0; // orders given at the same moment
    };

    struct SUnit
    {
      float x = 0.0f;
      float z = 0.0f;
      bool placed = false;
    };

    // --live-gpgnet: another player as the ICE adapter names it, a local address the adapter forwards from.
    struct SAdapterPeer
    {
      std::int32_t uid = 0;
      std::string name;
      std::string endpoint; // "127.0.0.1:<port>", as the adapter sent it
      u_long addrHost = 0;
      u_short portHost = 0;
      double upAfter = -1.0; // from ready-<uid>: seconds until the adapter's link to it was up
      std::string how;       // from ready-<uid>: the adapter's selected candidate types
      moho::INetConnection* connection = nullptr;
    };

    // --live-gpgnet: the GPGNet connection to the adapter. It stays open for the whole game: the adapter closes every
    // peer when the game's GPGNet connection drops.
    struct SGpgNet
    {
      faf::netbridge::SocketHandle socket = faf::netbridge::kInvalidSocket;
      faf::netbridge::GpgDecoder decoder;
      std::mutex sendMutex;
      std::atomic<bool> readerStop{false};
      std::thread reader;
    };

    struct SLive
    {
      SLiveOptions options;
      std::vector<std::unique_ptr<SPeer>> peers;
      Clock::time_point linkStart{};
      std::atomic<bool> tickerStop{false};
      std::thread ticker;
      std::set<std::string> signalsRead;
      std::mutex signalMutex;

      int army = -1;
      std::uint32_t source = 0;
      std::vector<SScheduled> schedule;
      std::size_t nextScheduled = 0;
      std::map<std::uint32_t, SUnit> units; // this army's units, by entity id
      std::uint32_t unitCursor = 0;
      std::uint32_t nextCommand = 1;
      std::vector<SOrder> orders;
      std::size_t firstUnshown = 0;
      std::uint64_t ordersSkipped = 0; // due with no unit to order

      bool playing = false;
      Clock::time_point playStart{};
      int shownBeat = -1;
      bool done = false;
      std::FILE* beatLog = nullptr;
      std::FILE* linkLog = nullptr;
      double nextLinkLog = 0.0;

      bool adapter = false; // --live-gpgnet
      std::vector<SAdapterPeer> adapterPeers;
      SGpgNet gpgnet;
    };

    std::unique_ptr<SLive> sLive;

    [[nodiscard]] double SecondsSince(
      const Clock::time_point start
    )
    {
      return std::chrono::duration<double>(Clock::now() - start).count();
    }

    [[nodiscard]] std::expected<std::string, std::string> ReadText(
      const std::string& path
    )
    {
      std::ifstream file(path, std::ios::binary);
      if (!file) {
        return std::unexpected("cannot read " + path);
      }
      std::stringstream text;
      text << file.rdbuf();
      return text.str();
    }

    // A message for `to` from this player: written whole under a temporary name, then renamed, so a reader never
    // sees half of one.
    void WriteSignal(
      SLive& live,
      SPeer& peer,
      const std::string& json
    )
    {
      std::lock_guard lock(live.signalMutex);
      const std::string base = live.options.signalDir + "/sig-" + std::to_string(live.options.uid) + "-" +
        std::to_string(peer.uid) + "-" + std::to_string(peer.outgoing++);
      {
        std::ofstream file(base + ".tmp", std::ios::binary | std::ios::trunc);
        file << json;
      }
      std::error_code ignored;
      std::filesystem::rename(base + ".tmp", base + ".json", ignored);
    }

    void ReadSignals(
      SLive& live
    )
    {
      const std::string suffix = "-" + std::to_string(live.options.uid) + "-";
      std::error_code error;
      std::vector<std::filesystem::path> fresh;
      for (const auto& entry : std::filesystem::directory_iterator(live.options.signalDir, error)) {
        const std::string name = entry.path().filename().string();
        if (!name.starts_with("sig-") || !name.ends_with(".json")) {
          continue;
        }
        // sig-<from>-<to>-<n>.json
        const std::size_t fromEnd = name.find('-', 4);
        if (fromEnd == std::string::npos || name.compare(fromEnd, suffix.size(), suffix) != 0) {
          continue;
        }
        if (live.signalsRead.insert(name).second) {
          fresh.push_back(entry.path());
        }
      }
      // In the order they were written, per sender.
      std::sort(fresh.begin(), fresh.end(), [](const auto& a, const auto& b) {
        const std::string x = a.filename().string();
        const std::string y = b.filename().string();
        const std::size_t xn = x.rfind('-');
        const std::size_t yn = y.rfind('-');
        const std::string xs = x.substr(0, xn);
        const std::string ys = y.substr(0, yn);
        if (xs != ys) {
          return xs < ys;
        }
        return std::atoi(x.c_str() + xn + 1) < std::atoi(y.c_str() + yn + 1);
      });
      for (const auto& path : fresh) {
        const std::string name = path.filename().string();
        const std::int32_t from = std::atoi(name.c_str() + 4);
        auto text = ReadText(path.string());
        if (!text) {
          continue;
        }
        for (const auto& peer : live.peers) {
          if (peer->uid != from) {
            continue;
          }
          if (nl::IsWebRtcSignal(*text)) {
            peer->link->OnSignalText(*text);
          } else if (auto message = nl::CandidatesMessageFromJson(*text); message) {
            peer->link->OnSignal(*message);
          } else {
            gpg::Logf("LIVE: bad signal %s (%s)", name.c_str(), message.error().c_str());
          }
        }
      }
    }

    void TickerLoop(
      SLive* const live
    )
    {
      while (!live->tickerStop.load()) {
        for (const auto& peer : live->peers) {
          peer->link->Tick();
        }
        ReadSignals(*live);
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
      }
    }

    [[nodiscard]] std::expected<std::vector<SScheduled>, std::string> ReadSchedule(
      const std::string& path
    )
    {
      std::vector<SScheduled> schedule;
      if (path.empty()) {
        return schedule;
      }
      std::FILE* file = std::fopen(path.c_str(), "r");
      if (file == nullptr) {
        return std::unexpected("cannot read " + path);
      }
      char line[256];
      while (std::fgets(line, sizeof(line), file) != nullptr) {
        if (line[0] == '#' || line[0] == '\n') {
          continue;
        }
        SScheduled entry;
        if (std::sscanf(line, "%lf %d", &entry.at, &entry.count) == 2 && entry.count > 0) {
          schedule.push_back(entry);
        }
      }
      std::fclose(file);
      std::sort(schedule.begin(), schedule.end(), [](const SScheduled& a, const SScheduled& b) {
        return a.at < b.at;
      });
      return schedule;
    }

    void WriteLinkLine(
      SLive& live,
      const double now
    )
    {
      if (live.linkLog == nullptr) {
        return;
      }
      if (live.adapter) {
        // Behind an adapter this player has no links of its own: per peer, the game's own round trip through the
        // adapters (the connection's ping), and the game datagrams it has sent to the adapter, which the adapter sends
        // on with one more byte and its own UDP and IP headers.
        const std::int64_t packets = moho::gNetTraffic.packets.load(std::memory_order_relaxed);
        const std::int64_t bytes = moho::gNetTraffic.bytes.load(std::memory_order_relaxed);
        for (const SAdapterPeer& peer : live.adapterPeers) {
          const float ping = peer.connection != nullptr ? peer.connection->GetPing() : 0.0f;
          std::println(
            live.linkLog,
            "{:.3f},{},connected,adapter,adapter,0,0,0,{:.1f},0.0,0,0,0,0,{},{}",
            now,
            peer.uid,
            ping,
            packets,
            bytes
          );
        }
        std::fflush(live.linkLog);
        return;
      }
      // What every link of this player has sent, headers aside: its upload.
      const nl::WireTotals wire = nl::GetWireTotals();
      for (const auto& peer : live.peers) {
        const nl::LinkStats stats = peer->link->GetStats();
        std::println(
          live.linkLog,
          "{:.3f},{},{},{},{},{},{},{},{:.1f},{:.1f},{},{},{},{},{},{}",
          now,
          peer->uid,
          nl::LinkStateName(peer->link->GetState()),
          stats.localType,
          stats.remoteType,
          stats.dataSent,
          stats.dataReceived,
          stats.dataDropped,
          stats.lastRttMs,
          stats.laneRttMs,
          stats.attempts,
          stats.gameChannel ? 1 : 0,
          stats.laneRepeats,
          stats.laneLost,
          wire.packets,
          wire.bytes
        );
      }
      std::fflush(live.linkLog);
    }

    namespace nb = faf::netbridge;

    [[nodiscard]] bool GpgSend(
      SGpgNet& gpg,
      const std::string& command,
      std::vector<nb::GpgArg> args
    )
    {
      nb::GpgMessage message;
      message.command = command;
      message.args = std::move(args);
      const std::string bytes = nb::EncodeGpg(message);
      std::lock_guard lock(gpg.sendMutex);
      const bool sent = nb::SendAll(gpg.socket, bytes.data(), bytes.size());
      std::println("LIVE: gpgnet to adapter: {}{}", nb::DescribeGpg(message), sent ? "" : " (send failed)");
      return sent;
    }

    // The next message from the adapter, waiting until `deadline`; an error when the connection ends or the wait does.
    [[nodiscard]] std::expected<nb::GpgMessage, std::string> GpgRead(
      SGpgNet& gpg,
      const Clock::time_point deadline
    )
    {
      for (;;) {
        bool bad = false;
        if (auto message = gpg.decoder.Next(&bad); message) {
          std::println("LIVE: gpgnet from adapter: {}", nb::DescribeGpg(*message));
          return std::move(*message);
        }
        if (bad) {
          return std::unexpected("the adapter's GPGNet stream is malformed");
        }
        if (Clock::now() >= deadline) {
          return std::unexpected("no GPGNet message from the adapter in time");
        }
        const int ready = nb::WaitReadable(gpg.socket, 100);
        if (ready < 0) {
          return std::unexpected("the GPGNet connection failed");
        }
        if (ready == 0) {
          continue;
        }
        char buffer[4096];
        const auto got = recv(gpg.socket, buffer, sizeof(buffer), 0);
        if (got <= 0) {
          return std::unexpected("the adapter closed the GPGNet connection");
        }
        gpg.decoder.Feed(buffer, static_cast<std::size_t>(got));
      }
    }

    [[nodiscard]] std::expected<nb::SocketHandle, std::string> GpgConnect(
      const std::string& hostPort,
      const Clock::time_point deadline
    )
    {
      const std::size_t colon = hostPort.rfind(':');
      if (colon == std::string::npos) {
        return std::unexpected("--live-gpgnet wants host:port, not " + hostPort);
      }
      const std::string host = hostPort.substr(0, colon);
      const auto port = static_cast<std::uint16_t>(std::atoi(hostPort.c_str() + colon + 1));
      if (!nb::SocketsInit()) {
        return std::unexpected("no sockets");
      }
      // The adapter (a JVM) may still be starting: try again until the deadline, as the FAF client does.
      for (;;) {
        nb::SocketHandle socket = ::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (socket == nb::kInvalidSocket) {
          return std::unexpected("socket() failed");
        }
        nb::NoSigPipe(socket);
        const sockaddr_in address = nb::MakeAddress(host.c_str(), port);
        if (::connect(socket, reinterpret_cast<const sockaddr*>(&address), sizeof(address)) == 0) {
          const int noDelay = 1;
          setsockopt(socket, IPPROTO_TCP, TCP_NODELAY, reinterpret_cast<const char*>(&noDelay), sizeof(noDelay));
          return socket;
        }
        nb::CloseSocket(socket);
        if (Clock::now() >= deadline) {
          return std::unexpected("no GPGNet server at " + hostPort);
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
      }
    }

    [[nodiscard]] bool ParseEndpoint(
      const std::string& endpoint,
      u_long& addrHost,
      u_short& portHost
    )
    {
      const std::size_t colon = endpoint.rfind(':');
      if (colon == std::string::npos) {
        return false;
      }
      in_addr address{};
      if (inet_pton(AF_INET, endpoint.substr(0, colon).c_str(), &address) != 1) {
        return false;
      }
      addrHost = ntohl(address.s_addr);
      portHost = static_cast<u_short>(std::atoi(endpoint.c_str() + colon + 1));
      return portHost != 0;
    }

    // --live-gpgnet: the game's part of the shipped GPGNet exchange with its adapter, up to the launch. Opens the game
    // port the adapter names in CreateLobby and learns every other player's local address on the adapter; returns once
    // the FAF client's stand-in reports every adapter link up (ready-<uid>). The connection then stays open.
    [[nodiscard]] std::expected<moho::INetConnector*, std::string> AdapterSetup(
      SLive& live,
      const std::vector<SHuman>& humans
    )
    {
      const SLiveOptions& options = live.options;
      const Clock::time_point start = Clock::now();
      const Clock::time_point deadline =
        start + std::chrono::duration_cast<Clock::duration>(std::chrono::duration<double>(options.connectSeconds));
      auto socket = GpgConnect(options.gpgnet, deadline);
      if (!socket) {
        return std::unexpected(socket.error());
      }
      SGpgNet& gpg = live.gpgnet;
      gpg.socket = *socket;
      std::println("LIVE: GPGNet connected to the adapter at {}", options.gpgnet);

      // As the shipped game does when it starts with /gpgnet: Idle, and the adapter answers with CreateLobby. The game
      // sends it once its UI has loaded, well after it connected. Sent at once, it can reach the adapter (3.3.16)
      // before its accept thread has recorded the connection: the adapter's telemetry then finds no game state and
      // throws in the reading thread (TelemetryDebugger.gameStateChanged), which stops reading, and the lobby never
      // opens.
      std::this_thread::sleep_for(std::chrono::seconds(1));
      if (!GpgSend(gpg, "GameState", {nb::GpgArg::Str("Idle")})) {
        return std::unexpected("GPGNet send failed");
      }
      moho::INetConnector* connector = nullptr;
      while (connector == nullptr) {
        auto message = GpgRead(gpg, deadline);
        if (!message) {
          return std::unexpected(message.error());
        }
        if (message->command != "CreateLobby") {
          continue;
        }
        // CreateLobby <init mode> <game port> <login> <uid> <nat port> (CGpgNetInterface::CreateLobby).
        if (message->args.size() != 5 || message->args[1].kind != nb::GpgArg::Kind::Int) {
          return std::unexpected("CreateLobby has the wrong arguments: " + nb::DescribeGpg(*message));
        }
        const int port = message->args[1].number;
        connector =
          moho::NET_MakeUDPConnector(static_cast<u_short>(port), std::weak_ptr<moho::INetNATTraversalProvider>{});
        if (connector == nullptr) {
          return std::unexpected("the game port " + std::to_string(port) + " could not be opened");
        }
        std::println("LIVE: game port {} (from the adapter's CreateLobby)", port);
      }
      if (!GpgSend(gpg, "GameState", {nb::GpgArg::Str("Lobby")})) {
        return std::unexpected("GPGNet send failed");
      }

      // HostGame for the host; JoinGame (the host) and ConnectToPeer (everyone else) give each peer's address.
      for (const SHuman& human : humans) {
        SAdapterPeer peer;
        peer.uid = human.uid;
        peer.name = human.name;
        live.adapterPeers.push_back(peer);
      }
      auto known = [&live] {
        return std::all_of(live.adapterPeers.begin(), live.adapterPeers.end(), [](const SAdapterPeer& peer) {
          return peer.portHost != 0;
        });
      };
      while (!known()) {
        auto message = GpgRead(gpg, deadline);
        if (!message) {
          return std::unexpected(message.error());
        }
        if (message->command != "JoinGame" && message->command != "ConnectToPeer") {
          continue;
        }
        if (message->args.size() != 3 || message->args[2].kind != nb::GpgArg::Kind::Int) {
          return std::unexpected("unexpected arguments: " + nb::DescribeGpg(*message));
        }
        for (SAdapterPeer& peer : live.adapterPeers) {
          if (peer.uid != message->args[2].number) {
            continue;
          }
          peer.endpoint = message->args[0].text;
          if (!ParseEndpoint(peer.endpoint, peer.addrHost, peer.portHost)) {
            return std::unexpected("bad peer address " + peer.endpoint);
          }
        }
      }

      // The adapter tells the game nothing when its links come up; the lobby learns it from its own handshake. Here the
      // FAF client's stand-in, which hears onConnected from the adapter, says when every link is up.
      const std::string ready = options.signalDir + "/ready-" + std::to_string(options.uid);
      for (;;) {
        std::error_code error;
        if (std::filesystem::exists(ready, error)) {
          // One line per peer: "<uid> <seconds> <local type>-<remote type>" (adapter_client.py).
          auto text = ReadText(ready);
          if (text) {
            std::istringstream lines(*text);
            std::int32_t uid = 0;
            double seconds = 0.0;
            std::string how;
            while (lines >> uid >> seconds >> how) {
              for (SAdapterPeer& peer : live.adapterPeers) {
                if (peer.uid == uid) {
                  peer.upAfter = seconds;
                  peer.how = how;
                }
              }
            }
          }
          break;
        }
        if (Clock::now() >= deadline) {
          return std::unexpected(
            "the adapter's links were not all up after " + std::to_string(options.connectSeconds) + " s"
          );
        }
        // Keep reading: the adapter's messages must not pile up unread.
        bool bad = false;
        while (nb::WaitReadable(gpg.socket, 0) > 0) {
          char buffer[4096];
          const auto got = recv(gpg.socket, buffer, sizeof(buffer), 0);
          if (got <= 0) {
            return std::unexpected("the adapter closed the GPGNet connection");
          }
          gpg.decoder.Feed(buffer, static_cast<std::size_t>(got));
        }
        while (auto message = gpg.decoder.Next(&bad)) {
          std::println("LIVE: gpgnet from adapter: {}", nb::DescribeGpg(*message));
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
      }
      for (const SAdapterPeer& peer : live.adapterPeers) {
        std::println(
          "LIVE: link to {} up after {:.2f} s (adapter {}, {})", peer.uid, peer.upAfter, peer.endpoint, peer.how
        );
      }
      // As the lobby does when the game launches.
      (void)GpgSend(gpg, "GameState", {nb::GpgArg::Str("Launching")});

      // From here on only drain and log what the adapter sends.
      SGpgNet* const raw = &gpg;
      gpg.reader = std::thread([raw] {
        while (!raw->readerStop.load()) {
          const int ready = nb::WaitReadable(raw->socket, 200);
          if (ready < 0) {
            return;
          }
          if (ready == 0) {
            continue;
          }
          char buffer[4096];
          const auto got = recv(raw->socket, buffer, sizeof(buffer), 0);
          if (got <= 0) {
            std::println("LIVE: the adapter closed the GPGNet connection");
            return;
          }
          raw->decoder.Feed(buffer, static_cast<std::size_t>(got));
          bool bad = false;
          while (auto message = raw->decoder.Next(&bad)) {
            std::println("LIVE: gpgnet from adapter: {}", nb::DescribeGpg(*message));
          }
        }
      });
      return connector;
    }
  } // namespace

  bool LIVE_Available() noexcept
  {
    return true;
  }

  std::expected<SLiveSetup, std::string> LIVE_Setup(
    const SLiveOptions& options
  )
  {
    auto live = std::make_unique<SLive>();
    live->options = options;
    // FAF_JUICE_LOG=debug|info: libjuice's own log (stdout) at that level, to see why ICE drops a link.
    if (const char* level = std::getenv("FAF_JUICE_LOG"); level != nullptr) {
      const std::string_view name(level);
      juice_set_log_level(
        name == "debug"       ? JUICE_LOG_LEVEL_DEBUG
          : name == "verbose" ? JUICE_LOG_LEVEL_VERBOSE
                              : JUICE_LOG_LEVEL_INFO
      );
    }
    if (options.signalDir.empty()) {
      return std::unexpected("--live-match needs --live-signal-dir");
    }
    if (auto schedule = ReadSchedule(options.ordersPath); schedule) {
      live->schedule = std::move(*schedule);
    } else {
      return std::unexpected(schedule.error());
    }

    // The match, as the server reads it (src/server/ServerMain.cpp `LoadMatch`), without the server's observer seat.
    LuaPlus::LuaState* const state = ReplayLuaState();
    auto text = ReadText(options.matchPath);
    if (!text) {
      return std::unexpected(text.error());
    }
    if (!moho::SCR_LuaDoString(text->c_str(), state)) {
      return std::unexpected(options.matchPath + " doesn't run");
    }
    LuaPlus::LuaObject config = state->GetGlobal("MatchConfig");
    if (!config.IsTable()) {
      return std::unexpected(options.matchPath + " sets no MatchConfig");
    }
    const LuaPlus::LuaObject seedObject = state->GetGlobal("MatchSeed");
    const std::int32_t seed = seedObject.IsNumber() ? static_cast<std::int32_t>(seedObject.GetNumber()) : 1;

    std::vector<SHuman> humans;
    std::string ownName;
    LuaPlus::LuaObject players = config["PlayerOptions"];
    for (LuaPlus::LuaTableIterator it(&players, 1); !it.m_isDone; it.Next()) {
      LuaPlus::LuaObject player = it.GetValue();
      if (!player.IsTable() || !player["Human"].IsBoolean() || !player["Human"].GetBoolean()) {
        continue;
      }
      const LuaPlus::LuaObject owner = player["OwnerID"];
      const LuaPlus::LuaObject name = player["PlayerName"];
      SHuman human;
      human.uid = owner.IsString() ? std::atoi(owner.GetString()) : static_cast<std::int32_t>(owner.GetNumber());
      human.name = name.IsString() ? name.GetString() : std::to_string(human.uid);
      if (human.uid == options.uid) {
        ownName = human.name;
      } else {
        humans.push_back(human);
      }
    }
    if (ownName.empty()) {
      return std::unexpected("the match has no human player with OwnerID " + std::to_string(options.uid));
    }

    moho::INetConnector* connector = nullptr;
    if (!options.gpgnet.empty()) {
      // Behind an ICE adapter: no links of our own, plain UDP to the adapter's local addresses.
      live->adapter = true;
      auto made = AdapterSetup(*live, humans);
      if (!made) {
        // The adapter closes every peer when the game's GPGNet connection drops; nothing else to undo here.
        nb::CloseSocket(live->gpgnet.socket);
        return std::unexpected(made.error());
      }
      connector = *made;
      sLive = std::move(live);
    } else {
      // Links to every other player, as native mode makes them (NetlinkPeers.cpp `AddPeer`): the lower id offers.
      std::vector<nl::IceServer> iceServers;
      if (!options.iceServersPath.empty()) {
        auto iceText = ReadText(options.iceServersPath);
        if (!iceText) {
          return std::unexpected(iceText.error());
        }
        auto parsed = nl::ParseJson(*iceText);
        if (!parsed) {
          return std::unexpected(options.iceServersPath + ": " + parsed.error());
        }
        iceServers = nl::ParseIceServers(*parsed);
      }
      std::error_code ignored;
      std::filesystem::create_directories(options.signalDir, ignored);
      live->linkStart = Clock::now();
      SLive* const raw = live.get();
      for (const SHuman& human : humans) {
        auto peer = std::make_unique<SPeer>();
        peer->uid = human.uid;
        peer->name = human.name;
        peer->address = nl::EngineAddressFor(human.uid);

        nl::LinkOptions linkOptions;
        linkOptions.localId = options.uid;
        linkOptions.remoteId = human.uid;
        linkOptions.offerer = options.uid < human.uid;
        linkOptions.iceServers = iceServers;
        linkOptions.forceRelay = options.forceRelay;
        linkOptions.bindAddress = options.bindAddress;
        linkOptions.webrtc = moho::net_NativeNetWebRtc != 0;
        linkOptions.redundancy = moho::net_NativeNetRedundancy;
        linkOptions.encrypt = moho::net_NativeNetEncrypt != 0;
        linkOptions.gameChannel = moho::net_GameChannel != 0;
        linkOptions.consentFromRequests = moho::net_NativeNetConsent != 0;
        linkOptions.aliveFromData = moho::net_NativeNetAlive != 0;
        linkOptions.ufragPrefix = nl::kOurUfragPrefix;

        SPeer* const peerRaw = peer.get();
        nl::LinkCallbacks callbacks;
        callbacks.onSignal = [raw, peerRaw](const nl::CandidatesMessage& message) {
          WriteSignal(*raw, *peerRaw, nl::ToJson(message));
        };
        callbacks.onSignalText = [raw, peerRaw](const std::string& json) {
          WriteSignal(*raw, *peerRaw, json);
        };
        callbacks.onConnected = [raw, peerRaw](const bool connected) {
          if (connected && peerRaw->connectedAfter < 0.0) {
            peerRaw->connectedAfter = SecondsSince(raw->linkStart);
          }
          peerRaw->connected.store(connected);
        };
        const nl::EngineAddress address = peer->address;
        callbacks.onData = [address](const std::uint8_t* data, const std::size_t size) {
          moho::NET_DeliverFromPeerTransport(nullptr, address.addrHost, address.portHost, data, size);
        };
        const std::string prefix = "NETLINK: peer " + human.name + "(" + std::to_string(human.uid) + "): ";
        callbacks.onLog = [prefix](const std::string& line) {
          gpg::Logf("%s%s", prefix.c_str(), line.c_str());
        };
        peer->link = std::make_shared<nl::Link>(linkOptions, std::move(callbacks));
        auto transport = std::make_shared<SLinkTransport>();
        transport->link = peer->link;
        moho::NET_SetPeerTransport(nullptr, address.addrHost, address.portHost, std::move(transport));
        live->peers.push_back(std::move(peer));
      }
      for (const auto& peer : live->peers) {
        peer->link->Start();
      }
      live->ticker = std::thread(TickerLoop, raw);
      sLive = std::move(live);

      // Every link up before the game starts, as a lobby waits for every peer to be established.
      const Clock::time_point deadline = Clock::now() +
        std::chrono::duration_cast<Clock::duration>(std::chrono::duration<double>(options.connectSeconds));
      for (;;) {
        bool all = true;
        for (const auto& peer : sLive->peers) {
          all = all && peer->connected.load();
        }
        if (all) {
          break;
        }
        if (Clock::now() >= deadline) {
          std::string missing;
          for (const auto& peer : sLive->peers) {
            if (!peer->connected.load()) {
              missing += (missing.empty() ? "" : ", ") + std::to_string(peer->uid);
            }
          }
          return std::unexpected("no link to " + missing + " after " + std::to_string(options.connectSeconds) + " s");
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
      }
      for (const auto& peer : sLive->peers) {
        const nl::LinkStats stats = peer->link->GetStats();
        std::println(
          "LIVE: link to {} up after {:.2f} s ({} to {}, {} attempt(s){})",
          peer->uid,
          peer->connectedAfter,
          stats.localType,
          stats.remoteType,
          stats.attempts,
          stats.gameChannel ? ", game channel" : ""
        );
      }
    }

    // The launch, as every player of a lobby builds it from the same config: indices and sources in naming order.
    moho::CLaunchRoster roster(options.uid, fa::string(ownName.c_str()), {});
    moho::SLaunchBuild build = moho::BuildLaunchInfo(config, roster, seed, true, state);
    if (build.failure != nullptr) {
      return std::unexpected(std::string("the match can't launch: ") + build.failure);
    }
    if (connector == nullptr) {
      connector = moho::NET_MakeUDPConnector(0, std::weak_ptr<moho::INetNATTraversalProvider>{});
    }
    if (connector == nullptr) {
      return std::unexpected("the game port could not be opened");
    }
    const LuaPlus::LuaObject gameOptions = config["GameOptions"];
    const moho::SLaunchSpeed speed = moho::ReadLaunchSpeed(gameOptions);
    moho::CClientManagerImpl* const manager = moho::CLIENT_CreateClientManager(
      static_cast<std::size_t>(build.clientCount), connector, speed.speed, speed.adjustable
    );
    manager->CreateLocalClient(ownName.c_str(), build.localClientIndex, options.uid, build.localSourceId);
    for (const moho::SLaunchClient& client : roster.Remotes()) {
      if (sLive->adapter) {
        for (SAdapterPeer& entry : sLive->adapterPeers) {
          if (entry.uid == client.uid && client.clientIndex >= 0) {
            entry.connection = connector->Connect(entry.addrHost, entry.portHost);
            manager->CreateNetClient(
              client.name.c_str(), client.clientIndex, client.uid, client.commandSource, entry.connection
            );
          }
        }
        continue;
      }
      SPeer* peer = nullptr;
      for (const auto& entry : sLive->peers) {
        if (entry->uid == client.uid) {
          peer = entry.get();
        }
      }
      if (peer == nullptr || client.clientIndex < 0) {
        continue;
      }
      moho::INetConnection* const connection = connector->Connect(peer->address.addrHost, peer->address.portHost);
      manager->CreateNetClient(client.name.c_str(), client.clientIndex, client.uid, client.commandSource, connection);
    }

    SLiveSetup setup;
    for (std::size_t army = 0; army < build.launchInfo->mArmyLaunchInfo.size(); ++army) {
      if (build.launchInfo->mArmyLaunchInfo[army].mUnitSources.Contains(build.localSourceId)) {
        setup.army = static_cast<int>(army);
        break;
      }
    }
    if (setup.army < 0) {
      return std::unexpected("this player has no army in the launch");
    }
    sLive->army = setup.army;
    sLive->source = build.localSourceId;
    build.launchInfo->mCommandSources.mOriginalSource = setup.army;

    setup.sessionInfo = std::make_unique<moho::SWldSessionInfo>();
    setup.sessionInfo->mIsBeingRecorded = true;
    setup.sessionInfo->mIsReplay = false;
    setup.sessionInfo->mIsMultiplayer = true;
    setup.sessionInfo->mSourceId = build.localSourceId;
    setup.sessionInfo->mMapName = build.mapName;
    setup.sessionInfo->mLaunchInfo = std::static_pointer_cast<moho::LaunchInfoBase>(build.launchInfo);
    setup.sessionInfo->mClientManager = manager;

    if (!options.beatLogPath.empty() && (sLive->beatLog = std::fopen(options.beatLogPath.c_str(), "w")) != nullptr) {
      std::println(sLive->beatLog, "beat,shown_s");
    }
    if (!options.linkLogPath.empty() && (sLive->linkLog = std::fopen(options.linkLogPath.c_str(), "w")) != nullptr) {
      std::println(
        sLive->linkLog,
        "t_s,peer,state,local,remote,sent,received,dropped,rtt_ms,lane_rtt_ms,attempts,channel,repeats,lost,"
        "wire_packets,wire_bytes"
      );
    }
    std::println(
      "LIVE: player {} ({}), army {}, source {}, {} peer(s){}, {} scheduled order moments",
      options.uid,
      ownName,
      setup.army,
      build.localSourceId,
      sLive->adapter ? sLive->adapterPeers.size() : sLive->peers.size(),
      sLive->adapter ? " behind the ICE adapter" : "",
      sLive->schedule.size()
    );
    return setup;
  }

  void LIVE_OnFrame(
    moho::ISTIDriver& driver
  )
  {
    if (!sLive || !sLive->playing) {
      return;
    }
    SLive& live = *sLive;
    const double now = SecondsSince(live.playStart);
    if (now >= live.nextLinkLog) {
      WriteLinkLine(live, now);
      live.nextLinkLog = now + 1.0;
    }
    while (live.nextScheduled < live.schedule.size() && live.schedule[live.nextScheduled].at <= now) {
      const SScheduled& due = live.schedule[live.nextScheduled++];
      for (int i = 0; i < due.count; ++i) {
        if (live.units.empty()) {
          ++live.ordersSkipped;
          continue;
        }
        // The units in turn; each order moves one 8 world units east or west of where it was last seen, as the
        // server's test player orders its units.
        auto it = live.units.upper_bound(live.unitCursor);
        if (it == live.units.end()) {
          it = live.units.begin();
        }
        live.unitCursor = it->first;
        const SUnit& unit = it->second;
        moho::BVSet<moho::EntId, moho::EntIdUniverse> entities{};
        (void)entities.Bits().Add(it->first);
        moho::SSTICommandIssueData data(moho::EUnitCommandType::UNITCOMMAND_Move);
        data.nextCommandId = static_cast<std::int32_t>((live.source << 24u) | (live.nextCommand++ & 0x00FFFFFFu));
        data.mTarget.mType = moho::EAiTargetType::AITARGET_Ground;
        const float step = (live.orders.size() % 2u) == 0u ? 8.0f : -8.0f;
        data.mTarget.mPos = Wm3::Vec3f(unit.placed ? unit.x + step : 256.0f, 0.0f, unit.placed ? unit.z : 256.0f);
        SOrder order;
        order.seq = static_cast<std::uint32_t>(live.orders.size());
        order.givenAt = SecondsSince(live.playStart);
        order.givenBeat = live.shownBeat;
        order.issueBeat = static_cast<int>(driver.IssueCommand(entities, data, false));
        order.burst = due.count;
        live.orders.push_back(order);
      }
    }
  }

  void LIVE_OnSync(
    const moho::SSyncData& packet
  )
  {
    if (!sLive) {
      return;
    }
    SLive& live = *sLive;
    if (!live.playing) {
      live.playing = true;
      live.playStart = Clock::now();
    }
    const double now = SecondsSince(live.playStart);
    live.shownBeat = packet.mCurBeat;
    if (live.beatLog != nullptr) {
      std::println(live.beatLog, "{},{:.4f}", packet.mCurBeat, now);
    }
    for (const moho::SCreateUnitParams& unit : packet.mNewUnits) {
      const std::uint32_t id = unit.mEntityId;
      if ((id >> 28u) == 0u && static_cast<int>((id >> 20u) & 0xFFu) == live.army) {
        live.units.emplace(id, SUnit{});
      }
    }
    for (const moho::SEntityVariableUpdateEntry& update : packet.mEntityUpdates) {
      if (auto it = live.units.find(update.mEntityId); it != live.units.end()) {
        it->second.x = update.mVariableData.mCurTransform.pos_.x;
        it->second.z = update.mVariableData.mCurTransform.pos_.z;
        it->second.placed = true;
      }
    }
    for (const moho::EntId id : packet.mDeleteIds) {
      live.units.erase(static_cast<std::uint32_t>(id));
    }
    // Orders whose beat is now shown.
    for (std::size_t i = live.firstUnshown; i < live.orders.size(); ++i) {
      SOrder& order = live.orders[i];
      if (order.shownAt < 0.0 && order.issueBeat >= 0 && packet.mCurBeat >= order.issueBeat) {
        order.shownAt = now;
        order.shownBeat = packet.mCurBeat;
      }
    }
    while (live.firstUnshown < live.orders.size() && live.orders[live.firstUnshown].shownAt >= 0.0) {
      ++live.firstUnshown;
    }
    if (live.options.stopBeat > 0 && packet.mCurBeat >= live.options.stopBeat) {
      live.done = true;
    }
  }

  bool LIVE_Done() noexcept
  {
    return sLive && sLive->done;
  }

  void LIVE_Finish()
  {
    if (!sLive) {
      return;
    }
    SLive& live = *sLive;
    if (!live.options.orderLogPath.empty()) {
      if (std::FILE* file = std::fopen(live.options.orderLogPath.c_str(), "w"); file != nullptr) {
        std::println(file, "seq,given_s,given_beat,issue_beat,shown_s,shown_beat,burst");
        for (const SOrder& order : live.orders) {
          std::println(
            file,
            "{},{:.4f},{},{},{:.4f},{},{}",
            order.seq,
            order.givenAt,
            order.givenBeat,
            order.issueBeat,
            order.shownAt,
            order.shownBeat,
            order.burst
          );
        }
        std::fclose(file);
      }
    }
    std::size_t shown = 0;
    for (const SOrder& order : live.orders) {
      shown += order.shownAt >= 0.0 ? 1u : 0u;
    }
    std::println(
      "LIVE: {} orders given, {} shown, {} due with no unit; last beat shown {}",
      live.orders.size(),
      shown,
      live.ordersSkipped,
      live.shownBeat
    );
    if (live.beatLog != nullptr) {
      std::fclose(live.beatLog);
      live.beatLog = nullptr;
    }
    if (live.linkLog != nullptr) {
      WriteLinkLine(live, SecondsSince(live.playStart));
      std::fclose(live.linkLog);
      live.linkLog = nullptr;
    }
    if (live.adapter) {
      // What crossed the adapter from this player: every game datagram goes to the adapter's local ports.
      std::println(
        "LIVE: game datagrams sent to the adapter: {} ({} bytes, {} resends, {} copies, {} acks)",
        moho::gNetTraffic.packets.load(),
        moho::gNetTraffic.bytes.load(),
        moho::gNetTraffic.resends.load(),
        moho::gNetTraffic.duplicates.load(),
        moho::gNetTraffic.acks.load()
      );
      for (const SAdapterPeer& peer : live.adapterPeers) {
        std::println(
          "LIVE: peer {} through the adapter at {}: ping {:.1f} ms",
          peer.uid,
          peer.endpoint,
          peer.connection != nullptr ? peer.connection->GetPing() : 0.0f
        );
      }
      // As the shipped game says when its game ends; the adapter then stops reconnecting.
      (void)GpgSend(live.gpgnet, "GameEnded", {});
      live.gpgnet.readerStop.store(true);
      if (live.gpgnet.reader.joinable()) {
        live.gpgnet.reader.join();
      }
      for (SAdapterPeer& peer : live.adapterPeers) {
        peer.connection = nullptr; // the session owns them
      }
      nb::CloseSocket(live.gpgnet.socket);
    }
    live.tickerStop.store(true);
    if (live.ticker.joinable()) {
      live.ticker.join();
    }
    for (const auto& peer : live.peers) {
      moho::NET_SetPeerTransport(nullptr, peer->address.addrHost, peer->address.portHost, nullptr);
      peer->link->Close();
    }
  }
} // namespace faf::headless

#else // !FAF_HEADLESS_LIVE

namespace faf::headless
{
  bool LIVE_Available() noexcept
  {
    return false;
  }

  std::expected<SLiveSetup, std::string> LIVE_Setup(
    const SLiveOptions&
  )
  {
    return std::unexpected("this headless has no live lockstep mode (built without FAF_HEADLESS_LIVE)");
  }

  void LIVE_OnFrame(
    moho::ISTIDriver&
  )
  {}

  void LIVE_OnSync(
    const moho::SSyncData&
  )
  {}

  bool LIVE_Done() noexcept
  {
    return false;
  }

  void LIVE_Finish() {}
} // namespace faf::headless

#endif
