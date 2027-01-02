<!-- Made by tools/docs/changelog.py from data/next.json: change that file, then run `changelog.py render`. -->

# scfa-re: not released yet

On master, in no release yet. Last change 2027-01-02 · up to [`91885d3`](https://github.com/Draiget/scfa-re/commit/91885d3241a14565d476e58afe305f4bd4c90135) · changes since [2027.01.001](2027.01.001.md) · [every commit](https://github.com/Draiget/scfa-re/compare/2027.01.001...master)

<img src="badges/new.svg" alt="New" height="18" align="absmiddle"> 12 &nbsp; <img src="badges/fixed.svg" alt="Fixed" height="18" align="absmiddle"> 10

## Interface

- <img src="badges/new.svg" alt="New" height="18" align="absmiddle"> Graphics options now have one row per effect: HDR bloom sits under HDR lighting, and ray tracing is set per effect. <a href="https://github.com/Draiget/scfa-re/commit/7294bb43a" title="Commit 7294bb4"><img src="badges/commit.svg" alt="commit 7294bb4" height="14" align="absmiddle"></a>
- <img src="badges/new.svg" alt="New" height="18" align="absmiddle"> The choices in Options are in the player's language everywhere, not half in English. <a href="https://github.com/Draiget/scfa-re/commit/8b8282371" title="Commit 8b82823"><img src="badges/commit.svg" alt="commit 8b82823" height="14" align="absmiddle"></a>
- <img src="badges/new.svg" alt="New" height="18" align="absmiddle"> The chat shows friends, their games and a card for each player; FAF replays can be sorted by rating. <a href="https://github.com/Draiget/scfa-re/commit/7e952c8fa" title="Commit 7e952c8"><img src="badges/commit.svg" alt="commit 7e952c8" height="14" align="absmiddle"></a>
- <img src="badges/new.svg" alt="New" height="18" align="absmiddle"> The game room shows players, chat, map and options at once, and can look like the original game's lobby. <a href="https://github.com/Draiget/scfa-re/commit/f29e8059f" title="Commit f29e805"><img src="badges/commit.svg" alt="commit f29e805" height="14" align="absmiddle"></a>
- <img src="badges/new.svg" alt="New" height="18" align="absmiddle"> Options > Video has Display mode and Resolution as two options, in place of Primary Adapter. <a href="https://github.com/Draiget/scfa-re/commit/de047772b" title="Commit de04777"><img src="badges/commit.svg" alt="commit de04777" height="14" align="absmiddle"></a>
- <img src="badges/new.svg" alt="New" height="18" align="absmiddle"> On phones, no button or text of the game lies under the camera hole any more. <a href="https://github.com/Draiget/scfa-re/commit/96d5461de" title="Commit 96d5461"><img src="badges/commit.svg" alt="commit 96d5461" height="14" align="absmiddle"></a>
- <img src="badges/fixed.svg" alt="Fixed" height="18" align="absmiddle"> In the options of a running game, "Sharper near shadows" no longer shows On and Off the wrong way round. <a href="https://github.com/Draiget/scfa-re/commit/0dae2e63c" title="Commit 0dae2e6"><img src="badges/commit.svg" alt="commit 0dae2e6" height="14" align="absmiddle"></a>
- <img src="badges/fixed.svg" alt="Fixed" height="18" align="absmiddle"> Long words no longer stick out of the launcher's and the lobby's buttons, such as Reconnect in Russian. <a href="https://github.com/Draiget/scfa-re/commit/6c88172dc" title="Commit 6c88172"><img src="badges/commit.svg" alt="commit 6c88172" height="14" align="absmiddle"></a>
- <img src="badges/fixed.svg" alt="Fixed" height="18" align="absmiddle"> A long name in the performance and network panels is cut between letters, not through the middle of one. <a href="https://github.com/Draiget/scfa-re/commit/b687bdcaf" title="Commit b687bdc"><img src="badges/commit.svg" alt="commit b687bdc" height="14" align="absmiddle"></a>

## Launcher

- <img src="badges/fixed.svg" alt="Fixed" height="18" align="absmiddle"> Loading a lobby preset turns its mods on everywhere, so the mod list is right and the mods keep the settings saved in the preset. <a href="https://github.com/Draiget/scfa-re/commit/efc328ee0" title="Commit efc328e"><img src="badges/commit.svg" alt="commit efc328e" height="14" align="absmiddle"></a>
- <img src="badges/fixed.svg" alt="Fixed" height="18" align="absmiddle"> Joining a game that has already started ends at once with the reason, instead of after the check of the game files. <a href="https://github.com/Draiget/scfa-re/commit/7d04228d3" title="Commit 7d04228"><img src="badges/commit.svg" alt="commit 7d04228" height="14" align="absmiddle"></a>

## Graphics

- <img src="badges/new.svg" alt="New" height="18" align="absmiddle"> Units that come out of the water are wet and drip until they dry (Ultra preset, Options > Video). <img src="badges/commit.svg" alt="commit list" height="14" align="absmiddle"> [`9518f02`](https://github.com/Draiget/scfa-re/commit/9518f02f4), [`8f3f427`](https://github.com/Draiget/scfa-re/commit/8f3f42777)
- <img src="badges/new.svg" alt="New" height="18" align="absmiddle"> Rain, snow, storms and fog now come and go over about 25 seconds, and the sun glides to the hour you pick. <a href="https://github.com/Draiget/scfa-re/commit/a300d1967" title="Commit a300d19"><img src="badges/commit.svg" alt="commit a300d19" height="14" align="absmiddle"></a>
- <img src="badges/new.svg" alt="New" height="18" align="absmiddle"> The sun now shines in the sky with a glow round it, and the moon by night (Ultra preset, Options > Video). <img src="badges/commit.svg" alt="commit list" height="14" align="absmiddle"> [`4079194`](https://github.com/Draiget/scfa-re/commit/4079194df), [`8804557`](https://github.com/Draiget/scfa-re/commit/88045576b)
- <img src="badges/fixed.svg" alt="Fixed" height="18" align="absmiddle"> Build beams and explosions no longer turn the water round them into a disc of plain bright colour. <img src="badges/commit.svg" alt="commit list" height="14" align="absmiddle"> [`342831c`](https://github.com/Draiget/scfa-re/commit/342831c9f), [`aba97c7`](https://github.com/Draiget/scfa-re/commit/aba97c7ed)
- <img src="badges/fixed.svg" alt="Fixed" height="18" align="absmiddle"> Units and buildings next to many build beams keep their own colours instead of turning plain blue. <a href="https://github.com/Draiget/scfa-re/commit/bf04231a5" title="Commit bf04231"><img src="badges/commit.svg" alt="commit bf04231" height="14" align="absmiddle"></a>
- <img src="badges/fixed.svg" alt="Fixed" height="18" align="absmiddle"> On Ultra the sea is dark blue where it is deep and turquoise near the shore, no longer a pale grey-blue. <a href="https://github.com/Draiget/scfa-re/commit/7ad657183" title="Commit 7ad6571"><img src="badges/commit.svg" alt="commit 7ad6571" height="14" align="absmiddle"></a>
- <img src="badges/fixed.svg" alt="Fixed" height="18" align="absmiddle"> HDR lighting has softer shadows and less contrast, and the Ultra preset no longer brightens maps so much. <a href="https://github.com/Draiget/scfa-re/commit/b3cc76a8a" title="Commit b3cc76a"><img src="badges/commit.svg" alt="commit b3cc76a" height="14" align="absmiddle"></a>

## Linux, macOS and Android

- <img src="badges/new.svg" alt="New" height="18" align="absmiddle"> On Android the game can stand beside another app and fills the screen again after the phone is unfolded. <a href="https://github.com/Draiget/scfa-re/commit/9aa5d1c3e" title="Commit 9aa5d1c"><img src="badges/commit.svg" alt="commit 9aa5d1c" height="14" align="absmiddle"></a>

## Lua API and mods

- <img src="badges/new.svg" alt="New" height="18" align="absmiddle"> **1 new Lua function** for mods and interface scripts: `FafOnline_Roster`. [What each one does](https://github.com/Draiget/scfa-re/blob/master/docs/reference/lua-added.md).

## Other changes

- <img src="badges/new.svg" alt="New" height="18" align="absmiddle"> There is a download for Linux on ARM64 computers, with a setup of its own. <a href="https://github.com/Draiget/scfa-re/commit/8a19877d3" title="Commit 8a19877"><img src="badges/commit.svg" alt="commit 8a19877" height="14" align="absmiddle"></a>
- <img src="badges/fixed.svg" alt="Fixed" height="18" align="absmiddle"> After an update, graphics settings you never changed now move to the new version's, as in a new install. <a href="https://github.com/Draiget/scfa-re/commit/91885d324" title="Commit 91885d3"><img src="badges/commit.svg" alt="commit 91885d3" height="14" align="absmiddle"></a>

[All versions](README.md)
