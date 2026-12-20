// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2026 Draiget and contributors. Source-available; see LICENSE.
// Added in our engine implementation: Share to phone, the launcher's side of src/online/PhoneShare.h, for its Options
// tab (data/scfa/modules/lua/ui/launcher/phonepage.lua; docs/PHONE_SHARE.md). The share gives Forged Alliance's
// folder that FAF's fa_path.lua names and FAF's game files from the data folder the game runs on, so the Android app
// is set up from this computer. Not in the Android build: there the phone is the share's other side.

#include "platform/PlatformDefines.h"

#if !SCFA_PLATFORM_ANDROID // the phone is the share's other side: the app takes the files (PcShare.java)

#include <algorithm>
#include <atomic>
#include <cctype>
#include <cstdint>
#include <expected>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <mutex>
#include <string>
#include <system_error>
#include <thread>
#include <utility>
#include <vector>

#include "scfa/core/utils/Logging.h"
#include "lua/LuaObject.h"
#include "moho/app/LauncherPaths.h"
#include "moho/app/OnlineLauncher.h"
#include "moho/lua/CScrLuaBinder.h"
#include "moho/lua/CScrLuaInitForm.h"
#include "online/Json.h"
#include "online/PhoneShare.h"
#include "online/QrCode.h"
#include "online/link/LinkSocket.h"
#include "platform/Http.h"
#include "platform/Process.h"
#include "scfa/core/containers/String.h"
#include "update/FafGameFiles.h"
#include "update/ResumableDownload.h"
#include "update/UpdateRules.h"
#include "update/Utf8Path.h"

namespace
{
  /** The one share; Lua calls it on the game's thread only, and its own threads end in Stop (or at exit). */
  scfa::online::PhoneShare gShare;
  bool gApkOnly = false;

  std::string ToLowerAscii(
    std::string text
  )
  {
    std::ranges::transform(text, text.begin(), [](const unsigned char c) {
      return static_cast<char>(std::tolower(c));
    });
    return text;
  }

  std::filesystem::path ExeFolder()
  {
    const auto program = platform::process::CurrentProgram();
    return program ? moho::PathFromUtf8(*program).parent_path() : std::filesystem::path();
  }

  std::filesystem::path ApkCacheFolder()
  {
    return moho::ONLINE_DataFolder() / "phone-apk";
  }

  bool IsRegularNonEmpty(
    const std::filesystem::path& path
  )
  {
    std::error_code error;
    return !path.empty() && std::filesystem::is_regular_file(path, error) && !error &&
      std::filesystem::file_size(path, error) > 0 && !error;
  }

  std::filesystem::path FindLocalApk()
  {
    const std::filesystem::path exeDir = ExeFolder();
    const std::vector<std::filesystem::path> candidates = {
      exeDir / "scfa-re.apk",
      exeDir / "app-release.apk",
      exeDir / "app-debug.apk",
      std::filesystem::current_path() / "android" / "app" / "build" / "outputs" / "apk" / "release" / "app-release.apk",
      std::filesystem::current_path() / "android" / "app" / "build" / "outputs" / "apk" / "debug" / "app-debug.apk",
    };
    for (const auto& candidate : candidates) {
      if (IsRegularNonEmpty(candidate)) {
        return candidate;
      }
    }
    return {};
  }

  std::pair<std::string, std::filesystem::path> FindCachedApk()
  {
    const std::filesystem::path cache = ApkCacheFolder();
    std::string tag;
    std::ifstream in(cache / "tag.txt", std::ios::binary);
    std::getline(in, tag);
    while (!tag.empty() && (tag.back() == '\r' || tag.back() == '\n')) {
      tag.pop_back();
    }
    std::error_code error;
    std::filesystem::path best;
    for (const auto& entry : std::filesystem::directory_iterator(cache, error)) {
      if (!error && entry.is_regular_file() && ToLowerAscii(moho::PathToUtf8(entry.path().extension())) == ".apk" &&
          IsRegularNonEmpty(entry.path())) {
        best = entry.path();
        break;
      }
    }
    return {tag, best};
  }

  struct ApkAsset
  {
    std::string tag;
    std::string name;
    std::string url;
    std::string manifestUrl;
  };

  /** Picks universal APK if present, else arm64-v8a/arm64, else the first .apk in the newest release. */
  std::optional<ApkAsset> PickApkAsset(
    const scfa::online::JsonNode& releases
  )
  {
    if (releases.kind != scfa::online::JsonNode::Kind::Array) {
      return std::nullopt;
    }
    for (const auto& release : releases.items) {
      if (release.Bool("draft")) {
        continue;
      }
      const auto* assets = release.Get("assets");
      if (assets == nullptr || assets->kind != scfa::online::JsonNode::Kind::Array) {
        continue;
      }
      const std::string tag = release.String("tag_name");
      std::string manifestUrl;
      std::vector<std::pair<std::string, std::string>> apks;
      for (const auto& asset : assets->items) {
        const std::string name = asset.String("name");
        const std::string url = asset.String("browser_download_url");
        if (name == "release.json" && moho::AllowedReleaseUrl(url)) {
          manifestUrl = url;
        } else if (ToLowerAscii(name).ends_with(".apk") && moho::AllowedReleaseUrl(url)) {
          apks.emplace_back(name, url);
        }
      }
      if (apks.empty()) {
        continue;
      }
      auto score = [](const std::string& name) {
        const std::string lower = ToLowerAscii(name);
        if (lower.contains("universal")) {
          return 0;
        }
        if (!lower.contains("arm64") && !lower.contains("armeabi") && !lower.contains("x86")) {
          return 1;
        }
        if (lower.contains("arm64")) {
          return 2;
        }
        return 3;
      };
      std::ranges::stable_sort(apks, [&](const auto& a, const auto& b) {
        return score(a.first) < score(b.first);
      });
      return ApkAsset{tag, apks.front().first, apks.front().second, manifestUrl};
    }
    return std::nullopt;
  }

  std::string FindManifestSha256(
    const std::string& manifestUrl,
    const std::string& fileName
  )
  {
    if (manifestUrl.empty()) {
      return {};
    }
    platform::http::Call call;
    call.url = manifestUrl;
    long status = 0;
    std::string body;
    if (!platform::http::Request(call, status, body) || status < 200 || status >= 300) {
      return {};
    }
    const auto parsed = scfa::online::ParseJson(body);
    if (!parsed) {
      return {};
    }
    const auto* files = parsed->Get("files");
    if (files == nullptr || files->kind != scfa::online::JsonNode::Kind::Object) {
      return {};
    }
    const auto* entry = files->Get(fileName);
    if (entry == nullptr) {
      return {};
    }
    std::string sha = ToLowerAscii(entry->String("sha256"));
    return sha.size() == 64 ? sha : std::string();
  }

  struct ApkTask
  {
    std::mutex lock;
    std::thread worker;
    std::atomic<bool> stop{false};
    std::atomic<std::uint64_t> received{0};
    std::atomic<std::uint64_t> total{0};
    std::string state = "idle";
    std::string path;
    std::string name;
    std::string source;
    std::string error;

    ~ApkTask()
    {
      stop = true;
      // shortcut: platform::http::Request has no cancel token, so quitting mid-lookup waits for it to return.
      if (worker.joinable()) {
        worker.join();
      }
    }

    void Set(
      const std::string& newState,
      const std::string& newPath = {},
      const std::string& newName = {},
      const std::string& newSource = {},
      const std::string& newError = {}
    )
    {
      std::lock_guard<std::mutex> guard(lock);
      state = newState;
      path = newPath;
      name = newName;
      source = newSource;
      error = newError;
    }
  };

  ApkTask gApk;

  void PrepareApkWorker()
  {
    if (const std::filesystem::path local = FindLocalApk(); !local.empty()) {
      const std::string utf8 = moho::PathToUtf8(local);
      scfa::Logf("PHONE SHARE: using local APK %s", utf8.c_str());
      gApk.Set("ready", utf8, moho::PathToUtf8(local.filename()), "local");
      return;
    }

    const auto [cachedTag, cachedPath] = FindCachedApk();
    const bool hasCached = !cachedPath.empty();
    gApk.Set("checking");

    platform::http::Call call;
    call.url = moho::kReleasesUrl;
    call.headers = "Accept: application/vnd.github+json\r\n";
    long status = 0;
    std::string body;
    const auto got = platform::http::Request(call, status, body);
    if (gApk.stop.load()) {
      gApk.Set("cancelled");
      return;
    }
    const auto json = (got && status >= 200 && status < 300)
      ? scfa::online::ParseJson(body)
      : std::expected<scfa::online::JsonNode, std::string>(std::unexpected(std::string()));
    const auto asset = json ? PickApkAsset(*json) : std::nullopt;
    if (!asset) {
      scfa::Logf(
        "PHONE SHARE: GitHub release lookup failed (status=%ld, err=%s)",
        status,
        got ? "no APK asset" : got.error().c_str()
      );
      if (hasCached) {
        const std::string utf8 = moho::PathToUtf8(cachedPath);
        scfa::Logf("PHONE SHARE: reusing cached APK %s", utf8.c_str());
        gApk.Set("ready", utf8, moho::PathToUtf8(cachedPath.filename()), "cache");
        return;
      }
      gApk.Set(
        "error",
        {},
        {},
        {},
        "Couldn't find or download the latest APK from GitHub. Check your internet connection and try again later."
      );
      return;
    }

    const std::filesystem::path cache = ApkCacheFolder();
    const std::filesystem::path target = cache / asset->name;
    if (hasCached && cachedTag == asset->tag && cachedPath == target && IsRegularNonEmpty(target)) {
      gApk.Set("ready", moho::PathToUtf8(target), asset->name, "cache");
      return;
    }

    std::error_code error;
    std::filesystem::create_directories(cache, error);
    const std::string sha256 = FindManifestSha256(asset->manifestUrl, asset->name);
    if (gApk.stop.load()) {
      gApk.Set("cancelled");
      return;
    }

    gApk.received = 0;
    gApk.total = 0;
    gApk.Set("downloading", {}, asset->name, "github");
    platform::http::Call download;
    download.url = asset->url;
    moho::DownloadWatch watch;
    watch.received = &gApk.received;
    watch.total = &gApk.total;
    watch.stop = &gApk.stop;

    std::expected<void, std::string> result;
    if (!sha256.empty()) {
      const auto checked = scfa::update::DownloadChecked(download, target, sha256, {}, watch);
      if (!checked) {
        result = std::unexpected(checked.error().message);
      }
    } else {
      // shortcut: falls back to unchecked DOWNLOAD_ToPart if release.json lacks sha256; require it once all releases include it.
      scfa::Logf("PHONE SHARE: no sha256 in release.json for %s; downloading without checksum", asset->name.c_str());
      const std::filesystem::path part = cache / (asset->name + ".part");
      result = moho::DOWNLOAD_ToPart(download, part, asset->url, watch);
      if (result) {
        std::filesystem::rename(part, target, error);
        if (error) {
          result = std::unexpected("can't save APK: " + error.message());
        } else {
          moho::DOWNLOAD_DropPart(part);
        }
      }
    }

    if (gApk.stop.load()) {
      gApk.Set("cancelled");
      return;
    }
    if (!result) {
      scfa::Logf("PHONE SHARE: APK download failed: %s", result.error().c_str());
      if (hasCached) {
        scfa::Logf("PHONE SHARE: reusing cached APK %s", moho::PathToUtf8(cachedPath).c_str());
        gApk.Set("ready", moho::PathToUtf8(cachedPath), moho::PathToUtf8(cachedPath.filename()), "cache");
        return;
      }
      gApk.Set(
        "error",
        {},
        asset->name,
        {},
        "Couldn't download the APK from GitHub. Check your internet connection and try again later."
      );
      return;
    }

    // Remove older cached APKs so FindCachedApk() never picks a stale file.
    for (const auto& entry : std::filesystem::directory_iterator(cache, error)) {
      if (error) {
        break;
      }
      if (entry.is_regular_file() && entry.path() != target &&
          ToLowerAscii(moho::PathToUtf8(entry.path().extension())) == ".apk") {
        std::error_code removeError;
        if (!std::filesystem::remove(entry.path(), removeError) && removeError) {
          scfa::Logf(
            "PHONE SHARE: failed to remove old cached APK %s: %s",
            moho::PathToUtf8(entry.path()).c_str(),
            removeError.message().c_str()
          );
        }
      }
    }
    std::ofstream(cache / "tag.txt", std::ios::binary | std::ios::trunc) << asset->tag << "\n";
    scfa::Logf("PHONE SHARE: downloaded APK %s (%s)", asset->name.c_str(), asset->tag.c_str());
    gApk.Set("ready", moho::PathToUtf8(target), asset->name, "github");
  }

  std::filesystem::path KnownApkPath()
  {
    {
      std::lock_guard<std::mutex> guard(gApk.lock);
      if (gApk.state == "ready" && !gApk.path.empty()) {
        const std::filesystem::path ready = moho::PathFromUtf8(gApk.path);
        if (IsRegularNonEmpty(ready)) {
          return ready;
        }
      }
    }
    if (const std::filesystem::path local = FindLocalApk(); !local.empty()) {
      return local;
    }
    return FindCachedApk().second;
  }

  void SetField(
    lua_State* const L,
    const char* const key,
    const std::string& value
  )
  {
    lua_pushstring(L, key);
    lua_pushstring(L, value.c_str());
    lua_rawset(L, -3);
  }

  void SetField(
    lua_State* const L,
    const char* const key,
    const double value
  )
  {
    lua_pushstring(L, key);
    lua_pushnumber(L, static_cast<lua_Number>(value));
    lua_rawset(L, -3);
  }

  void SetBool(
    lua_State* const L,
    const char* const key,
    const bool value
  )
  {
    lua_pushstring(L, key);
    lua_pushboolean(L, value ? 1 : 0);
    lua_rawset(L, -3);
  }

  void SetStrings(
    lua_State* const L,
    const char* const key,
    const std::vector<std::string>& values
  )
  {
    lua_pushstring(L, key);
    lua_newtable(L);
    int index = 1;
    for (const std::string& value : values) {
      lua_pushstring(L, value.c_str());
      lua_rawseti(L, -2, index++);
    }
    lua_rawset(L, -3);
  }

  int Fail(
    lua_State* const L,
    const std::string& why
  )
  {
    lua_pushboolean(L, 0);
    lua_pushstring(L, why.c_str());
    return 2;
  }

  /** FAF's data folder the game's files come from: the first of the game's that holds FAF's init file. */
  std::filesystem::path FafFolder()
  {
    for (const std::filesystem::path& folder : moho::FafDataFolders(moho::ONLINE_InitFiles())) {
      std::error_code error;
      if (std::filesystem::is_regular_file(folder / "bin" / "init_faf.lua", error)) {
        return folder;
      }
    }
    return {};
  }

  /** Forged Alliance's folder: `fa_path` in the fa_path.lua beside FAF's bin folder, as FAF's init file reads it. */
  std::expected<std::filesystem::path, std::string> GameFolder(
    const std::filesystem::path& faf
  )
  {
    std::ifstream in(faf / "fa_path.lua", std::ios::binary);
    const std::string text{std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
    const auto folder = in ? scfa::update::ReadLuaString(text, "fa_path") : std::unexpected(std::string());
    if (!folder || folder->empty()) {
      return std::unexpected(
        "No fa_path.lua naming Forged Alliance's folder in " + moho::PathToUtf8(faf) +
        ": start the game once from FAF's client"
      );
    }
    return moho::PathFromUtf8(*folder);
  }

  /** The computer's network name for the app's list; "Computer" when it has none. */
  std::string ComputerName()
  {
#if SCFA_PLATFORM_WINDOWS // gethostname's name is in the ANSI code page: a non-ASCII one wouldn't be UTF-8 in the JSON
    wchar_t wide[256] = {};
    DWORD size = static_cast<DWORD>(std::size(wide));
    if (::GetComputerNameExW(ComputerNameDnsHostname, wide, &size) != FALSE && size > 0) {
      return scfa::STR_WideToUtf8(wide).to_std();
    }
    return "Computer";
#else
    char name[256] = {};
    if (gethostname(name, sizeof(name) - 1) != 0 || name[0] == '\0') {
      return "Computer";
    }
    return name;
#endif
  }

  int StartBody(
    lua_State* const L
  )
  {
    if (!scfa::online::link::SocketsInit()) {
      return Fail(L, "the network didn't start");
    }
    const bool apkOnly = lua_gettop(L) >= 1 && lua_toboolean(L, 1) != 0;
    const std::filesystem::path apk = KnownApkPath();
    scfa::online::PhoneShareSettings settings;
    settings.alias = ComputerName();
    settings.apkPath = apk;
    int count = 0;
    std::uint64_t bytes = 0;
    if (apkOnly) {
      if (apk.empty()) {
        return Fail(L, "No APK is ready to share yet");
      }
      settings.announce = false;
    } else {
      const std::filesystem::path faf = FafFolder();
      if (faf.empty()) {
        return Fail(L, "The game doesn't run on FAF's game files: start it once from FAF's client");
      }
      const auto game = GameFolder(faf);
      if (!game) {
        return Fail(L, game.error());
      }
      auto files = scfa::online::PhoneShareFiles(*game, faf);
      if (!files) {
        return Fail(L, files.error());
      }
      bool gamedata = false;
      for (const scfa::online::PhoneShareFile& file : *files) {
        bytes += file.size;
        gamedata = gamedata || file.name.starts_with("fa/gamedata/");
      }
      if (!gamedata) {
        return Fail(L, "No Forged Alliance game files in " + moho::PathToUtf8(*game));
      }
      count = static_cast<int>(files->size());
      settings.files = std::move(*files);
    }
    if (const auto started = gShare.Start(std::move(settings)); !started) {
      return Fail(L, started.error());
    }
    gApkOnly = apkOnly;
    scfa::Logf(
      "PHONE SHARE: %s, %d files, %llu MB, apk=%s, on port %u",
      apkOnly ? "apk-only" : "files",
      count,
      static_cast<unsigned long long>(bytes >> 20),
      apk.empty() ? "none" : "yes",
      static_cast<unsigned>(gShare.State().port)
    );
    lua_pushboolean(L, 1);
    return 1;
  }

  int StopBody(
    lua_State* const
  )
  {
    gShare.Stop();
    gApkOnly = false;
    return 0;
  }

  int StateBody(
    lua_State* const L
  )
  {
    const scfa::online::PhoneShareState state = gShare.State();
    lua_newtable(L);
    SetBool(L, "running", state.running);
    SetBool(L, "apkOnly", state.running && gApkOnly);
    SetField(L, "stopped", state.stopped);
    SetField(L, "port", static_cast<double>(state.port));
    SetField(L, "pin", state.pin);
    SetField(L, "phone", state.phone);
    SetField(L, "sent", static_cast<double>(state.sent));
    SetField(L, "filesSent", static_cast<double>(state.filesSent));
    SetField(L, "total", static_cast<double>(state.total));
    SetField(L, "files", static_cast<double>(state.files));
    SetBool(L, "hasApk", state.hasApk);
    SetField(L, "apkSize", static_cast<double>(state.apkSize));
    SetField(L, "apkSent", static_cast<double>(state.apkSent));
    SetBool(L, "apkDownloaded", state.apkDownloaded);
    SetBool(L, "announcing", state.announcing);
    SetStrings(L, "addresses", state.running ? scfa::online::PhoneShareAddresses() : std::vector<std::string>());
    return 1;
  }

  int PrepareApkBody(
    lua_State* const L
  )
  {
    {
      std::lock_guard<std::mutex> guard(gApk.lock);
      if (gApk.state == "checking" || gApk.state == "downloading") {
        gApk.stop = false;
        lua_pushboolean(L, 1);
        return 1;
      }
    }
    if (gApk.worker.joinable()) {
      gApk.worker.join();
    }
    gApk.stop = false;
    gApk.received = 0;
    gApk.total = 0;
    gApk.Set("checking");
    gApk.worker = std::thread(PrepareApkWorker);
    lua_pushboolean(L, 1);
    return 1;
  }

  int CancelApkBody(
    lua_State* const
  )
  {
    gApk.stop = true;
    return 0;
  }

  int ApkStateBody(
    lua_State* const L
  )
  {
    std::lock_guard<std::mutex> guard(gApk.lock);
    lua_newtable(L);
    SetField(L, "state", gApk.state);
    SetField(L, "path", gApk.path);
    SetField(L, "name", gApk.name);
    SetField(L, "source", gApk.source);
    SetField(L, "error", gApk.error);
    SetField(L, "received", static_cast<double>(gApk.received.load()));
    SetField(L, "total", static_cast<double>(gApk.total.load()));
    return 1;
  }

  int QrBody(
    lua_State* const L
  )
  {
    if (!lua_isstring(L, 1)) {
      lua_pushnil(L);
      lua_pushstring(L, "no text for the code");
      return 2;
    }
    const auto code = scfa::online::EncodeQr(lua_tostring(L, 1));
    if (!code) {
      lua_pushnil(L);
      lua_pushstring(L, code.error().c_str());
      return 2;
    }
    std::vector<std::string> rows;
    for (int y = 0; y < code->size; ++y) {
      std::string row;
      for (int x = 0; x < code->size; ++x) {
        row += code->Dark(x, y) ? '#' : '.';
      }
      rows.push_back(std::move(row));
    }
    lua_newtable(L);
    SetField(L, "size", static_cast<double>(code->size));
    SetStrings(L, "rows", rows);
    return 1;
  }

  template <int (*Body)(lua_State*)>
  int Binding(
    lua_State* const luaContext
  )
  {
    LuaPlus::LuaState* const state = moho::SCR_ResolveBindingState(luaContext);
    return state != nullptr && state->m_state != nullptr ? Body(state->m_state) : 0;
  }

  void RegisterPhoneShareBindings()
  {
    static moho::CScrLuaBinder start(
      moho::SCR_UserLuaInitSet(),
      "ScfaPhoneShare_Start",
      &Binding<&StartBody>,
      nullptr,
      "<global>",
      "bool, string ScfaPhoneShare_Start([apkOnly]) - shares Forged Alliance's and FAF's game files (or only the "
      "ready APK when apkOnly is true) with the Android app on this network (ScfaPhoneShare_State); false and why not."
    );
    static moho::CScrLuaBinder stop(
      moho::SCR_UserLuaInitSet(),
      "ScfaPhoneShare_Stop",
      &Binding<&StopBody>,
      nullptr,
      "<global>",
      "ScfaPhoneShare_Stop() - stops the share; a transfer under way ends."
    );
    static moho::CScrLuaBinder state(
      moho::SCR_UserLuaInitSet(),
      "ScfaPhoneShare_State",
      &Binding<&StateBody>,
      nullptr,
      "<global>",
      "table ScfaPhoneShare_State() - {running, apkOnly, stopped, port, pin, phone, sent, filesSent, total, files, "
      "hasApk, apkSize, apkSent, apkDownloaded, announcing, addresses}."
    );
    static moho::CScrLuaBinder qr(
      moho::SCR_UserLuaInitSet(),
      "ScfaPhoneShare_Qr",
      &Binding<&QrBody>,
      nullptr,
      "<global>",
      "table ScfaPhoneShare_Qr(text) - a QR code of the text: {size, rows}, each row a string of # (dark) and . "
      "(light); nil and why when it's too long."
    );
    static moho::CScrLuaBinder prepareApk(
      moho::SCR_UserLuaInitSet(),
      "ScfaPhoneShare_PrepareApk",
      &Binding<&PrepareApkBody>,
      nullptr,
      "<global>",
      "bool ScfaPhoneShare_PrepareApk() - finds a local/cached APK or downloads the latest release APK from GitHub."
    );
    static moho::CScrLuaBinder cancelApk(
      moho::SCR_UserLuaInitSet(),
      "ScfaPhoneShare_CancelApk",
      &Binding<&CancelApkBody>,
      nullptr,
      "<global>",
      "ScfaPhoneShare_CancelApk() - stops an active APK download, keeping the .part file for resume."
    );
    static moho::CScrLuaBinder apkState(
      moho::SCR_UserLuaInitSet(),
      "ScfaPhoneShare_ApkState",
      &Binding<&ApkStateBody>,
      nullptr,
      "<global>",
      "table ScfaPhoneShare_ApkState() - {state, path, name, source, error, received, total}."
    );
  }

  struct PhoneShareLuaFuncDefBootstrap
  {
    PhoneShareLuaFuncDefBootstrap()
    {
      RegisterPhoneShareBindings();
    }
  };

  PhoneShareLuaFuncDefBootstrap gPhoneShareLuaFuncDefBootstrap;
} // namespace

#endif // !SCFA_PLATFORM_ANDROID
