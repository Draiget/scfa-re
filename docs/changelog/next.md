<!-- Made by tools/docs/changelog.py from data/next.json: change that file, then run `changelog.py render`. -->

# scfa-re: not released yet

On master, in no release yet. Last change 2026-12-25 · up to [`9131880`](https://github.com/Draiget/scfa-re/commit/9131880f8850c7c7e47c1b8865f9a68f1b248fbc) · changes since [2026.12.005](2026.12.005.md) · [every commit](https://github.com/Draiget/scfa-re/compare/2026.12.005...master)

<img src="badges/new.svg" alt="New" height="18" align="absmiddle"> 1 &nbsp; <img src="badges/faster.svg" alt="Faster" height="18" align="absmiddle"> 2 &nbsp; <img src="badges/fixed.svg" alt="Fixed" height="18" align="absmiddle"> 1

## Speed

- <img src="badges/faster.svg" alt="Faster" height="18" align="absmiddle"> With the network graph open, the windows around it cost the graphics card less to draw. <a href="https://github.com/Draiget/scfa-re/commit/11ca65f4d" title="Commit 11ca65f"><img src="badges/commit.svg" alt="commit 11ca65f" height="14" align="absmiddle"></a>
- <img src="badges/faster.svg" alt="Faster" height="18" align="absmiddle"> With hundreds of maps or mods the menu no longer stops for seconds the first time it lists them after a start of the PC. [#1152](https://github.com/Draiget/scfa-re/pull/1152) <a href="https://github.com/Draiget/scfa-re/commit/e57af1140" title="Commit e57af11"><img src="badges/commit.svg" alt="commit e57af11" height="14" align="absmiddle"></a>

## Crash and desync reports

- <img src="badges/fixed.svg" alt="Fixed" height="18" align="absmiddle"> The game no longer crashes when it sends a report while its log folder holds a file with an unusual name. <a href="https://github.com/Draiget/scfa-re/commit/2f7470d39" title="Commit 2f7470d"><img src="badges/commit.svg" alt="commit 2f7470d" height="14" align="absmiddle"></a>

## Lua API and mods

- <img src="badges/new.svg" alt="New" height="18" align="absmiddle"> **1 new Lua function** for mods and interface scripts: `CMauiControl:SetDrawApart`. [What each one does](https://github.com/Draiget/scfa-re/blob/master/docs/reference/lua-added.md).

[All versions](README.md)
