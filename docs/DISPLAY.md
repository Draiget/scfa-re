# Display, full screen and graphics card

Where the game window goes, how it fills the screen, and which graphics card draws it (issue #566). Everything here is drawing only; the simulation, replays and desync checks are unaffected.

## Options (Options > Video)

| Option | Values | Applies |
|---|---|---|
| **Display** (`display_monitor`) | Automatic (the display the window is on), or a display by number, name and size | at once; the game moves to that display, in the mode it has |
| **Primary Adapter** (`primary_adapter`) | Windowed; **Borderless window** (full screen at the display's own resolution, no mode change); or a resolution of the chosen display (full screen: the display switches to that mode; on macOS only the 3D picture has that size, and the old default key is Borderless window with one head, see [macOS](#macos-the-display-keeps-its-mode)) | at once |
| **Graphics card** (`graphics_adapter`) | Automatic, or a card by name | after a restart |

- **Alt+Enter** switches between a window and full screen on every renderer. Leaving full screen remembers its mode; going back takes it, or Borderless window the first time. While the menus are in a window by Windowed Menu & Lobby, it goes to the profile's own mode. The choice is saved in the profile.
- A new profile starts in a **borderless window** at the display's own resolution. FAF's and the original game's default, 1024x768 full screen, changed the display's mode; profiles that already hold a mode keep it, the old default among them: on macOS it counts as Borderless window (next line). The original game's exe, started with a profile that holds Borderless window, does not know the value and falls back to its own full-screen default.
- On macOS, where the display keeps its mode, the old default key `1024,768,60` means **Borderless window** at the display's own size where this start runs on one head, from wherever it comes: the kept profile value, the options screen, Alt+Enter, Windowed Menu & Lobby, or the `SC_PrimaryAdapter` console command. One head is the heads this start made, everywhere the key is read: startup decides them from the kept texts (a second head only for a full-screen size with a second adapter kept, so a windowed or borderless start has one head even with a second adapter kept), and nothing made afterwards changes the count. Nothing is rewritten: the profile keeps holding the key, and Apply keeps it. With two heads the key stands as that size, as before. In the Primary Adapter list the real 1024x768 keeps its own row under `1024,768,0` where the old key means Borderless window, and the old key gets its own row only where the profile holds it, labelled `Borderless window (old default)`, so a profile holding it shows as what it does. Only that exact key: `1024,768,0` asks for the 1024x768 picture there.
- A new **window** has a client area of **1920x1080** (`src/moho/app/DefaultSize.h`), or what fits on the display with its border and title, but never less than 1024x768. A full screen is the display's own size, and 1920x1080 only where no display is known. On a Retina display the window is up to 1920x1080 points, so it is as large to the eye as on another display. `/fullscreen` still takes sizes down to 1024x768.
- The resolution list is the chosen display's (or the one the window is on), from the window system, on Direct3D 11, 12 and Vulkan. Direct3D 9 and 10 keep their adapter's own list, as their exclusive full screen takes only a mode the adapter lists. On Vulkan the list used to hold only Windowed, so once a player chose Windowed, full screen could not be chosen again.
- **Graphics card, Automatic:** on Vulkan a discrete card is taken before an integrated one. Before this change Vulkan took the first card the system listed whenever it could draw, which on a laptop with two GPUs is often the integrated one. On Direct3D 11 and 12 (Windows) Automatic is the card DXGI ranks as the high-performance one (Windows 10 1803 and later; the log names it, `dxgi: DXGI's high-performance adapter is ...`). Before this change it was the first card DXGI listed, the one Windows' own graphics setting for the program gives the game, which on a laptop with two GPUs is often the integrated one. Without that ranking, as on older Windows, it is still the first card listed. To keep the integrated card, choose it by name. A card chosen by name holds for every renderer; when it is missing the renderer chooses as for Automatic. The game's log names the card in use (`Vulkan: device created on '...'`).
- **Linux laptops with two GPUs:** on Vulkan the log lists every card the system offers (`Vulkan: graphics card <n>: ...`), and whether each can draw to the game's window. When the dedicated card is not in that list, the game can't pick it: its Vulkan driver isn't installed, or isn't offered to the game. `vulkaninfo --summary` shows the same list outside the game. Starting the game (or the client that starts it) with `__NV_PRIME_RENDER_OFFLOAD=1 __VK_LAYER_NV_optimus=NVIDIA_only` (NVIDIA's own driver) or `DRI_PRIME=1` (Mesa drivers) makes the system offer the dedicated card first. These work with builds from before this change too, which took the first card listed.

## macOS: the display keeps its mode

The game sets no resolution and no refresh rate on macOS. A mode there belongs to the player and to every program on the display, and SDL gives a window with a mode of its own no full-screen space, so the desktop can't be reached beside it ([#876](https://github.com/Draiget/scfa-re/issues/876)). Apple's guidelines ask games [not to change it](https://developer.apple.com/design/human-interface-guidelines/going-full-screen).

- Full screen on one display is a space of its own (two heads, `/dualhead`, stay borderless windows), at the display's size and rate. Cmd+Tab, Mission Control and the other spaces work as beside any program. When the player gives the display another size, or moves the space to another display, the picture follows. A mode or display chosen while the space opens or closes applies once it has.
- The green button, Ctrl+Cmd+F and the Window menu work as Option+Enter: the game's mode follows the window (`src/moho/app/FrameFollow.h`), and the window comes back at the size and place it had (after a start in full screen, at the saved ones). A saved window size over the display's, which earlier versions wrote after such a full screen, is cut to it. The frame keeps its border and size box in full screen, as the system refuses Ctrl+Cmd+F to a window without them.
- A resolution in Primary Adapter or `/fullscreen` is the size of the **3D picture** (the old default key excepted, above). One factor for both sides keeps the display's shape: the picture has about as many pixels as the size chosen, at least half of each side of the display. `/fullscreen 1024 768` gives 1920x1080 on a 3840x2160 display, and so does the key `1024,768,0`; the key `1024,768,60` with one head gives the whole display instead (above).
- **Render resolution** applies to that picture: 75 % of a 2560x1440 picture. On Automatic the smaller of the two is drawn.
- The interface is drawn at the display's size, sharp, and so smaller than on a display switched to a low resolution. UI Scale, or matching the display's scale, sets its size.
- The list has each size once, without a refresh rate: frames follow the display's present one.
- The size the display has now is always in the list, also when macOS lists no such mode, as with one that BetterDisplay or a virtual display makes. The list is made anew when a display or its mode changes while the game runs, and, with Display on Automatic, when the main window moves to another display. A size chosen on the open options screen but not applied yet stays listed through such a rebuild until it is applied or the dialog is cancelled; nothing is saved by a rebuild. The resolution the profile holds stays in it, on every system, the old default key among them: on macOS with one head it is listed as `Borderless window (old default)`, beside the real 1024x768 (above).

`tests/platform/DisplayModeRuleTests.cpp` fails when other code gives a display a mode, or when `SetFullscreenMode` could on macOS. On Windows and Linux a resolution below the display's still switches it ([#879](https://github.com/Draiget/scfa-re/issues/879)); the mode comes back when the window leaves full screen.

## Command line

| Switch | Does |
|---|---|
| `/windowed <w> <h>` | a window of that client size (pixels) |
| `/fullscreen <w> <h>` | full screen at that size; on macOS a 3D picture of that size on the whole display |
| `/borderless` | full screen at the display's own resolution, no mode change |
| `/monitor <n>` (or `/display <n>`) | display `n`, counted from 1 in the Display option's order: full screen goes there; a window without `/position` opens centred on it |
| `/position <x> <y>` | a window's frame position in screen coordinates; for full screen, the display that holds the point (when `/monitor` is not given) |
| `/adapter <n>` | the graphics card by its index in the renderer's own list; overrides the Graphics card option |

A switch that sets the mode (`/windowed`, `/fullscreen`, `/borderless`) shows as "Command line override" in Primary Adapter; Alt+Enter still switches, for that session only. Reset under an override keeps the profile's saved mode on macOS.

Console: `SC_Display <n>` does what the Display option does; `SC_PrimaryAdapter borderless|windowed|<w>,<h>,<hz>` what Primary Adapter does. On macOS with one head the key `1024,768,60` is Borderless window at the console as everywhere (above), so that size cannot be asked for by that key there; `SC_PrimaryAdapter 1024,768,0` still asks for the 1024x768 picture, and `/fullscreen 1024 768` at startup still gives it.

## Where the settings are kept

The options are in `Game.prefs`: on Windows `%LOCALAPPDATA%\Gas Powered Games\Supreme Commander Forged Alliance\Game.prefs`, on Linux `$XDG_DATA_HOME/Gas Powered Games/Supreme Commander Forged Alliance/Game.prefs` (`~/.local/share/...` when `XDG_DATA_HOME` is not set), unless the game is started with `/prefs <file>`.

## How it works

- Displays and their modes come from SDL3 (`platform::window::ListDisplays`, `ListDisplayModes`, `src/platform/sdl/WindowSdl.cpp`).
- Full screen without a mode of its own (Borderless window, or a resolution equal to the display's) is the window system's borderless full screen (`SDL_SetWindowFullscreen` with no mode). It covers the display on Wayland as well, where a program can't place its windows. Direct3D 9 keeps its exclusive full screen, and two heads (Secondary Adapter) keep their borderless frames placed on each display.
- A full-screen head does not follow the frame's size by itself, so after the window system sizes the frame the head and the viewport are given its client size (`moho::APP_FitFullscreenHeadToFrame`). On macOS the same call follows the display afterwards (`WSupComFrame::ApplyPendingResize`).
- `scfa::gal::AdapterChoice` tells the renderers whether `/adapter` chose the card (`DeviceContext::mAdapter` is 0 when it did not) or which card the option names.
