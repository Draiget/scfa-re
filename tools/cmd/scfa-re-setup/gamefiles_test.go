package main

import (
	"crypto/md5"
	"crypto/sha256"
	"encoding/hex"
	"encoding/json"
	"fmt"
	"net/http"
	"net/http/httptest"
	"os"
	"path/filepath"
	"runtime"
	"strconv"
	"strings"
	"sync"
	"testing"
	"time"
)

// TestMain keeps every test off the real FAF and GitHub: a test that needs them starts its own stand-in.
func TestMain(m *testing.M) {
	fafOAuth, fafAPI, uidRelease = "http://127.0.0.1:1", "http://127.0.0.1:1", "http://127.0.0.1:1/"
	sleep = func(time.Duration) {}
	os.Exit(m.Run())
}

func md5Hex(b []byte) string {
	s := md5.Sum(b)
	return hex.EncodeToString(s[:])
}

// fakeFAF stands in for FAF's sign-in, API and content server.
type fakeFAF struct {
	srv       *httptest.Server
	mu        sync.Mutex
	files     map[string][]byte // "group/name" -> content
	versions  map[string]int
	polls     int // device-code polls answered "authorization_pending" before approval
	pending   int
	refreshes []string // refresh tokens presented
	downloads []string
	issued    int
	lists     int // file lists answered
	gen       int // the download permission the content server takes: "tok<gen>"
	expireAt  int // after this many downloads the permission runs out once (0: never)
	breakOff  int // this many downloads break off halfway, as a dropped network does
	busy      int // this many downloads are answered 503, as an overloaded server does
}

func newFakeFAF(t *testing.T) *fakeFAF {
	f := &fakeFAF{files: map[string][]byte{}, versions: map[string]int{}}
	mux := http.NewServeMux()
	reply := func(w http.ResponseWriter, status int, v any) {
		w.Header().Set("Content-Type", "application/json")
		w.WriteHeader(status)
		json.NewEncoder(w).Encode(v)
	}
	mux.HandleFunc("/oauth2/device/auth", func(w http.ResponseWriter, r *http.Request) {
		r.ParseForm()
		if r.Form.Get("client_id") != fafClientID || r.Form.Get("scope") != fafScopes {
			reply(w, 400, map[string]any{"error": "invalid_client"})
			return
		}
		reply(w, 200, map[string]any{"device_code": "dev-1", "user_code": "ABCD-EFGH",
			"verification_uri_complete": f.srv.URL + "/device?user_code=ABCD-EFGH", "interval": 1, "expires_in": 600})
	})
	mux.HandleFunc("/oauth2/token", func(w http.ResponseWriter, r *http.Request) {
		r.ParseForm()
		f.mu.Lock()
		defer f.mu.Unlock()
		switch r.Form.Get("grant_type") {
		case "refresh_token":
			f.refreshes = append(f.refreshes, r.Form.Get("refresh_token"))
			if !strings.HasPrefix(r.Form.Get("refresh_token"), "refresh-") {
				reply(w, 400, map[string]any{"error": "invalid_grant"})
				return
			}
		case "urn:ietf:params:oauth:grant-type:device_code":
			if r.Form.Get("device_code") != "dev-1" {
				reply(w, 400, map[string]any{"error": "invalid_grant"})
				return
			}
			if f.polls < f.pending {
				f.polls++
				reply(w, 400, map[string]any{"error": "authorization_pending"})
				return
			}
		default:
			reply(w, 400, map[string]any{"error": "unsupported_grant_type"})
			return
		}
		f.issued++
		reply(w, 200, map[string]any{"access_token": "access", "refresh_token": fmt.Sprintf("refresh-%d", f.issued), "expires_in": 3600})
	})
	mux.HandleFunc("/data/featuredMod", func(w http.ResponseWriter, r *http.Request) {
		if r.Header.Get("Authorization") != "Bearer access" {
			reply(w, 401, map[string]any{})
			return
		}
		if r.URL.Query().Get("filter") != "technicalName==faf" {
			reply(w, 200, map[string]any{"data": []any{}})
			return
		}
		reply(w, 200, map[string]any{"data": []any{map[string]any{"type": "featuredMod", "id": "0"}}})
	})
	mux.HandleFunc("/featuredMods/0/files/latest", func(w http.ResponseWriter, r *http.Request) {
		if r.Header.Get("Authorization") != "Bearer access" {
			reply(w, 401, map[string]any{})
			return
		}
		var data []any
		for key, content := range f.files {
			group, name, _ := strings.Cut(key, "/")
			data = append(data, map[string]any{"type": "featuredModFile", "attributes": map[string]any{
				"group": group, "name": name, "md5": strings.ToUpper(md5Hex(content)), "version": f.versions[key],
				"cacheableUrl": f.srv.URL + "/content/" + key, "hmacParameter": "verify", "hmacToken": fmt.Sprintf("tok%d", f.gen)}})
		}
		f.lists++
		reply(w, 200, map[string]any{"data": data})
	})
	mux.HandleFunc("/content/", func(w http.ResponseWriter, r *http.Request) {
		f.mu.Lock()
		if r.Header.Get("verify") != fmt.Sprintf("tok%d", f.gen) {
			f.mu.Unlock()
			w.WriteHeader(403)
			return
		}
		key := strings.TrimPrefix(r.URL.Path, "/content/")
		f.downloads = append(f.downloads, key)
		if f.expireAt > 0 && len(f.downloads) == f.expireAt {
			f.gen++ // the permissions handed out so far run out
		}
		if f.busy > 0 {
			f.busy--
			f.mu.Unlock()
			w.WriteHeader(http.StatusServiceUnavailable)
			return
		}
		broken := f.breakOff > 0
		if broken {
			f.breakOff--
		}
		f.mu.Unlock()
		if broken {
			// Half the file, then the connection goes: the client reads an unexpected end of the body.
			w.Header().Set("Content-Length", strconv.Itoa(len(f.files[key])))
			w.WriteHeader(200)
			w.Write(f.files[key][:len(f.files[key])/2])
			if conn, _, err := w.(http.Hijacker).Hijack(); err == nil {
				conn.Close()
			}
			return
		}
		w.Write(f.files[key])
	})
	f.srv = httptest.NewServer(mux)
	t.Cleanup(f.srv.Close)
	oldOAuth, oldAPI := fafOAuth, fafAPI
	fafOAuth, fafAPI = f.srv.URL, f.srv.URL
	t.Cleanup(func() { fafOAuth, fafAPI = oldOAuth, oldAPI })
	// The game's data folder, where the sign-in is handed over, inside the test.
	t.Setenv("LOCALAPPDATA", t.TempDir())
	t.Setenv("XDG_DATA_HOME", os.Getenv("LOCALAPPDATA"))
	return f
}

func (f *fakeFAF) add(key string, version int, content string) {
	f.files[key] = []byte(content)
	f.versions[key] = version
}

func TestSecretRoundTrip(t *testing.T) {
	sealed, err := sealSecret("refresh-xyz", tokenDescription)
	if err != nil {
		t.Fatal(err)
	}
	if strings.Contains(string(sealed), "refresh-xyz") && runtime.GOOS == "windows" {
		t.Error("DPAPI left the token readable")
	}
	got, err := openSecret(sealed)
	if err != nil || got != "refresh-xyz" {
		t.Fatalf("opened %q, %v", got, err)
	}
	if _, err := openSecret([]byte("not sealed")); err == nil {
		t.Error("a file setup didn't seal opened")
	}
}

// No saved sign-in: a device code, polled until approved; the refresh token goes to the game's token file.
func TestSignInByDeviceCode(t *testing.T) {
	f := newFakeFAF(t)
	f.pending = 2
	token, err := signIn()
	if err != nil || token != "access" {
		t.Fatalf("signIn = %q, %v", token, err)
	}
	if f.polls != 2 {
		t.Errorf("%d pending polls answered, want 2", f.polls)
	}
	if got := loadRefreshToken(); got != "refresh-1" {
		t.Errorf("game.token holds %q", got)
	}
	if filepath.Dir(gameTokenFile()) != filepath.Join(os.Getenv("LOCALAPPDATA"), "scfa-re", "online") {
		t.Errorf("token file %s", gameTokenFile())
	}
}

// The sign-in an older build kept in faf-re/online moves to scfa-re/online, so the player stays signed in.
func TestGameDataFolderMovesTheOldFolder(t *testing.T) {
	base := t.TempDir()
	t.Setenv("LOCALAPPDATA", base)
	old := filepath.Join(base, "faf-re", "online")
	if err := os.MkdirAll(old, 0o755); err != nil {
		t.Fatal(err)
	}
	if err := os.WriteFile(filepath.Join(old, "game.token"), []byte("saved"), 0o600); err != nil {
		t.Fatal(err)
	}
	want := filepath.Join(base, "scfa-re", "online")
	if got := gameDataFolder(); got != want {
		t.Fatalf("gameDataFolder = %s, want %s", got, want)
	}
	if b, err := os.ReadFile(filepath.Join(want, "game.token")); err != nil || string(b) != "saved" {
		t.Errorf("moved token = %q, %v", b, err)
	}
	if _, err := os.Stat(old); !os.IsNotExist(err) {
		t.Errorf("old folder still there: %v", err)
	}
}

// A saved sign-in renews without a code, and the new refresh token replaces the spent one.
func TestSignInRenewsSavedToken(t *testing.T) {
	f := newFakeFAF(t)
	if err := saveRefreshToken("refresh-saved"); err != nil {
		t.Fatal(err)
	}
	if _, err := signIn(); err != nil {
		t.Fatal(err)
	}
	if len(f.refreshes) != 1 || f.refreshes[0] != "refresh-saved" || f.polls != 0 {
		t.Errorf("refreshes %v, polls %d", f.refreshes, f.polls)
	}
	if got := loadRefreshToken(); got != "refresh-1" {
		t.Errorf("game.token holds %q after renewal", got)
	}
}

// A refused saved sign-in falls back to a device code.
func TestSignInFallsBackToDeviceCode(t *testing.T) {
	newFakeFAF(t)
	saveRefreshToken("revoked")
	if token, err := signIn(); err != nil || token != "access" {
		t.Fatalf("signIn = %q, %v", token, err)
	}
	if got := loadRefreshToken(); got != "refresh-1" {
		t.Errorf("game.token holds %q", got)
	}
}

func TestGameFilesDownload(t *testing.T) {
	f := newFakeFAF(t)
	f.add("bin/init_faf.lua", 3842, "-- init")
	f.add("bin/ForgedAlliance.exe", 3842, "exe")
	f.add("bin/GDFBinary.dll", 1, "dll")
	f.add("gamedata/lua.nx2", 3842, "lua")
	f.add("gamedata/units.nx2", 3840, "units")
	fa := t.TempDir()
	os.MkdirAll(filepath.Join(fa, "gamedata"), 0o755)
	s := &system{goos: runtime.GOOS, fafData: filepath.Join(t.TempDir(), "FAForever"), faInstall: fa}
	// One file already there with the right content, one with an old one.
	os.MkdirAll(filepath.Join(s.fafData, "gamedata"), 0o755)
	os.WriteFile(filepath.Join(s.fafData, "gamedata", "units.nx2"), []byte("units"), 0o644)
	os.WriteFile(filepath.Join(s.fafData, "gamedata", "lua.nx2"), []byte("old lua"), 0o644)
	s.needFiles = needGameFiles(s.fafData)
	if s.needFiles == "" {
		t.Fatal("a folder without init_faf.lua counts as ready")
	}
	if err := gameFilesStep(s, false); err != nil {
		t.Fatal(err)
	}
	if got := strings.Join(sortedCopy(f.downloads), ","); got != "bin/init_faf.lua,gamedata/lua.nx2" {
		t.Errorf("downloaded %s", got)
	}
	for key, want := range map[string]string{"bin/init_faf.lua": "-- init", "gamedata/lua.nx2": "lua", "gamedata/units.nx2": "units"} {
		if got, _ := os.ReadFile(filepath.Join(s.fafData, filepath.FromSlash(key))); string(got) != want {
			t.Errorf("%s = %q", key, got)
		}
	}
	if fileExists(filepath.Join(s.fafData, "bin", "ForgedAlliance.exe")) {
		t.Error("FAF's exe was downloaded; the engine replaces it")
	}
	if needGameFiles(s.fafData) != "" {
		t.Error("the folder still isn't ready")
	}
	text, _ := os.ReadFile(filepath.Join(s.fafData, "fa_path.lua"))
	if v, _ := readLuaString(filepath.Join(s.fafData, "fa_path.lua"), "fa_path"); filepath.Clean(v) != filepath.Clean(fa) {
		t.Errorf("fa_path = %q in\n%s", v, text)
	}
	for _, want := range []string{`GameType = "faf"`, `GameVersion = "3842"`} {
		if !strings.Contains(string(text), want) {
			t.Errorf("fa_path.lua lacks %s:\n%s", want, text)
		}
	}
	// A second run downloads nothing.
	f.downloads = nil
	if err := getGameFiles(s); err != nil || len(f.downloads) != 0 {
		t.Errorf("second run: %v, downloaded %v", err, f.downloads)
	}
}

// A download permission that runs out half way: a fresh list, and the files done stay done.
func TestGameFilesFreshListWhenPermissionRunsOut(t *testing.T) {
	f := newFakeFAF(t)
	f.add("bin/init_faf.lua", 3842, "-- init")
	f.add("gamedata/lua.nx2", 3842, "lua")
	f.add("gamedata/units.nx2", 3842, "units")
	f.expireAt = 1
	fa := t.TempDir()
	os.MkdirAll(filepath.Join(fa, "gamedata"), 0o755)
	s := &system{goos: runtime.GOOS, fafData: t.TempDir(), faInstall: fa}
	if err := getGameFiles(s); err != nil {
		t.Fatal(err)
	}
	if f.lists != 2 || len(f.downloads) != 3 {
		t.Errorf("%d lists, downloads %v", f.lists, f.downloads)
	}
	if needGameFiles(s.fafData) != "" {
		t.Error("files missing after the fresh list")
	}
}

func TestGameFilesRefuseBadMD5(t *testing.T) {
	f := newFakeFAF(t)
	f.add("bin/init_faf.lua", 3842, "-- init")
	fafData := t.TempDir()
	files, err := fetchFileList("access", "faf", "latest")
	if err != nil {
		t.Fatal(err)
	}
	files[0].MD5 = strings.Repeat("0", 32)
	if _, err := downloadGameFiles(fafData, files); err == nil {
		t.Fatal("a file with the wrong MD5 was kept")
	}
	if fileExists(filepath.Join(fafData, "bin", "init_faf.lua")) || fileExists(filepath.Join(fafData, "bin", "init_faf.lua.scfa-re-part")) {
		t.Error("the bad download was left behind")
	}
}

// A download that breaks off goes again, up to downloadTries times, and nothing half-written stays behind.
func TestGameFilesDownloadGoesAgainAfterABreak(t *testing.T) {
	f := newFakeFAF(t)
	f.add("gamedata/lua.nx2", 3842, strings.Repeat("lua archive ", 4000))
	files, err := fetchFileList("access", "faf", "latest")
	if err != nil {
		t.Fatal(err)
	}
	fafData := t.TempDir()
	target := filepath.Join(fafData, "gamedata", "lua.nx2")
	f.breakOff = downloadTries - 1
	if n, err := downloadGameFiles(fafData, files); err != nil || n != 1 {
		t.Fatalf("after %d breaks: %d downloaded, %v", downloadTries-1, n, err)
	}
	if fileMD5(target) != files[0].MD5 || len(f.downloads) != downloadTries {
		t.Errorf("%d downloads, file right %v", len(f.downloads), fileMD5(target) == files[0].MD5)
	}

	// Every try breaks: setup gives up with the reason, and leaves no part file.
	os.Remove(target)
	f.breakOff = downloadTries
	if _, err := downloadGameFiles(fafData, files); err == nil {
		t.Fatal("a download that never completed was taken")
	}
	if fileExists(target) || fileExists(target+".scfa-re-part") {
		t.Error("a broken download was left behind")
	}
}

// A server error (503) is tried again like a dropped connection, and a part file a killed run left is written over.
func TestGameFilesServerErrorAndLeftoverPart(t *testing.T) {
	f := newFakeFAF(t)
	f.add("gamedata/lua.nx2", 3842, strings.Repeat("lua archive ", 4000))
	files, err := fetchFileList("access", "faf", "latest")
	if err != nil {
		t.Fatal(err)
	}
	fafData := t.TempDir()
	target := filepath.Join(fafData, "gamedata", "lua.nx2")
	os.MkdirAll(filepath.Dir(target), 0o755)
	os.WriteFile(target+".scfa-re-part", []byte("half a file from a run that was killed, longer than nothing"), 0o644)
	f.busy = 1
	if n, err := downloadGameFiles(fafData, files); err != nil || n != 1 {
		t.Fatalf("after a 503: %d downloaded, %v", n, err)
	}
	if fileMD5(target) != files[0].MD5 || fileExists(target+".scfa-re-part") {
		t.Errorf("file right %v, part file left %v", fileMD5(target) == files[0].MD5, fileExists(target+".scfa-re-part"))
	}
}

// A download that stops part way (every try of one file broke off) leaves some files new and others missing: the
// folder still counts as unready, and the next run finishes it, downloading only what isn't there yet.
func TestAnUnfinishedDownloadIsFinishedNextRun(t *testing.T) {
	f := newFakeFAF(t)
	f.add("bin/init_faf.lua", 3842, "-- init")
	f.add("gamedata/a.nx2", 3842, strings.Repeat("a", 5000))
	f.add("gamedata/b.nx2", 3842, strings.Repeat("b", 5000))
	fa := t.TempDir()
	os.MkdirAll(filepath.Join(fa, "gamedata"), 0o755)
	s := &system{goos: runtime.GOOS, fafData: filepath.Join(t.TempDir(), "FAForever"), faInstall: fa}
	// Only b.nx2 is missing: the files are downloaded in list order, so the break lands on whichever comes first;
	// put a and init_faf.lua in place so the one left is b.
	os.MkdirAll(filepath.Join(s.fafData, "gamedata"), 0o755)
	os.MkdirAll(filepath.Join(s.fafData, "bin"), 0o755)
	os.WriteFile(filepath.Join(s.fafData, "bin", "init_faf.lua"), []byte("-- init"), 0o644)
	os.WriteFile(filepath.Join(s.fafData, "gamedata", "a.nx2"), []byte(strings.Repeat("a", 5000)), 0o644)
	f.breakOff = downloadTries
	if err := getGameFiles(s); err == nil {
		t.Fatal("a download that never completed counted as done")
	}
	why := needGameFiles(s.fafData)
	if !strings.Contains(why, "did not finish") {
		t.Fatalf("after the failed run the folder counts as %q", why)
	}
	if fileExists(filepath.Join(s.fafData, "fa_path.lua")) {
		t.Error("fa_path.lua was written for an unfinished download")
	}
	s.needFiles = why
	f.downloads = nil
	if err := gameFilesStep(s, false); err != nil {
		t.Fatal(err)
	}
	if got := strings.Join(f.downloads, ","); got != "gamedata/b.nx2" {
		t.Errorf("the next run downloaded %q, want only gamedata/b.nx2", got)
	}
	if why := needGameFiles(s.fafData); why != "" {
		t.Errorf("after the next run: %q", why)
	}
	if fileExists(filepath.Join(s.fafData, unfinishedName)) {
		t.Error("the unfinished mark stayed after a complete download")
	}
}

// FAF's own lines survive; the folder the checks found and the version are set.
func TestWriteFaPathKeepsFAFLines(t *testing.T) {
	s := &system{fafData: t.TempDir(), faInstall: filepath.Join(t.TempDir(), "FA")}
	os.WriteFile(filepath.Join(s.fafData, "fa_path.lua"), []byte("fa_path = \"X:/old\"\r\ncustom_vault_path = \"V:/vault\"\r\nGameType = \"fafdevelop\"\r\nGameVersion = \"3841\"\r\nForceAffinity = \"true\"\r\n"), 0o644)
	if err := writeFaPath(s, "faf", 3842); err != nil {
		t.Fatal(err)
	}
	text, _ := os.ReadFile(filepath.Join(s.fafData, "fa_path.lua"))
	want := "fa_path = " + luaQuote(s.faInstall) + "\ncustom_vault_path = \"V:/vault\"\nForceAffinity = \"true\"\nGameType = \"faf\"\nGameVersion = \"3842\"\nClientVersion = \"scfa-re-setup " + version + "\"\n"
	if string(text) != want {
		t.Errorf("fa_path.lua\n%s\nwant\n%s", text, want)
	}
	// Version 0 keeps the version lines it had.
	s.faInstall = ""
	if err := writeFaPath(s, "", 0); err != nil {
		t.Fatal(err)
	}
	if again, _ := os.ReadFile(filepath.Join(s.fafData, "fa_path.lua")); string(again) != want {
		t.Errorf("rewrite changed it:\n%s", again)
	}
}

func TestEnsureUid(t *testing.T) {
	body := []byte("faf-uid program")
	sum := sha256.Sum256(body)
	name := uidName(runtime.GOOS)
	if name == "" {
		t.Skip("no faf-uid for this system")
	}
	hits := 0
	srv := httptest.NewServer(http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		hits++
		if r.URL.Path != "/"+name {
			w.WriteHeader(404)
			return
		}
		w.Write(body)
	}))
	defer srv.Close()
	oldRel, oldHash := uidRelease, uidHashes[name]
	defer func() { uidRelease, uidHashes[name] = oldRel, oldHash }()
	uidRelease = srv.URL + "/"
	s := &system{goos: runtime.GOOS, installDir: t.TempDir()}

	uidHashes[name] = strings.Repeat("0", 64)
	if _, _, err := ensureUid(s); err == nil || fileExists(filepath.Join(s.installDir, name)) {
		t.Fatalf("a faf-uid with another hash was kept: %v", err)
	}
	uidHashes[name] = hex.EncodeToString(sum[:])
	if got, fetched, err := ensureUid(s); err != nil || got != name || !fetched {
		t.Fatalf("ensureUid = %q %v %v", got, fetched, err)
	}
	if _, fetched, err := ensureUid(s); err != nil || fetched || hits != 2 {
		t.Errorf("second call: fetched %v, %v, %d requests", fetched, err, hits)
	}
}

// An install records the faf-uid it downloaded; an update keeps it, an uninstall removes it.
func TestInstallKeepsAndRemovesUid(t *testing.T) {
	body := []byte("faf-uid program")
	sum := sha256.Sum256(body)
	name := uidName(runtime.GOOS)
	if name == "" {
		t.Skip("no faf-uid for this system")
	}
	srv := httptest.NewServer(http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) { w.Write(body) }))
	defer srv.Close()
	oldRel, oldHash := uidRelease, uidHashes[name]
	defer func() { uidRelease, uidHashes[name] = oldRel, oldHash }()
	uidRelease, uidHashes[name] = srv.URL+"/", hex.EncodeToString(sum[:])

	s := fakeSystem(t, "-x64.zip", "main_x64.exe")
	o := options{noShortcut: true, yes: true}
	for _, tag := range []string{"2026.12.001", "2026.12.002"} {
		pkgDir := t.TempDir()
		zipPath := filepath.Join(pkgDir, "scfa-engine-"+tag+"-x64.zip")
		makeZip(t, zipPath, []entry{{name: "main_x64.exe", body: "exe " + tag}})
		p, err := localPackage(s, zipPath)
		if err != nil {
			t.Fatal(err)
		}
		if err := install(s, o, p); err != nil {
			t.Fatal(err)
		}
		m, _ := readManifest(s.installDir)
		if !contains(m.Extras, name) || !fileExists(filepath.Join(s.installDir, name)) {
			t.Fatalf("%s: extras %v", tag, m.Extras)
		}
	}
	if err := uninstall(s, o); err != nil {
		t.Fatal(err)
	}
	if fileExists(filepath.Join(s.installDir, name)) {
		t.Error("uninstall left faf-uid")
	}
}

func sortedCopy(in []string) []string {
	out := append([]string(nil), in...)
	for i := range out {
		for j := i + 1; j < len(out); j++ {
			if out[j] < out[i] {
				out[i], out[j] = out[j], out[i]
			}
		}
	}
	return out
}
