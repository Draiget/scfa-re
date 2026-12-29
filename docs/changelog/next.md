<!-- Made by tools/docs/changelog.py from data/next.json: change that file, then run `changelog.py render`. -->

# scfa-re: not released yet

On master, in no release yet. Last change 2026-12-29 · up to [`136141b`](https://github.com/Draiget/scfa-re/commit/136141b81874f6425678083fcbd8e162912f1ab5) · changes since [2026.12.006](2026.12.006.md) · [every commit](https://github.com/Draiget/scfa-re/compare/2026.12.006...master)

<img src="badges/new.svg" alt="New" height="18" align="absmiddle"> 10 &nbsp; <img src="badges/faster.svg" alt="Faster" height="18" align="absmiddle"> 16 &nbsp; <img src="badges/fixed.svg" alt="Fixed" height="18" align="absmiddle"> 18

## Speed

- <img src="badges/faster.svg" alt="Faster" height="18" align="absmiddle"> Snow on units and buildings costs less graphics card time at high resolutions and looks the same. <a href="https://github.com/Draiget/scfa-re/commit/537dd1452" title="Commit 537dd14"><img src="badges/commit.svg" alt="commit 537dd14" height="14" align="absmiddle"></a>
- <img src="badges/faster.svg" alt="Faster" height="18" align="absmiddle"> Snow on the ground costs less graphics card time and looks the same. <a href="https://github.com/Draiget/scfa-re/commit/cd70aeec9" title="Commit cd70aee"><img src="badges/commit.svg" alt="commit cd70aee" height="14" align="absmiddle"></a>
- <img src="badges/faster.svg" alt="Faster" height="18" align="absmiddle"> Grass costs less graphics card time at high resolutions and looks the same. <a href="https://github.com/Draiget/scfa-re/commit/b654cb4fa" title="Commit b654cb4"><img src="badges/commit.svg" alt="commit b654cb4" height="14" align="absmiddle"></a>
- <img src="badges/faster.svg" alt="Faster" height="18" align="absmiddle"> Ray-traced ambient light and bounce light cost the graphics card less, with the same picture. <a href="https://github.com/Draiget/scfa-re/commit/c79d43f58" title="Commit c79d43f"><img src="badges/commit.svg" alt="commit c79d43f" height="14" align="absmiddle"></a>
- <img src="badges/faster.svg" alt="Faster" height="18" align="absmiddle"> Heat haze and HDR cost the graphics card less at high resolutions, with the same picture. <a href="https://github.com/Draiget/scfa-re/commit/6c570792a" title="Commit 6c57079"><img src="badges/commit.svg" alt="commit 6c57079" height="14" align="absmiddle"></a>
- <img src="badges/faster.svg" alt="Faster" height="18" align="absmiddle"> Dynamic Lights cost next to nothing while no light is in view, and less in battle on slower cards. <a href="https://github.com/Draiget/scfa-re/commit/7b2869075" title="Commit 7b28690"><img src="badges/commit.svg" alt="commit 7b28690" height="14" align="absmiddle"></a>
- <img src="badges/faster.svg" alt="Faster" height="18" align="absmiddle"> On a PC with a full processor, the picture stutters less while craters are sorted. <a href="https://github.com/Draiget/scfa-re/commit/7107cdabd" title="Commit 7107cda"><img src="badges/commit.svg" alt="commit 7107cda" height="14" align="absmiddle"></a>
- <img src="badges/faster.svg" alt="Faster" height="18" align="absmiddle"> The 32-bit Windows game needs about a tenth less processor time to calculate a battle. <a href="https://github.com/Draiget/scfa-re/commit/b692e3ab9" title="Commit b692e3a"><img src="badges/commit.svg" alt="commit b692e3a" height="14" align="absmiddle"></a>
- <img src="badges/faster.svg" alt="Faster" height="18" align="absmiddle"> Fog and haze cost a little less on graphics cards with ray tracing and look the same. <a href="https://github.com/Draiget/scfa-re/commit/aa70a6572" title="Commit aa70a65"><img src="badges/commit.svg" alt="commit aa70a65" height="14" align="absmiddle"></a>
- <img src="badges/faster.svg" alt="Faster" height="18" align="absmiddle"> Clouds and their shadows cost less graphics card time. <a href="https://github.com/Draiget/scfa-re/commit/d3f802fdc" title="Commit d3f802f"><img src="badges/commit.svg" alt="commit d3f802f" height="14" align="absmiddle"></a>
- <img src="badges/faster.svg" alt="Faster" height="18" align="absmiddle"> Views with clouds in the sky cost a little less graphics card time. <a href="https://github.com/Draiget/scfa-re/commit/d176fef75" title="Commit d176fef"><img src="badges/commit.svg" alt="commit d176fef" height="14" align="absmiddle"></a>
- <img src="badges/faster.svg" alt="Faster" height="18" align="absmiddle"> Deep water costs less on slower graphics cards while no ship or unit is in it. <a href="https://github.com/Draiget/scfa-re/commit/aac50136c" title="Commit aac5013"><img src="badges/commit.svg" alt="commit aac5013" height="14" align="absmiddle"></a>
- <img src="badges/faster.svg" alt="Faster" height="18" align="absmiddle"> Smoothing edges with FXAA costs a little less on slower graphics cards and looks the same. <a href="https://github.com/Draiget/scfa-re/commit/6ff31b139" title="Commit 6ff31b1"><img src="badges/commit.svg" alt="commit 6ff31b1" height="14" align="absmiddle"></a>
- <img src="badges/faster.svg" alt="Faster" height="18" align="absmiddle"> Fog of war costs less when many units stand on one spot. [#1342](https://github.com/Draiget/scfa-re/pull/1342) <a href="https://github.com/Draiget/scfa-re/commit/a39c6884b" title="Commit a39c688"><img src="badges/commit.svg" alt="commit a39c688" height="14" align="absmiddle"></a>
- <img src="badges/faster.svg" alt="Faster" height="18" align="absmiddle"> Snow costs the graphics card less when Modern lighting is off. [#1352](https://github.com/Draiget/scfa-re/pull/1352) <a href="https://github.com/Draiget/scfa-re/commit/02342017a" title="Commit 0234201"><img src="badges/commit.svg" alt="commit 0234201" height="14" align="absmiddle"></a>
- <img src="badges/faster.svg" alt="Faster" height="18" align="absmiddle"> Long games run a little smoother: old marks on the ground no longer cost time every tick. [#1348](https://github.com/Draiget/scfa-re/pull/1348) <a href="https://github.com/Draiget/scfa-re/commit/136141b81" title="Commit 136141b"><img src="badges/commit.svg" alt="commit 136141b" height="14" align="absmiddle"></a>

## Gameplay

- <img src="badges/fixed.svg" alt="Fixed" height="18" align="absmiddle"> Saving twice in quick succession no longer loses the first save or writes an incomplete one. [#1336](https://github.com/Draiget/scfa-re/pull/1336) <a href="https://github.com/Draiget/scfa-re/commit/666dfd056" title="Commit 666dfd0"><img src="badges/commit.svg" alt="commit 666dfd0" height="14" align="absmiddle"></a>

## Interface

- <img src="badges/fixed.svg" alt="Fixed" height="18" align="absmiddle"> Bold text in the launcher is spaced correctly on Linux and macOS. [#893](https://github.com/Draiget/scfa-re/pull/893) <a href="https://github.com/Draiget/scfa-re/commit/4bf5480e1" title="Commit 4bf5480"><img src="badges/commit.svg" alt="commit 4bf5480" height="14" align="absmiddle"></a>
- <img src="badges/fixed.svg" alt="Fixed" height="18" align="absmiddle"> A drag is no longer cut off when another part of the interface closes. [#1269](https://github.com/Draiget/scfa-re/pull/1269) <a href="https://github.com/Draiget/scfa-re/commit/06ede008e" title="Commit 06ede00"><img src="badges/commit.svg" alt="commit 06ede00" height="14" align="absmiddle"></a>
- <img src="badges/fixed.svg" alt="Fixed" height="18" align="absmiddle"> Keys and mouse buttons no longer stick when you press several quickly or change the keyboard layout. <a href="https://github.com/Draiget/scfa-re/commit/5a2e9bf60" title="Commit 5a2e9bf"><img src="badges/commit.svg" alt="commit 5a2e9bf" height="14" align="absmiddle"></a>
- <img src="badges/fixed.svg" alt="Fixed" height="18" align="absmiddle"> Slow touchpad scrolling works, and text fields no longer lose their first letter after a hotkey. <a href="https://github.com/Draiget/scfa-re/commit/e037e5f0b" title="Commit e037e5f"><img src="badges/commit.svg" alt="commit e037e5f" height="14" align="absmiddle"></a>
- <img src="badges/fixed.svg" alt="Fixed" height="18" align="absmiddle"> On Linux and Mac, the mouse no longer stays caught when the system is slow to let it go after a camera drag. <a href="https://github.com/Draiget/scfa-re/commit/49db72e9a" title="Commit 49db72e"><img src="badges/commit.svg" alt="commit 49db72e" height="14" align="absmiddle"></a>

## Launcher

- <img src="badges/new.svg" alt="New" height="18" align="absmiddle"> When a match is found, the launcher chimes three times, comes forward if it can and flashes in the taskbar. [#784](https://github.com/Draiget/scfa-re/pull/784) <a href="https://github.com/Draiget/scfa-re/commit/e48a35b3a" title="Commit e48a35b"><img src="badges/commit.svg" alt="commit e48a35b" height="14" align="absmiddle"></a>
- <img src="badges/new.svg" alt="New" height="18" align="absmiddle"> Joining a game with a join code from the list of server games works now. [#853](https://github.com/Draiget/scfa-re/pull/853) <a href="https://github.com/Draiget/scfa-re/commit/805ee23b2" title="Commit 805ee23"><img src="badges/commit.svg" alt="commit 805ee23" height="14" align="absmiddle"></a>
- <img src="badges/fixed.svg" alt="Fixed" height="18" align="absmiddle"> The launcher now notices when a phone finishes downloading the app after the download was interrupted and resumed. [#1065](https://github.com/Draiget/scfa-re/pull/1065) <a href="https://github.com/Draiget/scfa-re/commit/5bd8dc89f" title="Commit 5bd8dc8"><img src="badges/commit.svg" alt="commit 5bd8dc8" height="14" align="absmiddle"></a>
- <img src="badges/fixed.svg" alt="Fixed" height="18" align="absmiddle"> A game hosted On my PC no longer claims that players can join while another router is in the way. [#802](https://github.com/Draiget/scfa-re/pull/802) <a href="https://github.com/Draiget/scfa-re/commit/302bfa45c" title="Commit 302bfa4"><img src="badges/commit.svg" alt="commit 302bfa4" height="14" align="absmiddle"></a>
- <img src="badges/fixed.svg" alt="Fixed" height="18" align="absmiddle"> On Linux you can host a game on your own PC with the downloaded package, and "On my PC" no longer shows up where it cannot work. [#830](https://github.com/Draiget/scfa-re/pull/830) <a href="https://github.com/Draiget/scfa-re/commit/c06a071b6" title="Commit c06a071"><img src="badges/commit.svg" alt="commit c06a071" height="14" align="absmiddle"></a>

## Replays

- <img src="badges/new.svg" alt="New" height="18" align="absmiddle"> At the end of a replay a panel says that it has ended and lets you watch it again or leave. [#897](https://github.com/Draiget/scfa-re/pull/897) <a href="https://github.com/Draiget/scfa-re/commit/0522eb3f8" title="Commit 0522eb3"><img src="badges/commit.svg" alt="commit 0522eb3" height="14" align="absmiddle"></a>

## Graphics

- <img src="badges/new.svg" alt="New" height="18" align="absmiddle"> Modern lighting now lights trees and rocks too, and the ground shows its cracks and hollows. <a href="https://github.com/Draiget/scfa-re/commit/dc1d2d617" title="Commit dc1d2d6"><img src="badges/commit.svg" alt="commit dc1d2d6" height="14" align="absmiddle"></a>
- <img src="badges/new.svg" alt="New" height="18" align="absmiddle"> With modern lighting, water darkens with depth, shows units below as shapes, mirrors ships, and has smaller waves. <a href="https://github.com/Draiget/scfa-re/commit/91705adc8" title="Commit 91705ad"><img src="badges/commit.svg" alt="commit 91705ad" height="14" align="absmiddle"></a>
- <img src="badges/new.svg" alt="New" height="18" align="absmiddle"> Forests no longer vanish all at once when you zoom out; the last trees go one after another. <a href="https://github.com/Draiget/scfa-re/commit/08024499a" title="Commit 0802449"><img src="badges/commit.svg" alt="commit 0802449" height="14" align="absmiddle"></a>
- <img src="badges/fixed.svg" alt="Fixed" height="18" align="absmiddle"> Dynamic Lights: Aeon disruptor and quantum shots and more Seraphim cannons now light the ground around them. <a href="https://github.com/Draiget/scfa-re/commit/cad40bc3e" title="Commit cad40bc"><img src="badges/commit.svg" alt="commit cad40bc" height="14" align="absmiddle"></a>
- <img src="badges/fixed.svg" alt="Fixed" height="18" align="absmiddle"> Ground depth: hillsides and rock faces show their cracks and ripples instead of looking smeared. <a href="https://github.com/Draiget/scfa-re/commit/7008bc2f5" title="Commit 7008bc2"><img src="badges/commit.svg" alt="commit 7008bc2" height="14" align="absmiddle"></a>
- <img src="badges/fixed.svg" alt="Fixed" height="18" align="absmiddle"> Snow: trees, rocks and grass turn white with the ground, and units keep their shape and team colours. <a href="https://github.com/Draiget/scfa-re/commit/e07feef1f" title="Commit e07feef"><img src="badges/commit.svg" alt="commit e07feef" height="14" align="absmiddle"></a>
- <img src="badges/fixed.svg" alt="Fixed" height="18" align="absmiddle"> The 3D view on a second display is drawn at the size that Render resolution asks for. [#1193](https://github.com/Draiget/scfa-re/pull/1193) <a href="https://github.com/Draiget/scfa-re/commit/f5d02ea91" title="Commit f5d02ea"><img src="badges/commit.svg" alt="commit f5d02ea" height="14" align="absmiddle"></a>

## Network

- <img src="badges/new.svg" alt="New" height="18" align="absmiddle"> Games you host on your own PC can now be joined on most home networks without router settings. [#802](https://github.com/Draiget/scfa-re/pull/802) <a href="https://github.com/Draiget/scfa-re/commit/ed07e0816" title="Commit ed07e08"><img src="badges/commit.svg" alt="commit ed07e08" height="14" align="absmiddle"></a>
- <img src="badges/fixed.svg" alt="Fixed" height="18" align="absmiddle"> On a game server, groups of gunships are drawn closer to where they really are. <a href="https://github.com/Draiget/scfa-re/commit/973294729" title="Commit 9732947"><img src="badges/commit.svg" alt="commit 9732947" height="14" align="absmiddle"></a>

## Linux, macOS and Android

- <img src="badges/new.svg" alt="New" height="18" align="absmiddle"> The launcher, the lobby, the options, the in-game windows and the Android app are now available in nine more languages, and the Android app has a language picker. [#1334](https://github.com/Draiget/scfa-re/pull/1334) <a href="https://github.com/Draiget/scfa-re/commit/b020c60ae" title="Commit b020c60"><img src="badges/commit.svg" alt="commit b020c60" height="14" align="absmiddle"></a>
- <img src="badges/fixed.svg" alt="Fixed" height="18" align="absmiddle"> Generated maps now show up on Android phones with 16 KB memory pages. <a href="https://github.com/Draiget/scfa-re/commit/71fbd832e" title="Commit 71fbd83"><img src="badges/commit.svg" alt="commit 71fbd83" height="14" align="absmiddle"></a>
- <img src="badges/fixed.svg" alt="Fixed" height="18" align="absmiddle"> On Linux, the download now has the pictures of the Remastered UI look, so the option changes the interface. [#898](https://github.com/Draiget/scfa-re/pull/898) <a href="https://github.com/Draiget/scfa-re/commit/139e31e23" title="Commit 139e31e"><img src="badges/commit.svg" alt="commit 139e31e" height="14" align="absmiddle"></a>

## Lua API and mods

- <img src="badges/new.svg" alt="New" height="18" align="absmiddle"> **7 new Lua functions** for mods and interface scripts: `FafOnline_BringToFront`, `FafOnline_CanHostServerGame`, `FafOnline_MakeRoom`, `FafOnline_Room`, `FafOnline_RoomDo`, `ScfaAndroid_SetAppLanguage`, `ScfaAndroid_StartupLanguage`. [What each one does](https://github.com/Draiget/scfa-re/blob/master/docs/reference/lua-added.md).

## Other changes

- <img src="badges/new.svg" alt="New" height="18" align="absmiddle"> The Frametime slider is gone; the frame rate limit alone sets the frame rate, following your display by default. <a href="https://github.com/Draiget/scfa-re/commit/1839c7c1a" title="Commit 1839c7c"><img src="badges/commit.svg" alt="commit 1839c7c" height="14" align="absmiddle"></a>
- <img src="badges/fixed.svg" alt="Fixed" height="18" align="absmiddle"> On a Mac, the window can no longer be dragged too small, and the mouse lock works on Retina displays. <a href="https://github.com/Draiget/scfa-re/commit/f5f9a1fa0" title="Commit f5f9a1f"><img src="badges/commit.svg" alt="commit f5f9a1f" height="14" align="absmiddle"></a>
- <img src="badges/fixed.svg" alt="Fixed" height="18" align="absmiddle"> The game's process no longer stays behind now and then after you quit. <a href="https://github.com/Draiget/scfa-re/commit/896a15aab" title="Commit 896a15a"><img src="badges/commit.svg" alt="commit 896a15a" height="14" align="absmiddle"></a>

[All versions](README.md)
