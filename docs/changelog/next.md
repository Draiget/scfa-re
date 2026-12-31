<!-- Made by tools/docs/changelog.py from data/next.json: change that file, then run `changelog.py render`. -->

# scfa-re: not released yet

On master, in no release yet. Last change 2026-12-31 · up to [`e37e29c`](https://github.com/Draiget/scfa-re/commit/e37e29ca7d8b7839a0133c864b9e786ffec121f9) · changes since [2026.12.007](2026.12.007.md) · [every commit](https://github.com/Draiget/scfa-re/compare/2026.12.007...master)

<img src="badges/new.svg" alt="New" height="18" align="absmiddle"> 1 &nbsp; <img src="badges/faster.svg" alt="Faster" height="18" align="absmiddle"> 4 &nbsp; <img src="badges/fixed.svg" alt="Fixed" height="18" align="absmiddle"> 1

## Speed

- <img src="badges/faster.svg" alt="Faster" height="18" align="absmiddle"> Large battles run a little faster. <a href="https://github.com/Draiget/scfa-re/commit/bc8bab472" title="Commit bc8bab4"><img src="badges/commit.svg" alt="commit bc8bab4" height="14" align="absmiddle"></a>
- <img src="badges/faster.svg" alt="Faster" height="18" align="absmiddle"> Games with AI players that use many scripts simulate a little faster. <a href="https://github.com/Draiget/scfa-re/commit/dfdbc6bbf" title="Commit dfdbc6b"><img src="badges/commit.svg" alt="commit dfdbc6b" height="14" align="absmiddle"></a>
- <img src="badges/faster.svg" alt="Faster" height="18" align="absmiddle"> Giving a patrol order to a large group of units no longer causes a long pause. <a href="https://github.com/Draiget/scfa-re/commit/26a6f1764" title="Commit 26a6f17"><img src="badges/commit.svg" alt="commit 26a6f17" height="14" align="absmiddle"></a>
- <img src="badges/faster.svg" alt="Faster" height="18" align="absmiddle"> On a Linux server or PC with every core busy, the short pause a few times a minute that came with cleaning up script memory is smaller. <a href="https://github.com/Draiget/scfa-re/commit/72d3c7c1c" title="Commit 72d3c7c"><img src="badges/commit.svg" alt="commit 72d3c7c" height="14" align="absmiddle"></a>

## Interface

- <img src="badges/fixed.svg" alt="Fixed" height="18" align="absmiddle"> The launcher's music plays on through the background battle, Skirmish and the lobbies, dialogs match the chosen theme, and closing a lobby returns to the launcher. [#1421](https://github.com/Draiget/scfa-re/pull/1421) <a href="https://github.com/Draiget/scfa-re/commit/7934a3281" title="Commit 7934a32"><img src="badges/commit.svg" alt="commit 7934a32" height="14" align="absmiddle"></a>

## Lua API and mods

- <img src="badges/new.svg" alt="New" height="18" align="absmiddle"> **2 new Lua functions** for mods and interface scripts: `ScfaAudio_KeepLauncherMusicOnExit`, `ScfaAudio_SetLauncherMusic`. [What each one does](https://github.com/Draiget/scfa-re/blob/master/docs/reference/lua-added.md).

[All versions](README.md)
