// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2026 Draiget and contributors. Source-available; see LICENSE.
// Share to phone, the computer's side (src/online/PhoneShare.h): which files it gives, how it reads a request, and a
// share on 127.0.0.1 asked as the app asks it: the PIN, LocalSend's prepare-download and download, Range, the page the
// QR code opens, and the share stopping by itself.

#include <gtest/gtest.h>

#include <chrono>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <string>
#include <thread>
#include <vector>

#include "online/Json.h"
#include "online/PhoneShare.h"
#include "online/link/LinkSocket.h"

namespace
{
  namespace fs = std::filesystem;
  namespace net = scfa::online::link;
  using scfa::online::PhoneShare;
  using scfa::online::PhoneShareFile;
  using scfa::online::PhoneShareSettings;

  fs::path FreshFolder(
    const std::string& name
  )
  {
    const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
    const fs::path dir = fs::temp_directory_path() / ("scfa-phoneshare-" + name + "-" + std::to_string(stamp));
    fs::create_directories(dir);
    return dir;
  }

  void Write(
    const fs::path& file,
    const std::string& text
  )
  {
    fs::create_directories(file.parent_path());
    std::ofstream(file, std::ios::binary) << text;
  }

  std::string TestBytes(
    const std::size_t size
  )
  {
    std::string bytes(size, '\0');
    for (std::size_t i = 0; i < size; ++i) {
      bytes[i] = static_cast<char>((i * 7 + i / 251) & 0xFF);
    }
    return bytes;
  }

  std::vector<std::string> Names(
    const std::vector<PhoneShareFile>& files
  )
  {
    std::vector<std::string> names;
    for (const PhoneShareFile& file : files) {
      names.push_back(file.name);
    }
    return names;
  }

  struct Reply
  {
    int status = 0;
    std::string head;
    std::string body;

    /** A header's value; empty without it. */
    std::string Header(
      const std::string& name
    ) const
    {
      const std::size_t at = head.find("\r\n" + name + ": ");
      if (at == std::string::npos) {
        return {};
      }
      const std::size_t from = at + 4 + name.size();
      return head.substr(from, head.find("\r\n", from) - from);
    }
  };

  /** Sends `request` as it is to the share on 127.0.0.1 and reads the answer until the share closes it. */
  Reply Ask(
    const std::uint16_t port,
    const std::string& request
  )
  {
    Reply reply;
    net::SocketHandle s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (s == net::kInvalidSocket) {
      return reply;
    }
#if SCFA_PLATFORM_WINDOWS
    const DWORD wait = 5000;
#else
    const timeval wait{5, 0};
#endif
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, reinterpret_cast<const char*>(&wait), sizeof(wait));
    const sockaddr_in to = net::MakeAddress("127.0.0.1", port);
    std::string answer;
    if (
      connect(s, reinterpret_cast<const sockaddr*>(&to), sizeof(to)) == 0 &&
      net::SendAll(s, request.data(), request.size())
    ) {
      char buffer[64 * 1024];
      for (int got; (got = static_cast<int>(recv(s, buffer, sizeof(buffer), 0))) > 0;) {
        answer.append(buffer, static_cast<std::size_t>(got));
      }
    }
    net::CloseSocket(s);
    const std::size_t end = answer.find("\r\n\r\n");
    if (end == std::string::npos || !answer.starts_with("HTTP/1.1 ")) {
      return reply;
    }
    reply.status = std::stoi(answer.substr(9, 3));
    reply.head = answer.substr(0, end + 2);
    reply.body = answer.substr(end + 4);
    return reply;
  }

  Reply Get(
    const std::uint16_t port,
    const std::string& target,
    const std::string& headers = {}
  )
  {
    return Ask(port, "GET " + target + " HTTP/1.1\r\nHost: 127.0.0.1\r\n" + headers + "\r\n");
  }

  Reply Post(
    const std::uint16_t port,
    const std::string& target
  )
  {
    return Ask(port, "POST " + target + " HTTP/1.1\r\nHost: 127.0.0.1\r\nContent-Length: 0\r\n\r\n");
  }

  /** A share of two files, one of them empty, on 127.0.0.1 and a free port, with the PIN 123456. */
  class Share : public ::testing::Test
  {
  protected:
    void SetUp() override
    {
      folder = FreshFolder("server");
      Write(folder / "units.scd", content);
      Write(folder / "empty.lua", "");
      settings.files = {
        {"fa/gamedata/units.scd", folder / "units.scd", content.size()},
        {"faf/bin/init_faf.lua", folder / "empty.lua", 0},
      };
      settings.alias = "Test PC";
      settings.pin = "123456";
      settings.port = 0;
      settings.address = "127.0.0.1";
      settings.announce = false;
    }

    void TearDown() override
    {
      share.Stop();
      std::error_code ignored;
      fs::remove_all(folder, ignored);
    }

    void Start()
    {
      const auto started = share.Start(settings);
      ASSERT_TRUE(started.has_value()) << started.error();
      port = share.State().port;
      ASSERT_NE(port, 0);
    }

    /** prepare-download with the right PIN: the session for the downloads. */
    std::string Session()
    {
      const Reply reply = Post(port, "/api/localsend/v2/prepare-download?pin=123456");
      EXPECT_EQ(reply.status, 200) << reply.body;
      const auto json = scfa::online::ParseJson(reply.body);
      return json ? json->String("sessionId") : std::string();
    }

    const std::string content = TestBytes(300000);
    fs::path folder;
    PhoneShareSettings settings;
    PhoneShare share;
    std::uint16_t port = 0;
  };
} // namespace

TEST(
  PhoneShareFiles,
  TakesTheGameFoldersAndFafsPackagesByTheirNamesInTheApp
)
{
  const fs::path root = FreshFolder("files");
  const fs::path game = root / "Forged Alliance";
  const fs::path faf = root / "FAForever";
  Write(game / "GameData" / "units.scd", "units");
  Write(game / "Maps" / "SCMP_001" / "SCMP_001.scmap", "map!");
  Write(game / "movies" / "intro.sfd", "");
  Write(game / "bin" / "SupremeCommander.exe", "not taken");
  Write(game / "gamedata.txt", "a file, not the folder");
  Write(faf / "bin" / "init_faf.lua", "init");
  Write(faf / "bin" / "ForgedAlliance.exe", "not taken");
  Write(faf / "gamedata" / "lua.nx2", "lua package");
  Write(faf / "gamedata" / "units.nx2", "units package");
  Write(faf / "gamedata" / "someones_mod.nx2", "not one of the app's");
  Write(faf / "gamedata" / "textures.nx2.part", "not whole");

  const auto files = scfa::online::PhoneShareFiles(game, faf);
  ASSERT_TRUE(files.has_value()) << files.error();
  EXPECT_EQ(
    Names(*files),
    (std::vector<std::string>{
      "fa/gamedata/units.scd",
      "fa/maps/SCMP_001/SCMP_001.scmap",
      "fa/movies/intro.sfd",
      "faf/bin/init_faf.lua",
      "faf/gamedata/lua.nx2",
      "faf/gamedata/units.nx2",
    })
  );
  EXPECT_EQ((*files)[0].size, 5u);
  EXPECT_EQ((*files)[0].path, game / "GameData" / "units.scd");
  EXPECT_EQ((*files)[2].size, 0u);
  EXPECT_EQ((*files)[5].size, 13u);

  // Without FAF's folder only the game's files, and the other way round.
  const auto gameOnly = scfa::online::PhoneShareFiles(game, {});
  ASSERT_TRUE(gameOnly.has_value());
  EXPECT_EQ(gameOnly->size(), 3u);
  const auto fafOnly = scfa::online::PhoneShareFiles({}, faf);
  ASSERT_TRUE(fafOnly.has_value());
  EXPECT_EQ(fafOnly->size(), 3u);
  std::error_code ignored;
  fs::remove_all(root, ignored);
}

TEST(
  PhoneShareFiles,
  AGameFolderThatCantBeReadIsAnError
)
{
  const auto none = scfa::online::PhoneShareFiles({}, {});
  ASSERT_TRUE(none.has_value());
  EXPECT_TRUE(none->empty());

  const fs::path missing = FreshFolder("missing") / "not there";
  const auto files = scfa::online::PhoneShareFiles(missing, {});
  ASSERT_FALSE(files.has_value());
  EXPECT_NE(files.error().find("can't read"), std::string::npos) << files.error();
  // FAF's files are each looked for by name: a missing folder has none of them.
  const auto faf = scfa::online::PhoneShareFiles({}, missing);
  ASSERT_TRUE(faf.has_value());
  EXPECT_TRUE(faf->empty());
  std::error_code ignored;
  fs::remove_all(missing.parent_path(), ignored);
}

TEST(
  PhoneShareRequest,
  ReadsTheTargetTheQueryTheHostAndTheRange
)
{
  const auto request = scfa::online::ParsePhoneShareRequest(
    "GET /api/localsend/v2/download?sessionId=ab%20c%2bd&fileId=3&flag&name=Test+PC HTTP/1.1\r\n"
    "host:  198.51.100.20:53318 \r\n"
    "Range: bytes=100-\r\n"
    "User-Agent: Mozilla/5.0 (Linux; Android 10; K)\r\n"
    "\r\n"
  );
  ASSERT_TRUE(request.has_value());
  EXPECT_EQ(request->method, "GET");
  EXPECT_EQ(request->path, "/api/localsend/v2/download");
  EXPECT_EQ(request->query.at("sessionId"), "ab c+d");
  EXPECT_EQ(request->query.at("fileId"), "3");
  EXPECT_EQ(request->query.at("flag"), "");
  EXPECT_EQ(request->query.at("name"), "Test PC");
  EXPECT_EQ(request->host, "198.51.100.20");
  EXPECT_EQ(request->userAgent, "Mozilla/5.0 (Linux; Android 10; K)");
  ASSERT_TRUE(request->rangeFrom.has_value());
  EXPECT_EQ(*request->rangeFrom, 100u);

  // A % without two hex digits stays as it is.
  const auto odd = scfa::online::ParsePhoneShareRequest("GET /?pin=%zz1%2 HTTP/1.1\r\n\r\n");
  ASSERT_TRUE(odd.has_value());
  EXPECT_EQ(odd->path, "/");
  EXPECT_EQ(odd->query.at("pin"), "%zz1%2");
  EXPECT_TRUE(odd->host.empty());
  EXPECT_TRUE(odd->userAgent.empty());
  EXPECT_FALSE(odd->rangeFrom.has_value());
}

TEST(
  PhoneShareRequest,
  OnlyARangeFromAByteOnAndAnHttpRequestLineCount
)
{
  const auto range = [](const std::string& value) {
    return scfa::online::ParsePhoneShareRequest("GET / HTTP/1.1\r\nRange: " + value + "\r\n\r\n")->rangeFrom;
  };
  EXPECT_EQ(range("bytes=0-"), 0u);
  EXPECT_EQ(range("bytes=5000000000-"), 5000000000u);
  EXPECT_FALSE(range("bytes=0-99").has_value());
  EXPECT_FALSE(range("bytes=-5").has_value());
  EXPECT_FALSE(range("bytes=-").has_value());
  EXPECT_FALSE(range("items=5-").has_value());
  EXPECT_FALSE(range("bytes=1x-").has_value());
  EXPECT_FALSE(range("bytes=9999999999999999999-").has_value());

  const auto host = [](const std::string& value) {
    return scfa::online::ParsePhoneShareRequest("GET / HTTP/1.1\r\nHost:" + value + "\r\n\r\n")->host;
  };
  EXPECT_EQ(host(" pc.local"), "pc.local");
  EXPECT_EQ(host(" [::1]:53318"), "[::1]");
  EXPECT_EQ(host(" "), "");

  EXPECT_FALSE(scfa::online::ParsePhoneShareRequest("hello\r\n\r\n").has_value());
  EXPECT_FALSE(scfa::online::ParsePhoneShareRequest("GET /\r\n\r\n").has_value());
  EXPECT_FALSE(scfa::online::ParsePhoneShareRequest("GET / SPDY/3\r\n\r\n").has_value());
  EXPECT_FALSE(scfa::online::ParsePhoneShareRequest("GET index.html HTTP/1.1\r\n\r\n").has_value());
  EXPECT_FALSE(scfa::online::ParsePhoneShareRequest(" / HTTP/1.1\r\n\r\n").has_value());
}

TEST_F(
  Share,
  GivesTheFilesAndASessionOnlyForTheRightPin
)
{
  Start();
  EXPECT_EQ(Post(port, "/api/localsend/v2/prepare-download").status, 401);
  EXPECT_EQ(Post(port, "/api/localsend/v2/prepare-download?pin=").status, 401);
  EXPECT_EQ(Post(port, "/api/localsend/v2/prepare-download?pin=654321").status, 401);

  const Reply reply = Post(port, "/api/localsend/v2/prepare-download?pin=123456");
  ASSERT_EQ(reply.status, 200) << reply.body;
  EXPECT_EQ(reply.Header("Content-Type"), "application/json");
  const auto json = scfa::online::ParseJson(reply.body);
  ASSERT_TRUE(json.has_value()) << json.error();
  EXPECT_EQ(json->String("sessionId").size(), 32u);
  const auto* info = json->Get("info");
  ASSERT_NE(info, nullptr);
  EXPECT_EQ(info->String("alias"), "Test PC");
  EXPECT_EQ(info->String("version"), "2.0");
  EXPECT_TRUE(info->Bool("download"));
  const auto* files = json->Get("files");
  ASSERT_NE(files, nullptr);
  ASSERT_EQ(files->members.size(), 2u);
  const auto* first = files->Get("0");
  ASSERT_NE(first, nullptr);
  EXPECT_EQ(first->String("id"), "0");
  EXPECT_EQ(first->String("fileName"), "fa/gamedata/units.scd");
  EXPECT_EQ(first->String("size"), "300000");
  ASSERT_NE(files->Get("1"), nullptr);
  EXPECT_EQ(files->Get("1")->String("fileName"), "faf/bin/init_faf.lua");
  EXPECT_EQ(files->Get("1")->String("size"), "0");

  // A missing PIN doesn't count as a wrong one, and one wrong PIN doesn't stop it.
  const auto state = share.State();
  EXPECT_TRUE(state.running);
  EXPECT_EQ(state.phone, "127.0.0.1");
  EXPECT_EQ(state.files, 2);
  EXPECT_EQ(state.total, content.size());
}

// Another device on the network that asks without the PIN isn't the phone the launcher names.
TEST_F(
  Share,
  OnlyAPhoneWithThePinIsNamed
)
{
  Start();
  EXPECT_EQ(Get(port, "/nothing").status, 404);
  EXPECT_EQ(Get(port, "/?pin=000000").status, 200);
  EXPECT_EQ(Get(port, "/api/localsend/v2/download?sessionId=none&fileId=0").status, 403);
  EXPECT_TRUE(share.State().phone.empty()) << share.State().phone;
  // The code's page with the right PIN names it on its own.
  EXPECT_EQ(Get(port, "/?pin=123456").status, 200);
  EXPECT_EQ(share.State().phone, "127.0.0.1");
  EXPECT_FALSE(Session().empty());
}

// A device that keeps asking without the PIN doesn't hold the share open past its idle time.
TEST_F(
  Share,
  RequestsWithoutThePinDontKeepItOpen
)
{
  settings.idle = std::chrono::seconds(1);
  Start();
  const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(10);
  while (share.State().running && std::chrono::steady_clock::now() < until) {
    (void)Get(port, "/nothing");
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
  }
  const auto state = share.State();
  EXPECT_FALSE(state.running);
  EXPECT_NE(state.stopped.find("No phone asked"), std::string::npos) << state.stopped;
}

TEST_F(
  Share,
  SendsAFileWholeOrFromARangesFirstByte
)
{
  Start();
  const std::string session = Session();
  ASSERT_FALSE(session.empty());
  const std::string download = "/api/localsend/v2/download?sessionId=" + session + "&fileId=";

  const Reply whole = Get(port, download + "0");
  ASSERT_EQ(whole.status, 200);
  EXPECT_EQ(whole.Header("Content-Length"), "300000");
  EXPECT_TRUE(whole.body == content);

  const Reply rest = Get(port, download + "0", "Range: bytes=100000-\r\n");
  ASSERT_EQ(rest.status, 206);
  EXPECT_EQ(rest.Header("Content-Range"), "bytes 100000-299999/300000");
  EXPECT_EQ(rest.Header("Content-Length"), "200000");
  EXPECT_TRUE(rest.body == content.substr(100000));

  const Reply empty = Get(port, download + "1");
  ASSERT_EQ(empty.status, 200);
  EXPECT_EQ(empty.Header("Content-Length"), "0");
  EXPECT_TRUE(empty.body.empty());

  // A range from the end on holds no byte.
  const Reply past = Get(port, download + "0", "Range: bytes=300000-\r\n");
  EXPECT_EQ(past.status, 416);
  EXPECT_EQ(past.Header("Content-Range"), "bytes */300000");
  EXPECT_EQ(Get(port, download + "1", "Range: bytes=0-\r\n").status, 416);

  // units.scd went out twice, whole and its rest: it counts once.
  const auto state = share.State();
  EXPECT_EQ(state.sent, 500000u);
  EXPECT_EQ(state.filesSent, 2);
}

TEST_F(
  Share,
  RefusesADownloadWithoutASessionOrOfAFileItDoesntHave
)
{
  Start();
  const std::string session = Session();
  ASSERT_FALSE(session.empty());
  EXPECT_EQ(Get(port, "/api/localsend/v2/download?fileId=0").status, 403);
  EXPECT_EQ(Get(port, "/api/localsend/v2/download?sessionId=0123456789abcdef0123456789abcdef&fileId=0").status, 403);
  for (const char* id : {"2", "", "x", "-1", "1e3", "99999999999"}) {
    EXPECT_EQ(Get(port, "/api/localsend/v2/download?sessionId=" + session + "&fileId=" + id).status, 404) << id;
  }
  EXPECT_EQ(Post(port, "/api/localsend/v2/download?sessionId=" + session + "&fileId=0").status, 404);
  EXPECT_EQ(Get(port, "/api/localsend/v2/upload").status, 404);
  EXPECT_EQ(Ask(port, "hello\r\n\r\n").status, 400);
  // A head one byte past 8 KiB, so the share has read all of it when it answers.
  const std::string head = "GET / HTTP/1.1\r\nX: ";
  EXPECT_EQ(Ask(port, head + std::string(8 * 1024 + 1 - head.size(), 'a')).status, 431);
  EXPECT_EQ(share.State().sent, 0u);
}

TEST_F(
  Share,
  TheCodesAddressLeadsIntoTheAppOnlyWithTheRightPin
)
{
  settings.alias = "Test PC <1>";
  Start();
  const std::string android = "User-Agent: Mozilla/5.0 (Linux; Android 10; K) Chrome/133.0.6943.49 Mobile\r\n";
  const std::string link = "intent://share?host=127.0.0.1&port=" + std::to_string(port) +
    "&pin=123456&name=Test%20PC%20%3C1%3E#Intent;scheme=scfare;package=dev.draiget.scfare;"
    "S.browser_fallback_url=http%3A%2F%2F127.0.0.1%3A" +
    std::to_string(port) + "%2F%3Fpin%3D123456%26page;end";

  // A phone goes on into the app; without it, its browser opens the fallback.
  const Reply phone = Get(port, "/?pin=123456", android);
  ASSERT_EQ(phone.status, 302);
  EXPECT_EQ(phone.Header("Location"), link);
  EXPECT_TRUE(phone.body.empty());

  std::string escaped;
  for (const char c : link) {
    escaped += c == '&' ? std::string("&amp;") : std::string(1, c);
  }
  const Reply fallback = Get(port, "/?pin=123456&page", android);
  ASSERT_EQ(fallback.status, 200);
  EXPECT_NE(fallback.body.find("href=\"" + escaped + "\""), std::string::npos) << fallback.body;
  EXPECT_NE(fallback.body.find("isn't on this phone"), std::string::npos);

  // Another browser gets the page with the link.
  const Reply right = Get(port, "/?pin=123456");
  ASSERT_EQ(right.status, 200);
  EXPECT_EQ(right.Header("Content-Type"), "text/html; charset=utf-8");
  EXPECT_NE(right.body.find("href=\"" + escaped + "\""), std::string::npos) << right.body;
  EXPECT_NE(right.body.find("Test PC &lt;1&gt;"), std::string::npos);
  EXPECT_EQ(right.body.find("Test PC <1>"), std::string::npos);

  const Reply wrong = Get(port, "/?pin=000000", android);
  ASSERT_EQ(wrong.status, 200);
  EXPECT_EQ(wrong.body.find("intent://"), std::string::npos);
  EXPECT_NE(wrong.body.find("wrong"), std::string::npos);

  const Reply plain = Get(port, "/");
  ASSERT_EQ(plain.status, 200);
  EXPECT_EQ(plain.body.find("intent://"), std::string::npos);
  EXPECT_NE(plain.body.find("From computer"), std::string::npos);

  // Without a Host header the page doesn't know an address the phone reaches.
  const Reply hostless = Ask(port, "GET /?pin=123456 HTTP/1.1\r\n" + android + "\r\n");
  ASSERT_EQ(hostless.status, 200);
  EXPECT_EQ(hostless.body.find("intent://"), std::string::npos);
}

TEST_F(
  Share,
  StopsAfterFiveWrongPins
)
{
  Start();
  for (int i = 1; i < scfa::online::kPhoneShareWrongPins; ++i) {
    // The page counts too: the PIN in its address is as good as the app's.
    EXPECT_EQ(Get(port, "/?pin=11111" + std::to_string(i)).status, 200);
    EXPECT_TRUE(share.State().running) << i;
  }
  EXPECT_EQ(Post(port, "/api/localsend/v2/prepare-download?pin=999999").status, 401);
  const auto state = share.State();
  EXPECT_FALSE(state.running);
  EXPECT_NE(state.stopped.find("wrong PINs"), std::string::npos) << state.stopped;

  // Stop clears it; a new start is a new share.
  share.Stop();
  EXPECT_FALSE(share.State().running);
  EXPECT_TRUE(share.State().stopped.empty());
  Start();
  EXPECT_FALSE(Session().empty());
}

TEST_F(
  Share,
  StopsWhenNoPhoneAsksForAWhile
)
{
  settings.idle = std::chrono::seconds(1);
  Start();
  const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(10);
  while (share.State().running && std::chrono::steady_clock::now() < until) {
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
  }
  const auto state = share.State();
  EXPECT_FALSE(state.running);
  EXPECT_NE(state.stopped.find("No phone asked"), std::string::npos) << state.stopped;
}

TEST_F(
  Share,
  APortInUseIsAnError
)
{
  Start();
  PhoneShare second;
  PhoneShareSettings same = settings;
  same.port = port;
  const auto started = second.Start(same);
  ASSERT_FALSE(started.has_value());
  EXPECT_NE(started.error().find("can't be opened"), std::string::npos) << started.error();
  EXPECT_FALSE(second.State().running);
  // The first one still answers.
  EXPECT_FALSE(Session().empty());
}

TEST(
  PhoneShareAddresses,
  HasNoLoopbackOrLinkLocalAddress
)
{
  for (const std::string& address : scfa::online::PhoneShareAddresses()) {
    EXPECT_FALSE(address.starts_with("127.")) << address;
    EXPECT_FALSE(address.starts_with("169.254.")) << address;
    in_addr parsed{};
    EXPECT_EQ(inet_pton(AF_INET, address.c_str(), &parsed), 1) << address;
  }
}
