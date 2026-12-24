<!-- Made by tools/docs/lua_api.py from the source and data/lua-api.json: run its `render`, don't edit. -->

# Lua functions this engine adds

210 of the engine's 1454 Lua functions are not in the original game or in FAF's patches to it: mods and FAF's Lua can call them only on scfa-re. A script that must also run on FAF's game checks first, for example `if rawget(_G, 'GetRenderFeatures') then ... end`, or for a method `if unit.SetSelectionBracketPositionOverride then ... end`.

*Since* is the first release that has the function; *next release* means it is on master and not in a release yet. The full lists, with the game's own functions: [simulation](lua-sim.md), [interface](lua-interface.md), [both](lua-both.md), [start-up](lua-startup.md).

The text beside a function is the engine's own help line, the one the console command `LUADOC` prints, without the call it starts with. The small line under it has the arguments and what the function returns, with types where they are known: for the game's functions from FAF's annotated engine Lua, for the others from the help line's call. A method is called on its object (`unit:GetArmy()`), which is not listed as an argument.

## Simulation (9)

The game's rules: units, armies, AI. Mods that change gameplay call these.

### Global functions

| Function | What it does | Since |
|---|---|---|
| `CreateLight` | Arguments: `entity` (or nil), `bone` (or nil), `r`, `g`, `b`, `radius`, `intensity` · Returns: `id` | 2026.12.001 |
| `DestroyLight` | Arguments: `id` · Returns: `ok` | 2026.12.001 |
| `DrawScreenTable` | Debug lines pinned at screen pixels x, y, drawn this tick; each row a string or { label, value }<br><sub>Arguments: `x`, `y`, `rows`, `color` (optional), `size` (optional)</sub> | next release |
| `DrawWorldText` | A debug label at a point on the map, drawn this tick<br><sub>Arguments: `position`, `text`, `color`, `size` (optional)</sub> | next release |
| `SetLight` | Arguments: `id`, `r`, `g`, `b`, `radius`, `intensity` · Returns: `ok` | 2026.12.001 |
| `SetLightOffset` | Arguments: `id`, `x`, `y`, `z` · Returns: `ok` | 2026.12.001 |
| `SetLightPosition` | Arguments: `id`, `x`, `y`, `z` · Returns: `ok` | 2026.12.001 |
| `SetLightSpot` | Arguments: `id`, `dx`, `dy`, `dz`, `coneDegrees` · Returns: `ok` | 2026.12.001 |

### UnitWeapon

| Function | What it does | Since |
|---|---|---|
| `UnitWeapon:SetWeaponBusy` | Arguments: `busy` | next release |

## Interface (201)

The player's side: the screen, the launcher, the lobby, replays. UI mods call these.

### Global functions

| Function | What it does | Since |
|---|---|---|
| `GetDisplayScale` | The system's scale of the display the game window is on: 1.0 at 100 %, 1.5 at 150 %. Absent on the original executable.<br><sub>Returns: `number`</sub> | 2026.11.014 |
| `GetEngineInfo` | The engine running the UI: Name 'faf-re', Version (release or nightly tag), Commit, TestedGameVersions (the FAF game versions its replay checks play), OldestGameVersion and LatestGameVersion (the FAF game versions whose engine patches it carries), FafClientStart (FAF's client started this game or replay). Absent on the original executable.<br><sub>Returns: `table`</sub> | 2026.11.014 |
| `GetRenderFeatures` | The renderer features of the active graphics API, for the Options screen | 2026.12.001 |
| `GetReplayKeyframeTicks` | The ticks with a keyframe to move back to, in order.<br><sub>Returns: `table`</sub> | 2026.11.014 |
| `GetReplayMomentLines` | The replay's key moments found ahead of the viewer, as lines of text, from line `from` (1 if not given) on, empty when nothing prepares the replay ahead; and whether more can come (the hidden process still runs). Absent on the original executable.<br><sub>Arguments: `from` · Returns: `table`, `bool`</sub> | next release |
| `GetReplayTotalTicks` | The replay's length in ticks; 0 when not known.<br><sub>Returns: `int`</sub> | 2026.11.014 |
| `LoadFont` | Load a .ttf or .otf under /mods/&lt;mod&gt;/fonts/ and return the family to pass to SetFont, or nil when it is refused<br><sub>Arguments: `path` · Returns: `string`</sub> | 2026.11.014 |
| `QueueMoveCommand` | Arguments: `commandId`, `targetCommandId` | 2026.11.016 |
| `QueueTakeFirst` | Arguments: `commandId` | 2026.11.016 |
| `ReplayCancelSeek` | Stops a seek where it is. | 2026.11.014 |
| `ReplaySeek` | Moves the replay to a tick, either way, keeping the view.<br><sub>Arguments: `tick`</sub> | 2026.11.014 |
| `ReplaySeekKind` | What ReplaySeek(tick) would do now: 'load' a keyframe or 'play' forward; nil when nothing or not known yet.<br><sub>Arguments: `tick` · Returns: `string`</sub> | 2026.11.014 |
| `ReplaySeekProgress` | targetTick, currentTick, progress, restarting; nil when not seeking.<br><sub>Returns: `table`</sub> | 2026.11.014 |
| `SelectCargoUnits` | Arguments: `unitList`, `addToCurSel` (optional) | 2026.11.016 |

### CMauiBitmap

| Function | What it does | Since |
|---|---|---|
| `CMauiBitmap:SetBars` | Filled rectangles drawn as GPU shapes where the GPU can, five values each: left, top, width, height in screen pixels from the bitmap's top-left, and a colour; replaces a SetPlot graph<br><sub>Arguments: `bars` (or nil)</sub> | next release |
| `CMauiBitmap:SetPicture` | A picture of the interface's vector pack drawn by the GPU in place of the texture, `color` its currentColor, its strokes `strokeScale` times as wide; false when it can't be (no pack, no such picture, no GPU path): the texture stays<br><sub>Arguments: `name` (or nil), `color` (optional), `strokeScale` (optional) · Returns: `bool`</sub> | next release |
| `CMauiBitmap:SetPlot` | A line graph across the bitmap drawn as GPU shapes where the GPU can: values spread evenly, the last at the right edge over `slots` places, `top` at the top; widths in design units<br><sub>Arguments: `values` (or nil), `top`, `lineColor`, `lineWidth`, `fillColor` (optional), `slots` (optional)</sub> | next release |
| `CMauiBitmap:SetShapes` | Vector layers drawn in place of the texture where the GPU can, each { kind = 'box'\|'line'\|'circle', l, t, r, b, w, h, cut, round, notch, fill, scan, line, core, glow, halo, haloBlur, intensity, wash, washColor, washAlpha, washBlur, edge, edgeColor, shadow, shadowAlpha, shadowDrop, alpha, points, anchor }, lengths in design units times scale<br><sub>Arguments: `layers` (or nil), `scale` (optional)</sub> | next release |

### CMauiControl

| Function | What it does | Since |
|---|---|---|
| `CMauiControl:GetClip` | Return whether child controls are clipped to this control's bounds<br><sub>Returns: `bool`</sub> | next release |
| `CMauiControl:IsTransitioning` | Whether a transition of this control runs<br><sub>Returns: `bool`</sub> | next release |
| `CMauiControl:SetClip` | Clip child quads and lines (and axis-aligned glyphs) to this control's bounds<br><sub>Arguments: `bool`</sub> | next release |
| `CMauiControl:SetHideTransition` | The transition Hide() plays before the control leaves the screen; IsHidden() is true at once<br><sub>Arguments: `spec` (or nil)</sub> | next release |
| `CMauiControl:SetShowTransition` | The transition Show() plays (see Transition)<br><sub>Arguments: `spec` (or nil)</sub> | next release |
| `CMauiControl:Transition` | Fades, slides or scales the control and its children as drawn, in the engine: { alpha, x, y, scale (each a target, or { from, to }), seconds = 0.2, delay = 0, ease = 'out' ('linear', 'in', 'inout', 'back'), notify = false (calls OnTransitionDone(self, leaving) at the end) }. Layout and hit test stay.<br><sub>Arguments: `spec`</sub> | next release |

### CMauiText

| Function | What it does | Since |
|---|---|---|
| `CMauiText:GetTextScale` | Returns: `number` | 2026.11.014 |
| `CMauiText:SetEllipsis` | With SetClipToWidth, a text wider than the control ends in '...' at the last whole character that fits, instead of being cut through a letter<br><sub>Arguments: `bool`</sub> | next release |
| `CMauiText:SetTextScale` | Draw the text larger or smaller without moving the layout. The pivots say which point of the control stays put, 0 to 1 across it; the middle by default<br><sub>Arguments: `scale`, `pivotX` (optional), `pivotY` (optional)</sub> | 2026.11.014 |

### CUIWorldView

| Function | What it does | Since |
|---|---|---|
| `CUIWorldView:IsInView` | Arguments: `position` | 2026.11.016 |

### `FafChat_` functions

| Function | What it does | Since |
|---|---|---|
| `FafChat_Channel` | A channel's topic and users.<br><sub>Arguments: `channel` · Returns: `table`</sub> | 2026.11.016 |
| `FafChat_Join` | Joins a channel.<br><sub>Arguments: `channel` · Returns: `bool`, `string`</sub> | 2026.11.016 |
| `FafChat_Leave` | Leaves a channel.<br><sub>Arguments: `channel` · Returns: `bool`, `string`</sub> | 2026.11.016 |
| `FafChat_Lines` | A channel's lines from a number on.<br><sub>Arguments: `channel`, `from` · Returns: `table`</sub> | 2026.11.016 |
| `FafChat_Private` | A private conversation with that player among the channels.<br><sub>Arguments: `nick`</sub> | 2026.11.016 |
| `FafChat_Say` | Says it in the channel.<br><sub>Arguments: `channel`, `text` · Returns: `bool`, `string`</sub> | 2026.11.016 |
| `FafChat_Start` | Signs in to the FAF server's chat.<br><sub>Returns: `bool`, `string`</sub> | 2026.11.016 |
| `FafChat_Status` | The chat's state, nick and channels.<br><sub>Returns: `table`</sub> | 2026.11.016 |

### `FafGameFiles_` functions

| Function | What it does | Since |
|---|---|---|
| `FafGameFiles_ApplyNow` | Puts the staged FAF game files into place and mounts them, no restart (no game running); then build the front end again (EngineStartFrontEndUI).<br><sub>Returns: `bool`, `string`</sub> | 2026.12.001 |
| `FafGameFiles_Prepare` | Readies FAF's game files of that version (FafGameFiles_State).<br><sub>Arguments: `mod`, `version`, `modVersion` · Returns: `bool`</sub> | 2026.11.016 |
| `FafGameFiles_ReplayVersion` | A replay's featured mod and game version.<br><sub>Arguments: `path` · Returns: `table`, `string`</sub> | 2026.11.016 |
| `FafGameFiles_State` | The game files download: state, step, message, key, result (init file).<br><sub>Returns: `table`</sub> | 2026.11.016 |
| `FafGameFiles_Update` | Stages FAF's latest game files for the next start (FafGameFiles_UpdateState).<br><sub>Returns: `bool`, `string`</sub> | 2026.12.001 |
| `FafGameFiles_UpdateState` | The latest game files check: state, step, message, result ('current &lt;version&gt;' or 'staged &lt;version&gt;'), and this start's apply: applied, applyRefused (log lines).<br><sub>Returns: `table`</sub> | 2026.12.001 |

### `FafLibrary_` functions

| Function | What it does | Since |
|---|---|---|
| `FafLibrary_Api` | Reads FAF's API (/data/... or /me); FafLibrary_Job(id).data has it.<br><sub>Arguments: `path`, `query` · Returns: `number`</sub> | 2026.11.016 |
| `FafLibrary_DeleteReview` | Takes the player's review off FAF.<br><sub>Arguments: a table with `kind`, `review` · Returns: `number`, `string`</sub> | 2026.11.016 |
| `FafLibrary_DownloadReplay` | Downloads that game's replay; FafLibrary_Job(id) follows it.<br><sub>Arguments: `gameId`, `name` · Returns: `number`</sub> | 2026.11.016 |
| `FafLibrary_Downloads` | The map, mod and replay downloads under way: {kind, name, received, total, waiting, retryIn}.<br><sub>Returns: `table`</sub> | 2026.12.001 |
| `FafLibrary_Events` | FAF's community events catalogue, as the job's data.<br><sub>Returns: `number`</sub> | 2026.11.016 |
| `FafLibrary_GenerateMap` | Makes a generated map (FAF's map generator) in the maps folder; FafLibrary_Job(id) follows it.<br><sub>Arguments: a table with `name` · Returns: `number\|nil`, `string`</sub> | 2026.12.004 |
| `FafLibrary_HasFetchedMod` | Whether an earlier replay left that mod in the app's cache.<br><sub>Arguments: `uid` · Returns: `bool`</sub> | next release |
| `FafLibrary_InstallMap` | Downloads a map from FAF's vault into the maps folder, mounted at once.<br><sub>Arguments: a table with `url`, `name`, `forGame` · Returns: `number`</sub> | 2026.11.016 |
| `FafLibrary_InstallMod` | Downloads a mod from FAF's vault and makes it usable at once.<br><sub>Arguments: a table with `url`, `uid`, `name`, `forGame` · Returns: `number`</sub> | 2026.11.016 |
| `FafLibrary_Job` | A search's or download's state, and its answer once done (then forgotten).<br><sub>Arguments: `id` · Returns: `table`</sub> | 2026.11.016 |
| `FafLibrary_LocalReplays` | The replays on this computer: {path, file, source, size, time}.<br><sub>Returns: `table`</sub> | 2026.11.016 |
| `FafLibrary_LocalTime` | Seconds since 1970 or an ISO time, as this computer's local time.<br><sub>Arguments: `when` · Returns: `string`</sub> | 2026.11.016 |
| `FafLibrary_MapPreview` | A map's small preview from the content server, as Thumbnail.<br><sub>Arguments: `folder` · Returns: `string`, `number`</sub> | 2026.11.016 |
| `FafLibrary_ModsFolder` | The vault's mods folder on disk.<br><sub>Returns: `string`</sub> | 2026.11.016 |
| `FafLibrary_MountThumbnails` | Makes the pictures downloaded since the last call readable.<br><sub>Returns: `bool`</sub> | 2026.11.016 |
| `FafLibrary_News` | FAF's news posts or categories; FafLibrary_Job(id).data.<br><sub>Arguments: a table with `page`, `categories`, `list` · Returns: `number`</sub> | 2026.11.016 |
| `FafLibrary_PrepareReplay` | A file LaunchReplaySession plays (a FAF replay decoded).<br><sub>Arguments: `path` · Returns: `bool`, `string`</sub> | 2026.11.016 |
| `FafLibrary_Releases` | This engine's releases on GitHub, newest first, as the job's data.<br><sub>Returns: `number`</sub> | 2026.11.016 |
| `FafLibrary_RemoveMap` | Takes a vault map out of the game and off the disk.<br><sub>Arguments: `folder` · Returns: `bool`, `string`</sub> | 2026.11.016 |
| `FafLibrary_RemoveMod` | Takes a mod out of the game and off the disk.<br><sub>Arguments: `folder` · Returns: `bool`, `string`</sub> | 2026.11.016 |
| `FafLibrary_ReplayInfo` | What a replay's head says (title, map, players, mods...).<br><sub>Arguments: `path` · Returns: `table`, `string`</sub> | 2026.11.016 |
| `FafLibrary_ReplayLength` | The game's length in a replay, in game seconds.<br><sub>Arguments: `path` · Returns: `number`, `string`</sub> | 2026.11.016 |
| `FafLibrary_Report` | Sends the player's report of another player to FAF's moderators.<br><sub>Arguments: a table with `reporter`, `player`, `text`, `game`, `time` · Returns: `number`, `string`</sub> | 2026.11.016 |
| `FafLibrary_SaveReview` | Writes the player's review of a map, mod or game to FAF.<br><sub>Arguments: a table with `kind`, `subject`, `review`, `player`, `score`, `text` · Returns: `number`, `string`</sub> | 2026.11.016 |
| `FafLibrary_SearchMods` | Searches FAF's mod vault; FafLibrary_Job(id) has the answer.<br><sub>Arguments: `query` · Returns: `number`</sub> | 2026.11.016 |
| `FafLibrary_SearchReplays` | Searches FAF's replay vault; FafLibrary_Job(id) has the answer.<br><sub>Arguments: `query` · Returns: `number`</sub> | 2026.11.016 |
| `FafLibrary_TakeSharedMods` | The UI mods the app took from a computer into the mods folder; their list, nil without any.<br><sub>Returns: `table`</sub> | next release |
| `FafLibrary_Thumbnail` | A picture of FAF's content server: its game path, or a download.<br><sub>Arguments: `url` · Returns: `string`, `number`</sub> | 2026.11.016 |
| `FafLibrary_Upload` | Uploads a vault map or mod folder to FAF.<br><sub>Arguments: a table with `kind`, `folder`, `ranked` · Returns: `number`, `string`</sub> | 2026.11.016 |
| `FafLibrary_UseFetchedMods` | The mods in the app's cache that the replay just launched needs, until it ends.<br><sub>Arguments: `uids`</sub> | next release |
| `FafLibrary_UtcDate` | The UTC date that many days back, as 2026-10-28T00:00:00Z.<br><sub>Arguments: `daysAgo` · Returns: `string`</sub> | 2026.11.016 |
| `FafLibrary_UtcNow` | Seconds since 1970, UTC.<br><sub>Returns: `number`</sub> | 2026.11.016 |

### `FafOnline_` functions

| Function | What it does | Since |
|---|---|---|
| `FafOnline_CancelServerRequest` | Cancels the player's request for a game on our servers.<br><sub>Returns: `bool`, `string`</sub> | 2026.11.016 |
| `FafOnline_CancelSignIn` | Stops waiting for the browser's approval. | 2026.11.016 |
| `FafOnline_Contacts` | Friends and foes: online ones with login, country, clan and rating, others by id.<br><sub>Returns: `table`</sub> | 2026.11.016 |
| `FafOnline_DesktopNotice` | Show a launcher notification while another application has focus.<br><sub>Arguments: `title`, `text`</sub> | 2026.12.004 |
| `FafOnline_FeaturedModFiles` | Whether the game can play on that featured mod (with a restart).<br><sub>Arguments: `mod` · Returns: `bool`, `string`</sub> | 2026.11.016 |
| `FafOnline_ForgetServerRequest` | Drops a finished request once shown. | 2026.11.016 |
| `FafOnline_GameListReady` | Whether FAF's lobby has supplied the first game list, even an empty one.<br><sub>Returns: `bool`</sub> | next release |
| `FafOnline_Games` | Open and running games. With open and a revision, returns changed open games or nil and the current revision.<br><sub>Returns: `table`</sub> | 2026.11.016 |
| `FafOnline_Host` | Hosts a P2P game on FAF.<br><sub>Arguments: a table with `title`, `map`, `mod`, `password`, `visibility`, `ratingMin`, `ratingMax`, `enforceRating` · Returns: `bool`, `string`</sub> | 2026.11.016 |
| `FafOnline_HostedGame` | The game this player hosts (running, status, listed, joining), or nil.<br><sub>Returns: `table`</sub> | 2026.12.004 |
| `FafOnline_HostServerGame` | Hosts a game on a server this game starts, listed on the master server.<br><sub>Arguments: a table with `name`, `map`, `scenario`, `seats`, `code`, `port` · Returns: `bool`, `string`</sub> | 2026.12.004 |
| `FafOnline_Join` | Asks FAF to join that game; the match starts in this game.<br><sub>Arguments: `uid`, `password` (optional) · Returns: `bool`, `string`</sub> | 2026.11.016 |
| `FafOnline_JoinServer` | Joins a game on our servers or a player's, or says why not.<br><sub>Arguments: `key`, `code` (optional) · Returns: `bool`, `string`</sub> | 2026.11.016 |
| `FafOnline_LiveReplay` | Check, start, poll or cancel a live replay.<br><sub>Arguments: `uid` (optional), `checkOnly` (optional) · Returns: `bool`, `string`</sub> | next release |
| `FafOnline_MatchProblem` | The match's lobby couldn't start the game: logged, and the launcher shows it.<br><sub>Arguments: `text`</sub> | 2026.12.004 |
| `FafOnline_OpenSignInPage` | Hands FAF's sign-in page to the browser (again). | 2026.11.016 |
| `FafOnline_Party` | This player's matchmaker party: owner, members, invites.<br><sub>Returns: `table`</sub> | 2026.11.016 |
| `FafOnline_PartyAccept` | Joins the party of the player who invited this one.<br><sub>Arguments: `id` · Returns: `bool`, `string`</sub> | 2026.11.016 |
| `FafOnline_PartyDecline` | Forgets a party invite.<br><sub>Arguments: `id` · Returns: `bool`, `string`</sub> | 2026.11.016 |
| `FafOnline_PartyInvite` | Invites a player into this player's matchmaker party.<br><sub>Arguments: `id` · Returns: `bool`, `string`</sub> | 2026.11.016 |
| `FafOnline_PartyKick` | The party's owner removes a member.<br><sub>Arguments: `id` · Returns: `bool`, `string`</sub> | 2026.11.016 |
| `FafOnline_PartyLeave` | Leaves the matchmaker party.<br><sub>Returns: `bool`, `string`</sub> | 2026.11.016 |
| `FafOnline_Player` | What FAF's lobby said about a player: id, country, clan, ratings; or nil.<br><sub>Arguments: `login` · Returns: `table`</sub> | 2026.11.016 |
| `FafOnline_Players` | The players online in FAF's lobby whose login holds the text.<br><sub>Arguments: `text`, `limit` · Returns: `list`, `number`</sub> | 2026.11.016 |
| `FafOnline_PlayReplayOn` | Starts the game again on a replay's own game files (FafGameFiles_Prepare's init file), playing the replay; quit this one after.<br><sub>Arguments: `init`, `replay` · Returns: `bool`, `string`</sub> | 2026.11.016 |
| `FafOnline_Queues` | FAF's matchmaker queues and this player's search.<br><sub>Returns: `table`</sub> | 2026.11.016 |
| `FafOnline_ReplayFilesDone` | On a replay's own game files: the replay is over (or there is none), so the game goes back.<br><sub>Returns: `bool`</sub> | 2026.11.016 |
| `FafOnline_RequestServerGame` | Asks our control service for a game the player hosts.<br><sub>Arguments: `table` · Returns: `bool`, `string`</sub> | 2026.11.016 |
| `FafOnline_RestartGame` | Starts the game again on the files it was started on (options that take effect at a start), or with check only says whether it could; quit this one after.<br><sub>Arguments: `check` (optional) · Returns: `bool`, `string`</sub> | next release |
| `FafOnline_RestartOn` | Starts the game again on that featured mod's files, with the action for the new start; quit this one after.<br><sub>Arguments: `mod`, `action` · Returns: `bool`, `string`</sub> | 2026.11.016 |
| `FafOnline_RetryLobby` | Connects to FAF's lobby again now, when the connection failed.<br><sub>Returns: `bool`</sub> | 2026.11.016 |
| `FafOnline_ReturnFromReplayFiles` | On a replay's own game files: starts the game again on the files it was first started on; quit this one after.<br><sub>Returns: `bool`, `string`</sub> | 2026.11.016 |
| `FafOnline_ReturnInit` | On a replay's own game files, the init file the game goes back to; else nil.<br><sub>Returns: `string`</sub> | 2026.11.016 |
| `FafOnline_Search` | Starts or stops searching in a matchmaker queue.<br><sub>Arguments: `queue`, `on` · Returns: `bool`, `string`</sub> | 2026.11.016 |
| `FafOnline_Server` | The FAF server played on (name, title) and the servers there are, each with the account its kept sign-in is for.<br><sub>Returns: `table`</sub> | 2026.11.016 |
| `FafOnline_ServerGames` | The games on our servers, from the control services in control-services.txt.<br><sub>Returns: `table`</sub> | 2026.11.016 |
| `FafOnline_ServerRequest` | The player's request for a game on our servers, or nil.<br><sub>Returns: `table`</sub> | 2026.11.016 |
| `FafOnline_SetFactions` | The factions the matchmaker may give this player.<br><sub>Arguments: `list` · Returns: `bool`, `string`</sub> | 2026.11.016 |
| `FafOnline_SetFoe` | Adds that FAF player to the foes, or removes them.<br><sub>Arguments: `id`, `on` · Returns: `bool`, `string`</sub> | 2026.11.016 |
| `FafOnline_SetFriend` | Adds that FAF player to the friends, or removes them.<br><sub>Arguments: `id`, `on` · Returns: `bool`, `string`</sub> | 2026.11.016 |
| `FafOnline_SetServer` | Plays on FAF's main or test server from now on.<br><sub>Arguments: `name` · Returns: `bool`, `string`</sub> | 2026.11.016 |
| `FafOnline_SignIn` | Starts FAF's sign-in by device code. | 2026.11.016 |
| `FafOnline_SignOut` | Forgets the kept sign-in and leaves FAF's lobby; with forgetBrowser also opens FAF's sign-out page in the browser. Returns ok, why.<br><sub>Arguments: `forgetBrowser` (optional)</sub> | 2026.11.016 |
| `FafOnline_Social` | The player's FAF friends and foes: {friends = {[id] = true}, foes = {...}}.<br><sub>Returns: `table`</sub> | 2026.11.016 |
| `FafOnline_Status` | The in-game launcher's FAF sign-in, lobby and match state. Absent on the original executable.<br><sub>Returns: `table`</sub> | 2026.11.016 |
| `FafOnline_StopHostedGame` | Takes the hosted game off the list and ends its server. | 2026.12.004 |
| `FafOnline_TakeDiscordJoin` | The FAF game (uid) a friend's Join click in Discord asked for, once.<br><sub>Returns: `string\|nil`</sub> | 2026.12.004 |
| `FafOnline_TakeResume` | What to do after a restart on another featured mod (once), or nil.<br><sub>Returns: `table`</sub> | 2026.11.016 |

### `Griff_` functions

| Function | What it does | Since |
|---|---|---|
| `Griff_Answer` | griff.lua's answer to the engine's question<br><sub>Arguments: `number`</sub> | 2026.12.004 |
| `Griff_Box` | The selection's units on the screen, for Griff's handle, and the map's view; count 0: nothing is selected<br><sub>Arguments: `count`, `middleX`, `middleY`, `left`, `top`, `right`, `bottom`, `viewLeft`, `viewTop`, `viewRight`, `viewBottom`</sub> | 2026.12.004 |
| `Griff_Draft` | Griff's draft opens with this building, or takes it for its next plans<br><sub>Arguments: `blueprintId`</sub> | 2026.12.004 |
| `Griff_DraftEnd` | Griff's empty draft ends, as an order mode is armed | 2026.12.004 |
| `Griff_DraftPlans` | How many plans Griff's draft holds; -1 without a draft | 2026.12.004 |
| `Griff_DraftRefused` | An order mode was refused while the draft has plans: a hint asks for its tick or cross first | 2026.12.004 |
| `Griff_Ended` | Griff's game is over: what it set of FAF's goes back | 2026.12.004 |
| `Griff_Escapes` | Whether Griff's Esc, the cross, shows: the draft, an armed command mode or the selection to put away | 2026.12.004 |
| `Griff_Ghost` | The mesh of a building of Griff's draft and its scale, for its ghost<br><sub>Arguments: `blueprintId`</sub> | 2026.12.004 |
| `Griff_Groups` | Each frame: Griff's groups kept, and with `places` their icons, four numbers each into it (x, y, count, all selected); answers how many, their side in the picture's pixels and the colour of one's own strategic icons<br><sub>Arguments: `places`</sub> | 2026.12.004 |
| `Griff_GroupStored` | A group of Griff's control groups was stored, by Plus's append (or while FAF's option to steal from other control groups is On) or not: the ids of the units it held before and of those now<br><sub>Arguments: `group`, `appended`, `before`, `after`</sub> | 2026.12.004 |
| `Griff_Hud` | How the touch layer has Griff's rail, undo button and draft's tick and cross: looks, undo, undoLeft | 2026.12.004 |
| `Griff_HudPlaces` | Where griffhud.lua drew Box, Plus, the undo's button, the draft's tick and cross and the tick with Plus's +<br><sub>Arguments: `left`, `top`, `right`, `bottom`, `aside`, `...`</sub> | 2026.12.004 |
| `Griff_Marked` | The waypoint a resting finger marked for deletion: x, y, z where FAF draws it, and whether FAF's cursor hovers it | 2026.12.004 |
| `Griff_Opened` | What the player opened of FAF's that shows, which Griff's pieces step aside from<br><sub>Arguments: `left`, `top`, `right`, `bottom`, `...`</sub> | 2026.12.004 |
| `Griff_Ordered` | FAF's UI gave an order: a watched gesture's is its record's, any other ends that<br><sub>Arguments: `commandType`, `attackMove`, `clear`, `unitIds`, `targetId`</sub> | 2026.12.004 |
| `Griff_Plans` | Griff's draft for its ghosts: x, y, z and flags of each plan, line place and aim into places, their buildings' ids into ids; how many<br><sub>Arguments: `places`, `ids`</sub> | 2026.12.004 |
| `Griff_Shown` | What Griff shows of the touch layer's and the game's (GriffShown.h): the piece's numbers into values; how many<br><sub>Arguments: `piece`, `values`</sub> | 2026.12.004 |
| `Griff_Wanted` | Whether the touch scheme Griff is on (Touch_SetScheme), so that it wants Griff_Box | 2026.12.004 |
| `Griff_Waypoint` | As FAF's command graph draws an order of so many units at this world place on the main map: its waypoint's half side and its order line's width, in world units<br><sub>Arguments: `x`, `y`, `z`, `units`</sub> | 2026.12.004 |

### `ScfaLibrary_` functions

| Function | What it does | Since |
|---|---|---|
| `ScfaLibrary_HasMap` | Whether the game can see the map's files.<br><sub>Arguments: `folder` · Returns: `bool`</sub> | next release |

### `ScfaLogs_` functions

| Function | What it does | Since |
|---|---|---|
| `ScfaLogs_Share` | The game's logs to the system's share sheet (Android), for a bug report.<br><sub>Returns: `bool`, `string`</sub> | 2026.12.004 |

### `ScfaNet_` functions

| Function | What it does | Since |
|---|---|---|
| `ScfaNet_Graph` | The net graph's numbers now: net_Graph's level, and the lockstep driver's beats and waits or a server game's view buffer, lanes and prediction.<br><sub>Returns: `table`</sub> | next release |
| `ScfaNet_Links` | How this game's players are linked: the session's mode, who runs the links, and each link's numbers.<br><sub>Returns: `table`</sub> | 2026.12.001 |
| `ScfaNet_PeerStyle` | A lobby player's own name colour (rrggbb), or nil.<br><sub>Arguments: `id` · Returns: `string`</sub> | 2026.12.001 |
| `ScfaNet_ReconnectPeer` | Request a reconnect for one native link using its text ID from ScfaNet_Links.<br><sub>Arguments: `id` · Returns: `bool`</sub> | next release |

### `ScfaPhoneShare_` functions

| Function | What it does | Since |
|---|---|---|
| `ScfaPhoneShare_Qr` | A QR code of the text: {size, rows}, each row a string of # (dark) and . (light); nil and why when it's too long.<br><sub>Arguments: `text` · Returns: `table`</sub> | 2026.12.004 |
| `ScfaPhoneShare_Start` | Shares Forged Alliance's and FAF's game files with the Android app on this network (ScfaPhoneShare_State), and the mods in the mounted folders with their list; true and the mods it leaves out with why, or false and why not.<br><sub>Arguments: `uiMods`, `folders` · Returns: `bool`, `table\|string`</sub> | 2026.12.004 |
| `ScfaPhoneShare_State` | {running, stopped, port, pin, phone, sent, filesSent, total, files, announcing, addresses}.<br><sub>Returns: `table`</sub> | 2026.12.004 |
| `ScfaPhoneShare_Stop` | Stops the share; a transfer under way ends. | 2026.12.004 |

### `ScfaProfile_` functions

| Function | What it does | Since |
|---|---|---|
| `ScfaProfile_Answer` | What became of the last file dialog, once: {chosen=, why=, data=}; nil until then.<br><sub>Returns: `table`</sub> | next release |
| `ScfaProfile_Export` | Asks where to save a profile; ScfaProfile_Answer() says when it is.<br><sub>Arguments: `name`, `table` · Returns: `bool`, `string`</sub> | next release |
| `ScfaProfile_Import` | Asks for a saved profile; ScfaProfile_Answer() has it then.<br><sub>Returns: `bool`, `string`</sub> | next release |
| `ScfaProfile_Platform` | 'windows', 'linux', 'macos' or 'android'.<br><sub>Returns: `string`</sub> | next release |

### `ScfaSave_` functions

| Function | What it does | Since |
|---|---|---|
| `ScfaSave_Answer` | This player's answer to the running save vote.<br><sub>Arguments: `yes`</sub> | 2026.12.004 |
| `ScfaSave_Arm` | The next game starts from this multiplayer save.<br><sub>Arguments: `path`, `replacements` (optional) · Returns: `bool`, `why`</sub> | 2026.12.004 |
| `ScfaSave_Armed` | The id of the save the next game starts from, or nil.<br><sub>Returns: `string`</sub> | 2026.12.004 |
| `ScfaSave_Available` | Whether this multiplayer game can be saved by a vote.<br><sub>Returns: `bool`, `reason`</sub> | 2026.12.004 |
| `ScfaSave_Disarm` | The next game starts fresh. | 2026.12.004 |
| `ScfaSave_Fetch` | Gets a lobby player's copy of a multiplayer save.<br><sub>Arguments: `hostId`, `id` · Returns: `bool`, `why`</sub> | 2026.12.004 |
| `ScfaSave_FetchState` | The save being fetched: phase, id, received, total, path, text.<br><sub>Returns: `table`</sub> | 2026.12.004 |
| `ScfaSave_Find` | The path of a multiplayer save with that id, or nil.<br><sub>Arguments: `id` · Returns: `string`</sub> | 2026.12.004 |
| `ScfaSave_Launch` | A save's header with the scenario and each army's player options.<br><sub>Arguments: `path` · Returns: `table`, `why`</sub> | 2026.12.004 |
| `ScfaSave_List` | The multiplayer saves in the save folder: path, id, map, time, beat, players, sameBuild.<br><sub>Returns: `table`</sub> | 2026.12.004 |
| `ScfaSave_Request` | Asks every active player to agree to save the game (and rehost it).<br><sub>Arguments: `rehost` (optional) · Returns: `bool`, `reason`</sub> | 2026.12.004 |
| `ScfaSave_State` | The save vote: phase, text, path, asker, askerIsLocal, secondsLeft, canAnswer, voters.<br><sub>Returns: `table`</sub> | 2026.12.004 |

### `ScfaSimProbe_` functions

| Function | What it does | Since |
|---|---|---|
| `ScfaSimProbe_Parse` | A probe curve's text as a table (build, cpu, cpus, time, seconds, gcBase, gcPerByte, steps), or nil.<br><sub>Arguments: `text` · Returns: `table`</sub> | next release |
| `ScfaSimProbe_Start` | Measures this PC's sim speed in the background.<br><sub>Returns: `bool`</sub> | next release |
| `ScfaSimProbe_State` | The sim-speed probe: running, step, steps, elapsed, finished, outcome, curve, stale.<br><sub>Returns: `table`</sub> | next release |

### `ScfaSimSpeed_` functions

| Function | What it does | Since |
|---|---|---|
| `ScfaSimSpeed_Busy` | A sim-speed prediction is being made; ask ScfaSimSpeed_Predict again when it is done.<br><sub>Returns: `bool`</sub> | next release |
| `ScfaSimSpeed_NoteGame` | The game now starting (players, ai, mapSize), so its end refines this PC's curve.<br><sub>Arguments: `game`</sub> | next release |
| `ScfaSimSpeed_Predict` | The sim speed the players' probe curves predict for a game (count, curves, players, ai, mapSize, requested, lag), from similar reference games; nil without them.<br><sub>Arguments: `game` · Returns: `table`</sub> | next release |

### `ScfaUi_` functions

| Function | What it does | Since |
|---|---|---|
| `ScfaUi_Backdrop` | The glass panels whose world is drawn blurred, each { left, top, right, bottom, cutTopLeft, cutTopRight, cutBottomRight, cutBottomLeft } in screen pixels; returns whether the last frame drew a world behind the interface.<br><sub>Arguments: `areas`</sub> | next release |
| `ScfaUi_Box` | A rounded box, as a texture path.<br><sub>Arguments: `widthPixels`, `heightPixels`, `radiusPixels`, `fill`, `border` (optional), `borderWidth` (optional) · Returns: `string`</sub> | 2026.12.001 |
| `ScfaUi_BusyBox` | Where the box the engine shows while the window stalls hangs (under control; the screen's top middle when nil), its words and its look.<br><sub>Arguments: `control`, `text`, `remastered`, `lightArgb`</sub> | next release |
| `ScfaUi_Corner` | One rounded corner (0 top left, clockwise), as a texture path.<br><sub>Arguments: `corner`, `radiusPixels`, `fill`, `border` (optional), `borderWidth` (optional) · Returns: `string`</sub> | 2026.12.001 |
| `ScfaUi_Edges` | For each shown control whose layout reads, seven entries in out (control, left, top, right, bottom, depth, alpha); changed when out held other values; gone counts destroyed controls and, with ownerKey, those whose field ownerKey is no longer owner.<br><sub>Arguments: `controls`, `out`, `ownerKey` (optional), `owner` (optional) · Returns: `changed`, `shown`, `gone`</sub> | next release |
| `ScfaUi_FrameOnChange` | Calls control's OnFrame only when a control ScfaUi_Edges read changed or was shown or hidden, at least once in most + 1 frames, and in the next frame; 0 calls it every frame again.<br><sub>Arguments: `control`, `most`</sub> | next release |
| `ScfaUi_GraphBars` | Whether ui_GraphBars is on: the net graph draws its bars as one GPU shape list per lane.<br><sub>Returns: `bool`</sub> | next release |
| `ScfaUi_Icon` | An icon drawn from SVG elements, as a texture path.<br><sub>Arguments: `svgElements`, `sizePixels`, `color`, `strokeWidth` (optional), `viewBox` (optional) · Returns: `string`</sub> | 2026.12.001 |
| `ScfaUi_NativeLayout` | Whether ui.lua solves the layout of its builds in the engine (ui_NativeLayout).<br><sub>Returns: `bool`</sub> | next release |
| `ScfaUi_QuietFrames` | Whether ui_QuietFrames leaves out calls now; wake = true counts a change only Lua knows of, so every control that asked (ScfaUi_FrameOnChange) is called in the next frame.<br><sub>Arguments: `wake` (optional) · Returns: `bool`</sub> | next release |
| `ScfaUi_ShapesActive` | Whether Bitmap:SetShapes layers are drawn on this renderer; without it a bitmap draws its texture instead.<br><sub>Returns: `bool`</sub> | next release |
| `ScfaUi_ShapeScale` | Screen pixels per design unit for every Bitmap:SetShapes layer (the interface's scale), set when given.<br><sub>Arguments: `scale` (optional) · Returns: `number`</sub> | next release |
| `ScfaUi_SolveLayout` | The edges of a ui.lua build solved in one call: 19 rule numbers per node, the root's 6 and 4 inputs per node, 6 numbers per node into out.<br><sub>Arguments: `rules`, `inputs`, `scale`, `out` · Returns: `bool`</sub> | next release |
| `ScfaUi_Svg` | SVG documents drawn at that size, each blurred and faded on its own and laid over each other, as a texture path.<br><sub>Arguments: `widthPixels`, `heightPixels`, `layers` · Returns: `string`</sub> | next release |

### `ScfaUpdate_` functions

| Function | What it does | Since |
|---|---|---|
| `ScfaUpdate_Install` | Installs the staged release once the game ends; restart: start the game again after (quit this one).<br><sub>Arguments: `restart` · Returns: `bool`, `string`</sub> | 2026.12.001 |
| `ScfaUpdate_LastResult` | The last install by setup ({tag, ok, message}) once, or nil.<br><sub>Returns: `table`</sub> | 2026.12.001 |
| `ScfaUpdate_Start` | Downloads and checks a GitHub release for install (ScfaUpdate_State).<br><sub>Arguments: `release` · Returns: `bool`</sub> | 2026.12.001 |
| `ScfaUpdate_State` | The update download: state, step, message, key (tag), received, total.<br><sub>Returns: `table`</sub> | 2026.12.001 |
| `ScfaUpdate_System` | This build's package, its folder, canInstall and why not.<br><sub>Returns: `table`</sub> | 2026.12.001 |

### ScriptedDecal

| Function | What it does | Since |
|---|---|---|
| `ScriptedDecal:SetOrientation` | Set the heading in radians about +y; the decal stays centred on its position | 2026.11.014 |

### `Touch_` functions

| Function | What it does | Since |
|---|---|---|
| `Touch_Screen` | Whether the game takes a touch screen's fingers itself, as on a phone, so that the touch schemes (Touch_SetScheme) apply. Engine addition (issue #480). | 2026.12.004 |
| `Touch_SetFingers` | Whether this game's touch screen fingers act as in the menus (a tap clicks, a drag scrolls a list), as for a game shown behind the menus, or as in a game. Outside a game they act as in the menus. Engine addition (issue #480).<br><sub>Arguments: `menu`</sub> | 2026.12.004 |
| `Touch_SetHud` | The UI factor of the session's HUD, by which the touch scheme Griff sizes its handle. Engine addition (issue #480).<br><sub>Arguments: `factor`</sub> | 2026.12.004 |
| `Touch_SetScheme` | How a touch screen's fingers play from now on: 'griff' (the touch scheme Griff), 'griff_enhanced' (Griff with what is being tried out in it), 'mouse' (a finger as the mouse) or 'off' (SDL's mouse, as on a desktop). Griff's pieces in FAF's UI come with the next game's UI. Engine addition (issue #480).<br><sub>Arguments: `scheme`</sub> | 2026.12.004 |
| `Touch_TipShown` | Whether a hover tip shows, FAF's tooltip or the launcher's tip: one that a finger held on the screen stays after the lift until the next finger comes, and the rest that read it clicks nothing, unless the right click of the tip's control does something of its own (rightClicks). Engine addition (issue #480).<br><sub>Arguments: `shown`, `rightClicks`</sub> | next release |

### UserUnit

| Function | What it does | Since |
|---|---|---|
| `UserUnit:ClearSelectionBracketPositionOverride` | Clear selection bracket center position override | 2026.11.016 |
| `UserUnit:SetSelectionBracketPositionOverride` | Override selection bracket center position<br><sub>Arguments: `position`</sub> | 2026.11.016 |
