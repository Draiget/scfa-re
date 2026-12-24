# Display, full screen and graphics card

Where the game window goes, how it fills the screen, and which graphics card draws it (issue #566). Everything here is drawing only; the simulation, replays and desync checks are unaffected.

## Options (Options > Video)

| Option | Values | Applies |
|---|---|---|
| **Display** (`display_monitor`) | Automatic (the display the window is on), or a display by number, name and size | at once; the game moves to that display, in the mode it has |
| **Primary Adapter** (`primary_adapter`) | Windowed; **Borderless window** (full screen at the display's own resolution, no mode change); or a resolution of the chosen display (full screen, the display switches to that mode) | at once |
| **Graphics card** (`graphics_adapter`) | Automatic, or a card by name | after a restart |

- **Alt+Enter** switches between a window and full screen on every renderer. Leaving full screen remembers its mode; going back takes it, or Borderless window the first time. The choice is saved in the profile.
- **A new profile** starts in a borderless window at the display's own resolution, so the display's mode does not change. FAF and the original game start a new profile in 1024x768 full screen, which changes it. A profile that already holds a mode keeps it. The original game's exe does not know the value Borderless window: started with a profile that holds it, it falls back to its own full-screen default.
- **The resolution list** on Direct3D 11, 12 and Vulkan is the chosen display's (or that of the display the window is on), as the window system reports it. Direct3D 9 and 10 keep their adapter's own list, because their exclusive full screen takes only a mode the adapter lists. Earlier builds listed only Windowed on Vulkan, so a player who chose Windowed could not go back to full screen.
- **Graphics card, Automatic** takes the faster card of a laptop with two GPUs:
  - Vulkan takes a discrete card before an integrated one. Earlier builds took the first card the system listed that could draw, which on such a laptop is often the integrated one.
  - Direct3D 11 and 12 (Windows) take the card DXGI ranks as the high-performance one (Windows 10 1803 and later). The log names it: `dxgi: DXGI's high-performance adapter is ...`. Earlier builds took the first card DXGI listed, the one Windows' own graphics setting for the program gives the game, which on such a laptop is often the integrated one. Where Windows has no such ranking, as on older versions, it is still the first card listed.

  To keep the integrated card, choose it by name. A card chosen by name holds for every renderer; when that card is missing, the renderer chooses as for Automatic. The game's log names the card in use (`Vulkan: device created on '...'`).
- **Linux laptops with two GPUs:** on Vulkan the log lists every card the system offers (`Vulkan: graphics card <n>: ...`), and whether each can draw to the game's window. When the dedicated card is not in that list, the game can't pick it: its Vulkan driver isn't installed, or isn't offered to the game. `vulkaninfo --summary` shows the same list outside the game. Starting the game (or the client that starts it) with `__NV_PRIME_RENDER_OFFLOAD=1 __VK_LAYER_NV_optimus=NVIDIA_only` (NVIDIA's own driver) or `DRI_PRIME=1` (Mesa drivers) makes the system offer the dedicated card first. Both also work with earlier builds, which took the first card listed.

## Command line

| Switch | Does |
|---|---|
| `/windowed <w> <h>` | a window of that client size (pixels) |
| `/fullscreen <w> <h>` | full screen at that size |
| `/borderless` | full screen at the display's own resolution, no mode change |
| `/monitor <n>` (or `/display <n>`) | display `n`, counted from 1 in the Display option's order: full screen goes there; a window without `/position` opens centred on it |
| `/position <x> <y>` | a window's frame position in screen coordinates; for full screen, the display that holds the point (when `/monitor` is not given) |
| `/adapter <n>` | the graphics card by its index in the renderer's own list; overrides the Graphics card option |

A switch that sets the mode (`/windowed`, `/fullscreen`, `/borderless`) shows as "Command line override" in Primary Adapter; Alt+Enter still switches, for that session only.

Console: `SC_Display <n>` does what the Display option does; `SC_PrimaryAdapter borderless|windowed|<w>,<h>,<hz>` what Primary Adapter does.

## Where the settings are kept

The options are in `Game.prefs`: on Windows `%LOCALAPPDATA%\Gas Powered Games\Supreme Commander Forged Alliance\Game.prefs`, on Linux `$XDG_DATA_HOME/Gas Powered Games/Supreme Commander Forged Alliance/Game.prefs` (`~/.local/share/...` when `XDG_DATA_HOME` is not set), unless the game is started with `/prefs <file>`.

## How it works

- Displays and their modes come from SDL3 (`platform::window::ListDisplays`, `ListDisplayModes`, `src/platform/sdl/WindowSdl.cpp`).
- Full screen without a mode of its own (Borderless window, or a resolution equal to the display's) is the window system's borderless full screen (`SDL_SetWindowFullscreen` with no mode). It covers the display on Wayland as well, where a program can't place its windows. Direct3D 9 keeps its exclusive full screen, and two heads (Secondary Adapter) keep their borderless frames placed on each display.
- Where the display's mode is switched, SDL has to remember the desktop's: `dependencies/patches/sdl3_3_4_18_scfa_leave_own_mode.md`.
- A window size in the profile larger than all displays together is not taken; the window opens as on a first start.
- A full-screen head does not follow the frame's size by itself, so after the window system sizes the frame the head and the viewport are given its client size (`moho::APP_FitFullscreenHeadToFrame`).
- `scfa::gal::AdapterChoice` tells the renderers whether `/adapter` chose the card (`DeviceContext::mAdapter` is 0 when it did not) or which card the option names.

## Game Mode on macOS

While Game Mode is on, macOS gives the game the CPU and the GPU before background tasks ([Apple: Use Game Mode](https://support.apple.com/en-us/105118)). It turns on by itself on a Mac with Apple silicon when both hold:

- **The program is an app bundle that declares itself a game.** The build makes `scfa_client.app`. Its [`Info.plist`](../../tools/release/macos/Info.plist.in), the packaged app's too, sets a games category (`LSApplicationCategoryType`) and [`LSSupportsGameMode`](https://developer.apple.com/documentation/bundleresources/information-property-list/lssupportsgamemode), Apple's key for it since macOS 26.
- **The game covers the display**: Borderless window or a full-screen resolution. In a window Game Mode stays off.

Measured on macOS 27.2.1 (Apple M4) with a small SDL3 program that opens its window as the game does, for 3 to 8 seconds each, reading `gamepolicyctl game-mode status` (part of Xcode) several times a second and the `gamepolicyd` lines of the system log (`Game mode status is now on`):

| Program | Window | Game Mode |
|---|---|---|
| bare executable | borderless full screen | off |
| bare executable with this `Info.plist` embedded by the linker, signed or not | borderless full screen | off |
| app bundle without the two keys, or in the category Utilities | borderless full screen | off |
| app bundle in a games category with `LSSupportsGameMode` false | borderless full screen | off |
| app bundle with only `LSSupportsGameMode`, or only a games category | borderless full screen | **on** |
| app bundle with both, started directly, by a link to its program or by `open` | borderless full screen | **on** |
| app bundle with both | full screen without a Space of its own, at a lower resolution, or a borderless window of the display's size | **on** |
| app bundle with both | window | off |

What Game Mode changes in the game's frame rate was not measured.

### The bundle in the build folder

- **Start:** `scfa_client` in the build folder is a link to the program in the bundle, so starting either one works.
- **Icon and name:** the Dock shows the game's icon and the menu bar its name. The packaged app takes both from the same files ([MACOS.md](MACOS.md)).
- **What the game reads** beside its program (`scfa/`, `scfa-lua.nx2`, `libMoltenVK.dylib`, `libdxcompiler.dylib`, `server`, `faf-uid`) stays in the build folder, and the bundle links to it.
- **What the game writes** (`scfa_diag.log`, `scfa_crash_*`, `replay_keyframes/`) goes to the folder that holds the bundle ([ProgramFolder.h](../../src/platform/ProgramFolder.h)). Nobody looks for a crash report inside a bundle, and a file added there breaks its signature. The packaged app writes its reports to `~/Library/Logs/scfa-re` and keyframes to the temporary folder.
- **Signature:** the program keeps the one the linker gives it, but the bundle is not sealed, because its links lead out of it. So `codesign --verify` reports missing resources, and `codesign --verify --strict` refuses the links (`invalid destination for symbolic link in bundle`). The packaged app has no such link and is sealed ([ScfaMacosApp.cmake](../../cmake/ScfaMacosApp.cmake)).

Measured on macOS 27.3.1 with a small bundle of the same form: the shell and `open` start it, its signature is valid to the system while it runs, and its crash report names the bundle.

`tests/shell/MacGameModeTests.cpp` (`scfa test dev -R mac_game_mode` in a build with the client) reads the built bundle and checks that Borderless window covers the display. Before changing the bundle, its keys or the full-screen call, repeat the measurement for the new form, then change this section and the test with it.
