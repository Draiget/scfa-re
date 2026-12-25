// The download of the start page: finds out which system asks, marks its download and shows its steps. The page itself
// already has a link for every system, so without this script nothing is missing but the choice.
// The build fills in what stands in <> (start_pages() of tools/docs/website.py). `node start.js` with the built file
// tests the choice with what real browsers say; tools/docs/test_website.py runs it.

const REPO = "https://github.com/Draiget/scfa-re";
const OLDEST = { android: <oldest android>, mac: <oldest macos> };

// Which download fits this computer: {os, block, hint}. `block` says why none does. `high` has the browser's exact
// answers, which Chrome and Edge give. The others tell less, so a doubt never takes the button away.
function detect({ ua = "", platform = "", touch = 0, brand = "", high = {} }) {
  const arm = high.architecture === "arm" || /aarch64|armv\d|arm64/i.test(ua + " " + platform);
  const major = parseInt(high.platformVersion, 10);
  if (/iPhone|iPad|iPod/.test(ua) || (/Mac/.test(platform || ua) && touch > 1)) { // an iPad says that it is a Mac
    return { os: "ios", block: "There is no version for iPhone and iPad. These are the systems you can play on:" };
  }
  if (/Android/.test(ua) || brand === "Android") {
    if (major && major < OLDEST.android) {
      return { os: "android", block: `The app needs Android ${OLDEST.android} or newer. This device has Android ${major}.` };
    }
    return { os: "android" };
  }
  if (/CrOS/.test(ua) || brand === "Chrome OS") {
    return { os: "other", block: "There is no version for ChromeOS. These are the systems you can play on:" };
  }
  if (/Windows/.test(ua) || brand === "Windows") {
    if (high.architecture === "arm") {
      return { os: "windows", hint: "This PC has an ARM processor. The Windows version is made for Intel and AMD and isn't tested there." };
    }
    return { os: "windows" };
  }
  if (/Mac/.test(ua) || brand === "macOS") {
    if (high.architecture === "x86") {
      return { os: "mac", block: "The Mac version needs an Apple processor (M1 or newer). This Mac has one from Intel." };
    }
    if (high.architecture && major && major < OLDEST.mac) {
      return { os: "mac", block: `The Mac version needs macOS ${OLDEST.mac} or newer. This Mac has macOS ${major}.` };
    }
    return { os: "mac" };
  }
  if (/Linux|X11/.test(ua) || brand === "Linux") {
    if (arm) return { os: "linux", block: "The Linux version needs an Intel or AMD processor." };
    return { os: "linux" };
  }
  return { os: "other", block: "These are the systems you can play on:" };
}

const COMMAND = "chmod +x scfa-re-setup-linux && ./scfa-re-setup-linux";
const SIGN_IN = "<b>Sign in to FAF</b> when it asks. It shows a code, opens FAF's page in your browser and then downloads FAF's game files.";
const SYSTEMS = {
  windows: {
    name: "Windows", kind: "Setup", file: /^scfa-re-setup\.exe$/, need: "A 64-bit Windows PC",
    limit: "You can play in the same games as people on the original engine.",
    check: "On Windows: <code>certutil -hashfile scfa-re-setup.exe SHA256</code>.",
    steps: [
      "<b>Open <code>scfa-re-setup.exe</code></b> from your downloads. If Windows says that it protected your PC, choose More info, then Run anyway.",
      "<b>Let it find the game.</b> Setup looks for Forged Alliance in Steam and GOG by itself.",
      SIGN_IN,
      "<b>Play.</b> The shortcut is on your desktop. Later versions install themselves.",
    ],
  },
  linux: {
    name: "Linux", kind: "Setup", file: /^scfa-re-setup-linux$/,
    need: "Ubuntu 22.04, Debian 12, Mint 21, RHEL 9 or newer, or a system as new as those, on an Intel or AMD processor, and a graphics card with a Vulkan driver",
    limit: "Online you play with people who also use scfa-re, on Windows or Linux.",
    check: "On Linux: <code>sha256sum scfa-re-setup-linux</code>.",
    steps: [
      `<b>Open a terminal</b> in your downloads folder and start setup:<span class="cmd"><code>${COMMAND}</code><button type="button" id="copy">Copy</button></span>`,
      "<b>Let it find the game.</b> Setup looks for Forged Alliance in Steam, also the Flatpak one, and GOG.",
      SIGN_IN,
      "<b>Play.</b> Forged Alliance (scfa-re) is in your menu. Later versions install themselves.",
    ],
  },
  android: {
    name: "Android", kind: "App", file: /-android-arm64\.apk$/,
    need: `A phone or tablet with Android ${OLDEST.android} or newer, a 64-bit ARM processor and about 700 MB for FAF's files, besides the game itself`,
    limit: "You can watch replays and play against the AI. FAF's lobby can't be joined from a phone yet.", check: "",
    steps: [
      "<b>Open the downloaded file.</b> Android asks once whether your browser may install apps: allow it.",
      "<b>Bring the game's files.</b> The app asks for Forged Alliance's folder. It can also fetch it from your PC over Wi-Fi, with Share to phone in the PC's options.",
      "<b>Wait for FAF's files,</b> about 700 MB. Use Wi-Fi.",
      "<b>Play.</b> The app tells you when a new version is there.",
    ],
  },
  mac: {
    name: "Mac", kind: "App, in progress", file: /-macos-arm64\.zip$/,
    need: `A Mac with an Apple processor (M1 or newer) and macOS ${OLDEST.mac} or newer`,
    limit: "The Mac version is still in progress, so expect rough edges. Online everyone in the game needs scfa-re.",
    check: "On a Mac: <code>shasum -a 256</code> and the file's name.",
    steps: [
      "<b>Double-click the download</b> to unpack it, and move Forged Alliance (scfa-re) into Applications.",
      "<b>Open it.</b> Unless Apple has checked this release, macOS refuses the first time. Then go to System Settings, Privacy &amp; Security, and click Open Anyway.",
      "<b>Choose Forged Alliance's folder</b> and sign in to FAF. The app then downloads FAF's game files.",
      "<b>Play.</b> For a new version, download it here again and replace the app.",
    ],
  },
};

function page() {
  const $ = (id) => document.getElementById(id);
  const size = (n) => (n < 9.5e6 ? (n / 1e6).toFixed(1) : Math.round(n / 1e6)) + " MB";
  const cards = Object.fromEntries([...$("cards").children].map((card) => [card.dataset.os, card]));
  const files = {}; // of each system in the newest release that has one for it, as GitHub answers below
  let here = { os: "windows" };
  let steps = "windows"; // whose steps show
  let chosen = false;

  function show() {
    const mine = here.block ? null : here.os;
    for (const [key, card] of Object.entries(cards)) {
      const system = SYSTEMS[key], file = files[key];
      if (file) card.href = file.url;
      card.lastElementChild.textContent = [key === mine ? "Your system" : "", system.kind, file ? size(file.size) : ""].filter(Boolean).join(", ");
      card.classList.toggle("mine", key === mine);
    }
    $("get").hidden = !mine;
    if (mine) {
      const file = files[mine];
      $("get").href = cards[mine].href;
      $("getname").textContent = "Download for " + SYSTEMS[mine].name;
      if (file) $("getfile").textContent = `${SYSTEMS[mine].kind}, ${size(file.size)}, version ${file.tag}`;
      else $("getfile").textContent = $("getfile").textContent.replace(/^.*(?=, version)/, SYSTEMS[mine].kind);
    }
    $("note").textContent = here.block || here.hint || "";
    const system = SYSTEMS[steps];
    $("steptitle").textContent = `Install it on ${steps === "mac" ? "a Mac" : system.name}`;
    $("steps").innerHTML = system.steps.map((step) => `<li>${step}</li>`).join("");
    $("sys").textContent = system.need;
    $("limit").textContent = system.limit;
    $("check").innerHTML = system.check;
    for (const tab of $("tabs").children) tab.setAttribute("aria-pressed", String(tab.dataset.os === steps));
    const copy = $("copy");
    if (copy) {
      copy.onclick = () => navigator.clipboard.writeText(COMMAND).then(
        () => { copy.textContent = "Copied"; }, () => { copy.textContent = "Select it"; });
    }
    const listed = Object.entries(files);
    if (listed.length) $("files").replaceChildren(...listed.map(([key, file]) => row(SYSTEMS[key].name, file)));
  }

  function row(name, file) {
    const made = document.createElement("tr"), link = document.createElement("a"), sum = document.createElement("code");
    link.href = file.url;
    link.textContent = file.name;
    sum.textContent = file.sum;
    made.insertCell().textContent = name;
    made.insertCell().append(link, document.createElement("br"), sum);
    made.insertCell().textContent = size(file.size);
    return made;
  }

  function choose(key) {
    steps = key;
    chosen = true;
    show();
  }

  // A download stays on the page, so what comes next is what to look at.
  function downloads(key) {
    choose(key);
    setTimeout(() => $("install").scrollIntoView(), 400);
  }

  $("tabs").replaceChildren(...Object.entries(SYSTEMS).map(([key, system]) => {
    const tab = document.createElement("button");
    tab.type = "button";
    tab.dataset.os = key;
    tab.textContent = system.name;
    tab.onclick = () => choose(key);
    return tab;
  }));
  for (const [key, card] of Object.entries(cards)) card.addEventListener("click", () => downloads(key));
  $("get").addEventListener("click", () => downloads(here.os));

  const told = navigator.userAgentData;
  function know(high) {
    here = detect({ ua: navigator.userAgent, platform: navigator.platform, touch: navigator.maxTouchPoints, brand: told && told.platform, high });
    if (!chosen && SYSTEMS[here.os]) steps = here.os;
    show();
  }
  know({});
  if (told && told.getHighEntropyValues) told.getHighEntropyValues(["architecture", "platformVersion"]).then(know, () => {});

  // The site is built after a release, but a release may lack a system's file. GitHub knows, and the sizes and checksums
  // too. Without an answer (no network, or too many questions from one address) the links of the page stay.
  fetch("https://api.github.com/repos/Draiget/scfa-re/releases/latest", { headers: { Accept: "application/vnd.github+json" } })
    .then((answer) => (answer.ok ? answer.json() : Promise.reject(answer.status)))
    .then((release) => {
      if (!/^\d{4}\.\d{2}\.\d+$/.test(release.tag_name)) return;
      for (const [key, system] of Object.entries(SYSTEMS)) {
        const asset = release.assets.find((one) => system.file.test(one.name) && one.state === "uploaded" && one.digest);
        if (asset) {
          files[key] = {
            tag: release.tag_name, name: asset.name, size: asset.size, sum: asset.digest.replace("sha256:", ""),
            url: `${REPO}/releases/download/${release.tag_name}/${asset.name}`,
          };
        }
      }
      show();
    })
    .catch(() => {});
}

function test() {
  const windows = "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/143.0.0.0 Safari/537.36";
  const mac = "Mozilla/5.0 (Macintosh; Intel Mac OS X 10_15_7) AppleWebKit/605.1.15 (KHTML, like Gecko) Version/18.1 Safari/605.1.15";
  const android = "Mozilla/5.0 (Linux; Android 10; K) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/143.0.0.0 Mobile Safari/537.36";
  const linux = "Mozilla/5.0 (X11; Linux x86_64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/143.0.0.0 Safari/537.36";
  const cases = [
    ["Windows, Chrome", { ua: windows, platform: "Win32", brand: "Windows", high: { architecture: "x86", platformVersion: "19.0.0" } }, "windows"],
    ["Windows, Firefox", { ua: "Mozilla/5.0 (Windows NT 10.0; Win64; x64; rv:146.0) Gecko/20100101 Firefox/146.0", platform: "Win32" }, "windows"],
    ["Windows with a touch screen", { ua: windows, platform: "Win32", touch: 10, brand: "Windows" }, "windows"],
    ["Windows on ARM", { ua: windows, platform: "Win32", brand: "Windows", high: { architecture: "arm" } }, "windows hint"],
    ["Mac, Safari", { ua: mac, platform: "MacIntel" }, "mac"],
    ["Mac, Chrome", { ua: mac, platform: "MacIntel", brand: "macOS", high: { architecture: "arm", platformVersion: "15.1.0" } }, "mac"],
    ["Mac with an Intel processor", { ua: mac, platform: "MacIntel", brand: "macOS", high: { architecture: "x86", platformVersion: "14.6.0" } }, "mac block"],
    ["Mac with an older macOS", { ua: mac, platform: "MacIntel", brand: "macOS", high: { architecture: "arm", platformVersion: OLDEST.mac - 1 + ".7.0" } }, "mac block"],
    ["iPhone", { ua: "Mozilla/5.0 (iPhone; CPU iPhone OS 18_1 like Mac OS X) AppleWebKit/605.1.15 Mobile/15E148 Safari/604.1", platform: "iPhone", touch: 5 }, "ios block"],
    ["iPad", { ua: mac, platform: "MacIntel", touch: 5 }, "ios block"],
    ["Android, before its exact answer", { ua: android, platform: "Linux armv81", touch: 5, brand: "Android" }, "android"],
    ["Android 16", { ua: android, platform: "Linux armv81", touch: 5, brand: "Android", high: { architecture: "", platformVersion: "16.0.0" } }, "android"],
    ["Android, older", { ua: android, platform: "Linux armv81", touch: 5, brand: "Android", high: { platformVersion: OLDEST.android - 1 + ".0.0" } }, "android block"],
    ["Android, Firefox", { ua: "Mozilla/5.0 (Android 15; Mobile; rv:146.0) Gecko/146.0 Firefox/146.0", platform: "Linux aarch64", touch: 5 }, "android"],
    ["Linux, Chrome", { ua: linux, platform: "Linux x86_64", brand: "Linux", high: { architecture: "x86", platformVersion: "6.12.0" } }, "linux"],
    ["Linux, Firefox", { ua: "Mozilla/5.0 (X11; Linux x86_64; rv:146.0) Gecko/20100101 Firefox/146.0", platform: "Linux x86_64" }, "linux"],
    ["Linux on ARM", { ua: "Mozilla/5.0 (X11; Linux aarch64; rv:146.0) Gecko/20100101 Firefox/146.0", platform: "Linux aarch64" }, "linux block"],
    ["ChromeOS", { ua: "Mozilla/5.0 (X11; CrOS x86_64 14541.0.0) AppleWebKit/537.36 Chrome/143.0.0.0 Safari/537.36", platform: "Linux x86_64", brand: "Chrome OS" }, "other block"],
    ["a browser that says nothing", {}, "other block"],
  ];
  let wrong = 0;
  for (const [name, asked, expected] of cases) {
    const got = detect(asked), said = [got.os, got.block && "block", got.hint && "hint"].filter(Boolean).join(" ");
    if (said !== expected) {
      wrong++;
      console.log(`${name}: ${said} in place of ${expected}`);
    }
  }
  console.log(`${cases.length - wrong} of ${cases.length} browsers get the right download`);
  process.exitCode = wrong ? 1 : 0;
}

if (typeof document === "undefined") test();
else page();
