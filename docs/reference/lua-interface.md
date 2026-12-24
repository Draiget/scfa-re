<!-- Made by tools/docs/lua_api.py from the source and data/lua-api.json: run its `render`, don't edit. -->

# Lua functions: interface

Interface: the player's side: the screen, the launcher, the lobby, replays. UI mods call these. 676 functions, 201 of them added by this engine ([only those](lua-added.md)). The text beside each is the engine's own help line, as the console command `LUADOC` prints it.

## Global functions

| Function | Help | Added |
|---|---|---|
| `AddBlinkyBox` | AddBlinkyBox(entityId, onTime, offTime, totalTime) |  |
| `AddCommandFeedbackBlip` | AddCommandFeedbackBlip(meshInfoTable, duration) |  |
| `AddConsoleOutputReciever` | handler AddConsoleOutputReciever(func(text)) |  |
| `AddInputCapture` | AddInputCapture(control) - set a control as the current capture |  |
| `AddSelectUnits` | Add these units to the currently Selected lists |  |
| `AddToSessionExtraSelectList` | Add unit to the session extra select list |  |
| `AnyInputCapture` | bool AnyInputCapture() - returns true if there is anything currently on the capture stack |  |
| `AudioSetLanguage` | AudioSetLanguage(name) |  |
| `ClearBuildTemplates` | clear and disable the build templates. |  |
| `ClearCurrentFactoryForQueueDisplay` | ClearCurrentFactoryForQueueDisplay() |  |
| `ClearFrame` | ClearFrame(int head) - destroy all controls in frame, nil head will clear all frames |  |
| `ClearSessionExtraSelectList` | Clear the session extra select list |  |
| `ConExecute` | ConExecute('command string') -- Perform a console command |  |
| `ConExecuteSave` | ConExecuteSave('command string') -- Perform a console command, saved to stack |  |
| `ConTextMatches` | strings ContextMatches(string) |  |
| `CopyCurrentReplay` | CopyCurrentReplay(string profile, string newFilename) - copy the current replay to another file |  |
| `CopyToClipboard` | CopyToClipboard(val):bool |  |
| `CreateUnitAtMouse` | CreateUnitAtMouse |  |
| `CurrentTime` | Get the current time in seconds, counting from 0 at application start. This is wall-clock time and is unaffected by gameplay. |  |
| `DebugFacilitiesEnabled` | bool DebugFacilitiesEnabled() - returns true if debug facilities are enabled. |  |
| `DecreaseBuildCountInQueue` | DecreaseBuildCountInQueue(queueIndex, count) |  |
| `DeleteCommand` | DeleteCommand(id) |  |
| `DisableWorldSounds` | DisableWorldSounds |  |
| `EjectSessionClient` | EjectSessionClient(int clientIndex) -- eject another client from your session |  |
| `EnableWorldSounds` | EnableWorldSounds |  |
| `EngineStartFrontEndUI` | EngineStartFrontEndUI() - kill current UI and start main menu from top |  |
| `EngineStartSplashScreens` | EngineStartSplashScreens() - kill current UI and start splash screens |  |
| `EntityCategoryContains` | See if a unit category contains this unit |  |
| `EntityCategoryFilterDown` | Filter a list of units to only those found in the category |  |
| `EntityCategoryFilterOut` | Filter a list of units to exclude those found in the category |  |
| `ExecLuaInSim` | Execute some lua code in the sim |  |
| `ExitApplication` | ExitApplication - request that the application shut down |  |
| `ExitGame` | ExitGame() - Quits the sim, but not the app |  |
| `FlushEvents` | FlushEvents() -- flush mouse/keyboard events |  |
| `FormatTime` | string FormatTime(seconds) - format a string displaying the time specified in seconds |  |
| `GameTick` | Get the current game time in ticks. The game time is the simulation time, that stops when the game is paused. |  |
| `GameTime` | Get the current game time in seconds. The game time is the simulation time, that stops when the game is paused. |  |
| `GenerateBuildTemplateFromSelection` | generate and enable build templates from the current selection. |  |
| `GetActiveBuildTemplate` | get active build template back to lua. |  |
| `GetAntiAliasingOptions` | obj GetAntiAliasingOptions() |  |
| `GetArmiesTable` | armyInfo GetArmiesTable() |  |
| `GetArmyAvatars` | table GetArmyAvatars() - return a table of avatar units for the army |  |
| `GetArmyScore` | int GetArmyScore(armyIndex) |  |
| `GetAssistingUnitsList` | Get a list of units assisting me |  |
| `GetAttachedUnitsList` | Get a list of units blueprint attached to transports |  |
| `GetBlueprint` | blueprint = GetBlueprint() |  |
| `GetCamera` | GetCamera(name) |  |
| `GetCommandLineArg` | CommandArgTable GetCommandLineArg(option, number) |  |
| `GetCurrentUIState` | state GetCurrentUIState() - returns 'splash', 'frontend' or 'game' depending on the current state of the ui |  |
| `GetCursor` | GetCursor() |  |
| `GetDepositsAroundPoint` | (X, Z, Radius, Type) |  |
| `GetDisplayScale` | number GetDisplayScale() - the system's scale of the display the game window is on: 1.0 at 100 %, 1.5 at 150 %. Absent on the original executable. | 2026.11.014 |
| `GetEconomyTotals` | table GetEconomyTotals() |  |
| `GetEngineInfo` | table GetEngineInfo() - the engine running the UI: Name 'faf-re', Version (release or nightly tag), Commit, TestedGameVersions (the FAF game versions its replay checks play), OldestGameVersion and LatestGameVersion (the FAF game versions whose engine patches it carries), FafClientStart (FAF's client started this game or replay). Absent on the original executable. | 2026.11.014 |
| `GetFireState` | Get the right fire state for the units passed in |  |
| `GetFocusArmy` | GetFocusArmy() |  |
| `GetFrame` | frame GetFrame(int head) - return the root UI frame for a given head |  |
| `GetFrontEndData` | GetFrontEndData(key) |  |
| `GetGameSpeed` | Return the current game speed |  |
| `GetGameTime` | string GetGameTime() - returns a formatted string displaying the time the game has been played |  |
| `GetGameTimeSeconds` | float GetGameTimeSeconds() - returns game time in seconds |  |
| `GetHighlightCommand` | GetHighlightCommand() - return table of command or nil |  |
| `GetIdleEngineers` | table GetIdleEngineers() - return a table of idle engineer units for the army |  |
| `GetIdleFactories` | table GetIdleFactories() - return a table of idle factory units for the army |  |
| `GetInputCapture` | control GetInputCapture() - returns the current capture control, or nil if none |  |
| `GetIsAutoMode` | See if anyone in the list is auto building |  |
| `GetIsAutoSurfaceMode` | See if anyone in the list is auto surfacing |  |
| `GetIsPaused` | Is anyone ins this list builder paused? |  |
| `GetIsSubmerged` | Determine if units are submerged (-1), not submerged(1) or unable to tell (0) |  |
| `GetMouseScreenPos` | vector GetMouseScreenPos() |  |
| `GetMouseWorldPos` | vector GetMouseWorldPos() |  |
| `GetMovieVolume` | GetMovieVolume() |  |
| `GetNumRootFrames` | int GetNumRootFrames() - returns the current number of root frames (typically one per head |  |
| `GetOptions` | obj GetOptions() |  |
| `GetPreference` | obj GetPreference(string, [default]) |  |
| `GetRenderFeatures` | GetRenderFeatures() - the renderer features of the active graphics API, for the Options screen | 2026.12.001 |
| `GetReplayKeyframeTicks` | table GetReplayKeyframeTicks() - the ticks with a keyframe to move back to, in order. | 2026.11.014 |
| `GetReplayMomentLines` | table, bool GetReplayMomentLines(from) - the replay's key moments found ahead of the viewer, as lines of text, from line `from` (1 if not given) on, empty when nothing prepares the replay ahead; and whether more can come (the hidden process still runs). Absent on the original executable. | next release |
| `GetReplayTotalTicks` | int GetReplayTotalTicks() - the replay's length in ticks; 0 when not known. | 2026.11.014 |
| `GetResourceSharing` | bool GetResourceSharing() |  |
| `GetRolloverInfo` | rolloverInfo GetRolloverInfo() |  |
| `GetScriptBit` | Get the state for the script big |  |
| `GetSelectedUnits` | table GetSelectedUnits() - return a table of the currently selected units |  |
| `GetSessionClients` | GetSessionClients() -- return a table of the various clients in the current session. |  |
| `GetSimRate` | number GetSimRate() |  |
| `GetSimTicksPerSecond` | int GetSimTicksPerSecond() |  |
| `GetSpecialFileInfo` | table GetSpecialFileInfo(string profileName, string basename, string type) - get information on a profile based file, nil if unable to find |  |
| `GetSpecialFilePath` | string GetSpecialFilePath(string profilename, string filename, string type) - Given the base name of a special file, retuns the complete path |  |
| `GetSpecialFiles` | table GetSpecialFiles(string type)- returns a table of strings which are the names of files in special locations (currently SaveFile, Replay) |  |
| `GetSpecialFolder` | string GetSpecialFolder(string type) |  |
| `GetSystemTime` | string GetSystemTime() - returns a formatted string displaying the System time |  |
| `GetSystemTimeSeconds` | float GetSystemTimeSeconds() - returns System time in seconds |  |
| `GetTextureDimensions` | width, height GetTextureDimensions(filename, border = 1) |  |
| `GetTimeForProfile` | (OriginTime) |  |
| `GetUIControlsAlpha` | float GetUIControlsAlpha() -- get the alpha multiplier for 2d UI controls |  |
| `GetUnitById` | GetUnitById(id) |  |
| `GetUnitCommandData` | orders, buildableCategories, GetUnitCommandData(unitSet) -- given a set of units, gets the union of orders and unit categories (for determining builds) |  |
| `GetUnitCommandFromCommandCap` | string GetUnitCommandFromCommandCap(string) - given a RULEUCC type command, return the equivalent UNITCOMMAND command |  |
| `GetValidAttackingUnits` | table GetValidAttackingUnits() - return a table of the currently selected units |  |
| `GetVolume` | float GetVolume(category) |  |
| `GpgNetActive` | bool GpgNetActive() |  |
| `GpgNetSend` | GpgNetSend(cmd,args...) |  |
| `HasCommandLineArg` | HasCommandLineArg(option) |  |
| `HasLocalizedVO` | HasLocalizedVO(languageCode) |  |
| `IncreaseBuildCountInQueue` | DecreaseBuildCountInQueue(queueIndex, count) |  |
| `InternalCreateBitmap` | InternalCreateBitmap(luaobj,parent) -- for internal use by CreateBitmap() |  |
| `InternalCreateBorder` | InternalCreateBorder(luaobj,parent) -- for internal use by CreateBorder() |  |
| `InternalCreateDiscoveryService` | InternalCreateDiscoveryService(class) |  |
| `InternalCreateDragger` | InternalCreateDragger(luaobj) -- for internal use by CreateDragger() |  |
| `InternalCreateEdit` | InternalCreateEdit(luaobj,parent) |  |
| `InternalCreateFrame` | InternalCreateFrame(luaobj) -- For internal use by CreateFrame() |  |
| `InternalCreateGroup` | InternalCreateGroup(luaobj,parent) -- For internal use by CreateGroup() |  |
| `InternalCreateHistogram` | InternalCreateHistogram(luaobj,parent) -- For internal use by CreateHistogram() |  |
| `InternalCreateItemList` | InternalCreateItemList(luaobj,parent) -- for internal use by CreateItemList() |  |
| `InternalCreateLobby` | InternalCreateLobby(class, string protocol, int localPort, int maxConnections, string playerName, string playerUID, Boxed&lt;weak_ptr&lt;INetNATTraversalProvider&gt; &gt; natTraversalProvider) |  |
| `InternalCreateMapPreview` | InternalCreateMapPreview(luaobj,parent) |  |
| `InternalCreateMesh` | InternalCreateMesh(luaobj,parent) -- for internal use by CreateMesh() |  |
| `InternalCreateMovie` | InternalCreateMovie(luaobj,parent) -- for internal use by CreateMovie() |  |
| `InternalCreateScrollbar` | InternalCreateScrollbar(luaobj,parent,axis) -- for internal use by CreateScrollBar() |  |
| `InternalCreateText` | InternalCreateText(luaobj,parent) |  |
| `InternalCreateWldUIProvider` | InternalCreateWldUIProvider(luaobj) - create the C++ script object |  |
| `InternalCreateWorldMesh` | InternalCreateWorldMesh(luaobj) -- for internal use by WorldMesh() |  |
| `InternalSaveGame` | InternalSaveGame(filename, friendlyname, oncompletion) -- save the current session. |  |
| `IsAlly` | IsAlly(army1,army2) |  |
| `IsEnemy` | IsEnemy(army1,army2) |  |
| `IsKeyDown` | IsKeyDown(keyCode) |  |
| `IsNeutral` | IsNeutral(army1,army2) |  |
| `IsObserver` | IsObserver() |  |
| `IssueBlueprintCommand` | IssueBlueprintCommand(command, blueprintid, count, clear = false) |  |
| `IssueCommand` | IssueCommand(command,[string],[clear]) |  |
| `IssueDockCommand` | IssueDockCommand(clear) |  |
| `IssueUnitCommand` | IssueUnitCommand(unitList,command,[string],[clear]) |  |
| `IsTransportPreOrdersEnabled` | IsTransportPreOrdersEnabled() -&gt; bool - returns whether transport cargo pre-orders and drop ghosts are enabled |  |
| `KeycodeMauiToMSW` | int KeycodeMauiToMSW(int) - given a char code from a key event, returns the MS Windows char code |  |
| `KeycodeMSWToMaui` | int KeycodeMSWToMaui(int) - given a MS Windows char code, returns the Maui char code |  |
| `LaunchGPGNet` | LaunchGPGNet() |  |
| `LaunchReplaySession` | bool LaunchReplaySession(filename) - starts a replay of a given file, returns false if unable to launch |  |
| `LaunchSinglePlayerSession` | LaunchSinglePlayerSession(sessionInfo) -- launch a new single player session. |  |
| `LoadFont` | string LoadFont(path) - load a .ttf or .otf under /mods/&lt;mod&gt;/fonts/ and return the family to pass to SetFont, or nil when it is refused | 2026.11.014 |
| `LoadSavedGame` | bool LoadSavedGame(filename) |  |
| `MapBorderAdd` | MapBorderAdd(blueprintid) |  |
| `MapBorderClear` | MapBorderClear() |  |
| `OpenURL` | OpenURL(string) - open the default browser window to the specified URL |  |
| `ParseEntityCategory` | parse a string to generate a new entity category |  |
| `PauseSound` | PauseSound(categoryString,bPause) |  |
| `PauseVoice` | PauseVoice(categoryString,bPause) |  |
| `PlaySound` | handle = PlaySound(sndParams,prepareOnly) |  |
| `PlayTutorialVO` | PlayTutorialVO(params) |  |
| `PlayVoice` | PlayVoice(params,duck) |  |
| `PostDragger` | PostDragger(originFrame, keycode, dragger) Make 'dragger' the active dragger from a particular frame. You can pass nil to cancel the current dragger. |  |
| `PrefetchSession` | PrefetchSession(mapname, mods, hipri) -- start a background load with the given map and mods. If hipri is true, this will interrupt any previous loads in progress. |  |
| `print` | Print a log message |  |
| `QueueMoveCommand` | QueueMoveCommand(commandId, targetCommandId) | 2026.11.016 |
| `QueueTakeFirst` | QueueTakeFirst(commandId) | 2026.11.016 |
| `Random` | Random([[min,] max]) |  |
| `RemoveConsoleOutputReciever` | RemoveConsoleOutputReciever(handler) |  |
| `RemoveFromSessionExtraSelectList` | Remove unit from the session extra select list |  |
| `RemoveInputCapture` | RemoveInputCapture(control) - remove the control from the capture array (always first from back) |  |
| `RemoveProfileDirectories` | RemoveProfileDirectories(string profile) - Removes the profile directory and all special files |  |
| `RemoveSpecialFile` | RemoveSpecialFile(string profilename, string basename, string type) - remove a profile based file from the disc |  |
| `RenderOverlayEconomy` | RenderOverlayEconomy(bool) |  |
| `RenderOverlayIntel` | RenderOverlayIntel(bool) |  |
| `RenderOverlayMilitary` | RenderOverlayMilitary(bool) |  |
| `ReplayCancelSeek` | ReplayCancelSeek() - stops a seek where it is. | 2026.11.014 |
| `ReplaySeek` | ReplaySeek(tick) - moves the replay to a tick, either way, keeping the view. | 2026.11.014 |
| `ReplaySeekKind` | string ReplaySeekKind(tick) - what ReplaySeek(tick) would do now: 'load' a keyframe or 'play' forward; nil when nothing or not known yet. | 2026.11.014 |
| `ReplaySeekProgress` | table ReplaySeekProgress() - targetTick, currentTick, progress, restarting; nil when not seeking. | 2026.11.014 |
| `RestartSession` | RestartSession() - Restart the current mission/skirmish/etc |  |
| `SavePreferences` | SavePreferences() |  |
| `SelectCargoUnits` | SelectCargoUnits(unitList, [addToCurSel]) | 2026.11.016 |
| `SelectUnits` | Select the specified units |  |
| `SessionCanRestart` | Return true iff the active session can be restarted. |  |
| `SessionEndGame` | End the current game session. The session says active, we just disconnect from everyone else and freeze play. |  |
| `SessionGetCommandSourceNames` | Return a table of command sources. |  |
| `SessionGetLocalCommandSource` | Return the local command source. Returns 0 if the local client can't issue commands. |  |
| `SessionGetScenarioInfo` | Return the table of scenario info that was originally passed to the sim on launch. |  |
| `SessionIsActive` | Return true iff there is a session currently running |  |
| `SessionIsBeingRecorded` | Return true iff the active session is a being recorded. |  |
| `SessionIsGameOver` | Return true iff the session has been won or lost yet. |  |
| `SessionIsMultiplayer` | Return true iff the active session is a multiplayer session. |  |
| `SessionIsObservingAllowed` | Return true iff observing is allowed in the active session. |  |
| `SessionIsPaused` | Return true iff the session is paused. |  |
| `SessionIsReplay` | Return true iff the active session is a replay session. |  |
| `SessionRequestPause` | Pause the world simulation. |  |
| `SessionResume` | Resume the world simulation. |  |
| `SessionSendChatMessage` | SessionSendChatMessage([client-or-clients,] message) |  |
| `SetActiveBuildTemplate` | set this as an active build template. |  |
| `SetAutoMode` | See if anyone in the list is auto building |  |
| `SetAutoSurfaceMode` | See if anyone in the list is auto surfacing |  |
| `SetCurrentFactoryForQueueDisplay` | currentQueueTable SetCurrentFactoryForQueueDisplay(unit) |  |
| `SetCursor` | SetCursor(cursor) |  |
| `SetFireState` | Set the specific fire state for the units passed in |  |
| `SetFocusArmy` | SetFocusArmy(armyIndex or -1) |  |
| `SetFrontEndData` | SetFrontEndData(key, data) |  |
| `SetGameSpeed` | Set the desired game speed |  |
| `SetInvertMidMouseButton` | SetInvertMidMouseButton |  |
| `SetMovieVolume` | SetMovieVolume(volume): 0.0 - 2.0 |  |
| `SetOverlayFilter` | SetOverlayFilter() |  |
| `SetOverlayFilters` | SetOverlayFilters(list) |  |
| `SetPaused` | Pause builders in this list |  |
| `SetPreference` | SetPreference(string, obj) |  |
| `SetUIControlsAlpha` | SetUIControlsAlpha(float alpha) -- set the alpha multiplier for 2d UI controls |  |
| `SetVolume` | SetVolume(category, volume) |  |
| `SimCallback` | SimCallback(callback[,bool]): Execute a lua function in sim callback = { Func = function name (in the SimCallbacks.lua module) to call Args = Arguments as a lua object } If bool is specified and true, sends the current selection with the command |  |
| `SoundIsPrepared` | bool = SoundIsPrepared(handle) |  |
| `StartSound` | StartSound(handle) |  |
| `StopAllSounds` | StopAllSounds |  |
| `StopSound` | StopSound(handle,[immediate=false]) |  |
| `SyncPlayableRect` | SyncPlayableRect(region) |  |
| `TeamColorMode` | TeamColorMode(bool) |  |
| `ToggleFireState` | Set the right fire state for the units passed in |  |
| `ToggleScriptBit` | Set the right fire state for the units passed in |  |
| `UISelectAndZoomTo` | UISelectAndZoomTo(userunit,[seconds]) |  |
| `UISelectionByCategory` | UISelectionByCategory(expression, addToCurSel, inViewFrustum, nearestToMouse, mustBeIdle) - selects units based on a category expression |  |
| `UIZoomTo` | UIZoomTo(units,[seconds]) |  |
| `UnProject` | VECTOR3 UnProject(self,VECTOR2) |  |
| `ValidateIPAddress` | str = ValidateIPAddress(ipaddr) |  |
| `ValidateUnitsList` | Validate a list of units |  |
| `WorldIsLoading` | bool = WorldIsLoading() |  |
| `WorldIsPlaying` | bool = WorldIsPlaying() |  |

## `_` functions

| Function | Help | Added |
|---|---|---|
| `_c_CreateCursor` | _c_CreateCursor(luaobj,spec) |  |
| `_c_CreateDecal` | Create a decal in the user layer |  |

## CameraImpl

| Function | Help | Added |
|---|---|---|
| `CameraImpl:DisableEaseInOut` | Camera:DisableEaseInOut() |  |
| `CameraImpl:EnableEaseInOut` | Camera:EnableEaseInOut() |  |
| `CameraImpl:GetFocusPosition` | Camera:GetFocusPosition() |  |
| `CameraImpl:GetMaxZoom` | Camera:GetMaxZoom() |  |
| `CameraImpl:GetMinZoom` | Camera:GetMinZoom() |  |
| `CameraImpl:GetTargetZoom` | Camera:GetTargetZoom() |  |
| `CameraImpl:GetZoom` | Camera:GetZoom() |  |
| `CameraImpl:HoldRotation` | Camera:HoldRotation() |  |
| `CameraImpl:MoveTo` | Camera:MoveTo(position, orientationHPR, zoom, seconds) |  |
| `CameraImpl:MoveToRegion` | Camera:MoveTo(region[,seconds]) |  |
| `CameraImpl:NoseCam` | Camera:NoseCam(ent,pitchAdjust,zoom,seconds,transition) |  |
| `CameraImpl:Reset` | Camera:Reset() |  |
| `CameraImpl:RestoreSettings` | Camera:RestoreSettings(settings) |  |
| `CameraImpl:RevertRotation` | Camera:RevertRotation() |  |
| `CameraImpl:SaveSettings` | Camera:SaveSettings() |  |
| `CameraImpl:SetAccMode` | Camera:SetAccMode(accTypeName) |  |
| `CameraImpl:SetMaxZoomMult` | Camera:SetMaxZoomMult() - set zoom scale to allow zooming past or before the point where map fills control |  |
| `CameraImpl:SetTargetZoom` | Camera:SetTargetZoom(zoom) |  |
| `CameraImpl:SetZoom` | Camera:SetZoom(zoom,seconds) |  |
| `CameraImpl:SnapTo` | Camera:SnapTo(position, orientationHPR, zoom) |  |
| `CameraImpl:Spin` | Camera:Spin(headingRate[,zoomRate]) |  |
| `CameraImpl:TargetEntities` | Camera:TargetEntities(ents,zoom,seconds) |  |
| `CameraImpl:TrackEntities` | Camera:TrackEntities(ents,zoom,seconds) |  |
| `CameraImpl:UseGameClock` | Camera:UseGameClock() |  |
| `CameraImpl:UseSystemClock` | Camera:UseSystemClock() |  |

## CDiscoveryService

| Function | Help | Added |
|---|---|---|
| `CDiscoveryService:Destroy` | CDiscoveryService.Destory(self) |  |
| `CDiscoveryService:GetGameCount` | CDiscoveryService.GetCount(self) |  |
| `CDiscoveryService:Reset` | CDiscoveryService.Reset(self) |  |

## CLobby

| Function | Help | Added |
|---|---|---|
| `CLobby:BroadcastData` | void CLobby.BradcastData(self,table) |  |
| `CLobby:ConnectToPeer` | void CLobby.ConnectToPeer(self,address,name,uid |  |
| `CLobby:DebugDump` | void CLobby.DebugDump() |  |
| `CLobby:Destroy` | CLobby.Destroy(self) |  |
| `CLobby:DisconnectFromPeer` | void CLobby.DisconnectFromPeer(self,uid |  |
| `CLobby:EjectPeer` | void CLobby.EjectPeer(self,targetID,reason) |  |
| `CLobby:GetLocalPlayerID` | int CLobby.GetLocalPlayerID(self) |  |
| `CLobby:GetLocalPlayerName` | string CLobby.GetLocalPlayerName(self) |  |
| `CLobby:GetLocalPort` | int-or-nil CLobby.GetLocalPort(self) |  |
| `CLobby:GetPeer` | table CLobby.GetPeer(self,uid) |  |
| `CLobby:GetPeers` | table CLobby.GetPeers(self) |  |
| `CLobby:HostGame` | void CLobby.HostGame(self) |  |
| `CLobby:IsHost` | bool CLobby.IsHost(self) |  |
| `CLobby:JoinGame` | void CLobby.JoinGame(self, string-or-boxedInt32 address, string-or-nil remotePlayerName, string remotePlayerUID) |  |
| `CLobby:LaunchGame` | void CLobby.LaunchGame(self,gameConfig) |  |
| `CLobby:MakeValidGameName` | string CLobby.MakeValidGameName(self,origName) |  |
| `CLobby:MakeValidPlayerName` | string CLobby.MakeValidPlayerName(self,uid,origName) |  |
| `CLobby:SendData` | void CLobby.SendData(self,targetID,table) |  |

## CLuaWldUIProvider

| Function | Help | Added |
|---|---|---|
| `CLuaWldUIProvider:Destroy` | WldUIProvider:Destroy() - destroy the wldUIProvider |  |

## CMauiBitmap

| Function | Help | Added |
|---|---|---|
| `CMauiBitmap:GetFrame` | int GetFrame() |  |
| `CMauiBitmap:GetNumFrames` | GetNumFrames() |  |
| `CMauiBitmap:InternalSetSolidColor` | Bitmap:InternalSetSolidColor(color) |  |
| `CMauiBitmap:Loop` | Loop(bool) |  |
| `CMauiBitmap:Play` | Play() |  |
| `CMauiBitmap:SetBackwardPattern` | SetBackwardPattern() |  |
| `CMauiBitmap:SetBars` | Bitmap:SetBars(bars\|nil) - filled rectangles drawn as GPU shapes where the GPU can, five values each: left, top, width, height in screen pixels from the bitmap's top-left, and a colour; replaces a SetPlot graph | next release |
| `CMauiBitmap:SetColorMask` | Bitmap:SetColorMask(color) |  |
| `CMauiBitmap:SetForwardPattern` | SetForwardPattern() |  |
| `CMauiBitmap:SetFrame` | SetFrame(int) |  |
| `CMauiBitmap:SetFramePattern` | SetFramePattern(pattern) |  |
| `CMauiBitmap:SetFrameRate` | CMauiBitmap:SetFrameRate(frameRate) |  |
| `CMauiBitmap:SetLoopPingPongPattern` | SetLoopPingPongPattern() |  |
| `CMauiBitmap:SetNewTexture` | Bitmap:SetNewTexture(filename(s), border=1) |  |
| `CMauiBitmap:SetPicture` | bool Bitmap:SetPicture(name\|nil[, color[, strokeScale]]) - a picture of the interface's vector pack drawn by the GPU in place of the texture, `color` its currentColor, its strokes `strokeScale` times as wide; false when it can't be (no pack, no such picture, no GPU path): the texture stays | next release |
| `CMauiBitmap:SetPingPongPattern` | SetPingPongPattern() |  |
| `CMauiBitmap:SetPlot` | Bitmap:SetPlot(values\|nil, top, lineColor, lineWidth[, fillColor[, slots]]) - a line graph across the bitmap drawn as GPU shapes where the GPU can: values spread evenly, the last at the right edge over `slots` places, `top` at the top; widths in design units | next release |
| `CMauiBitmap:SetShapes` | Bitmap:SetShapes(layers\|nil[, scale]) - vector layers drawn in place of the texture where the GPU can, each { kind = 'box'\|'line'\|'circle', l, t, r, b, w, h, cut, round, notch, fill, scan, line, core, glow, halo, haloBlur, intensity, wash, washColor, washAlpha, washBlur, edge, edgeColor, shadow, shadowAlpha, shadowDrop, alpha, points, anchor }, lengths in design units times scale | next release |
| `CMauiBitmap:SetTiled` | SetTiled(bool) |  |
| `CMauiBitmap:SetUV` | Bitmap:SetUV(float u0, float v0, float u1, float v1) |  |
| `CMauiBitmap:ShareTextures` | ShareTextures(bitmap) - allows two bitmaps to use the same textures |  |
| `CMauiBitmap:Stop` | Stop() |  |
| `CMauiBitmap:UseAlphaHitTest` | UseAlphaHitTest(bool) |  |

## CMauiBorder

| Function | Help | Added |
|---|---|---|
| `CMauiBorder:SetNewTextures` | SetNewTextures(vertical, horizontal, upperLeft, upperRight, lowerLeft, lowerRight) |  |
| `CMauiBorder:SetSolidColor` | SetSolidColor(color) |  |

## CMauiControl

| Function | Help | Added |
|---|---|---|
| `CMauiControl:AbandonKeyboardFocus` | AbandonKeyboardFocus() |  |
| `CMauiControl:AcquireKeyboardFocus` | AcquireKeyboardFocus(bool blocksKeyDown) |  |
| `CMauiControl:ApplyFunction` | ApplyFunction(func) - applys a function to this control and all children, function will recieve the control object as the only parameter |  |
| `CMauiControl:ClearChildren` | ClearChildren() |  |
| `CMauiControl:Destroy` | Control:Destroy() -- destroy a control. |  |
| `CMauiControl:DisableHitTest` | Control:DisableHitTest([recursive]) -- hit testing will be skipped for this control |  |
| `CMauiControl:Dump` | Dump |  |
| `CMauiControl:EnableHitTest` | Control:EnableHitTest([recursive]) -- hit testing will be checked for this control |  |
| `CMauiControl:GetAlpha` | float GetAlpha() |  |
| `CMauiControl:GetClip` | bool Control:GetClip() -- return whether child controls are clipped to this control's bounds | next release |
| `CMauiControl:GetCurrentFocusControl` | GetCurrentFocusControl() |  |
| `CMauiControl:GetName` | string GetName() |  |
| `CMauiControl:GetParent` | Control:GetParent() -- return the parent of this control, or nil if it doesn't have one. |  |
| `CMauiControl:GetRenderPass` | int GetRenderPass() |  |
| `CMauiControl:GetRootFrame` | Frame GetRootFrame() |  |
| `CMauiControl:Hide` | Control:Hide() -- stop rendering and hit testing the control |  |
| `CMauiControl:HitTest` | bool HitTest(x, y) - given x,y coordinates, tells you if the control is under the coordinates |  |
| `CMauiControl:IsHidden` | Control:IsHidden() -- determine if the control is hidden |  |
| `CMauiControl:IsHitTestDisabled` | Control:IsHitTestDisabled() -- determine if hit testing is disabled |  |
| `CMauiControl:IsTransitioning` | bool Control:IsTransitioning() - whether a transition of this control runs | next release |
| `CMauiControl:NeedsFrameUpdate` | bool NeedsFrameUpdate() |  |
| `CMauiControl:SetAlpha` | SetAlpha(float, children) - Set the alpha of a given control, if children is true, also sets childrens alpha |  |
| `CMauiControl:SetClip` | Control:SetClip(bool) -- clip child quads and lines (and axis-aligned glyphs) to this control's bounds | next release |
| `CMauiControl:SetHidden` | Control:SetHidden() -- set the hidden state of the control |  |
| `CMauiControl:SetHideTransition` | Control:SetHideTransition(spec\|nil) - the transition Hide() plays before the control leaves the screen; IsHidden() is true at once | next release |
| `CMauiControl:SetName` | SetName(string) |  |
| `CMauiControl:SetNeedsFrameUpdate` | SetNeedsFrameUpdate(bool needsIt) |  |
| `CMauiControl:SetParent` | Control:SetParent(newParentControl) -- change the control's parent |  |
| `CMauiControl:SetRenderPass` | int SetRenderPass() |  |
| `CMauiControl:SetShowTransition` | Control:SetShowTransition(spec\|nil) - the transition Show() plays (see Transition) | next release |
| `CMauiControl:Show` | Control:Show() -- start rendering and hit testing the control |  |
| `CMauiControl:Transition` | Control:Transition(spec) - fades, slides or scales the control and its children as drawn, in the engine: { alpha, x, y, scale (each a target, or { from, to }), seconds = 0.2, delay = 0, ease = 'out' ('linear', 'in', 'inout', 'back'), notify = false (calls OnTransitionDone(self, leaving) at the end) }. Layout and hit test stay. | next release |

## CMauiCursor

| Function | Help | Added |
|---|---|---|
| `CMauiCursor:Hide` | Cursor:Show() |  |
| `CMauiCursor:ResetToDefault` | Cursor:ResetToDefault() |  |
| `CMauiCursor:SetDefaultTexture` | Cursor:SetDefaultTexture(filename, hotspotX, hotspotY) |  |
| `CMauiCursor:SetNewTexture` | Cursor:SetTexture(filename, hotspotX, hotspotY) |  |
| `CMauiCursor:Show` | Cursor:Show() |  |

## CMauiEdit

| Function | Help | Added |
|---|---|---|
| `CMauiEdit:AbandonFocus` | AbandonFocus() |  |
| `CMauiEdit:AcquireFocus` | AcquireFocus() |  |
| `CMauiEdit:ClearText` | Edit:ClearText() |  |
| `CMauiEdit:DisableInput` | Edit:Disable() |  |
| `CMauiEdit:EnableInput` | Edit:EnableInput() |  |
| `CMauiEdit:GetBackgroundColor` | color Edit:GetBackgroundColor() |  |
| `CMauiEdit:GetCaretColor` | color Edit:GetCaretColor() |  |
| `CMauiEdit:GetCaretPosition` | int GetCaretPosition |  |
| `CMauiEdit:GetFontHeight` | int GetFontHeight() |  |
| `CMauiEdit:GetForegroundColor` | color Edit:GetForegroundColor() |  |
| `CMauiEdit:GetHighlightBackgroundColor` | color GetHighlightBackgroundColor() |  |
| `CMauiEdit:GetHighlightForegroundColor` | color GetHighlightForegroundColor() |  |
| `CMauiEdit:GetMaxChars` | int Edit:GetMaxChars() |  |
| `CMauiEdit:GetStringAdvance` | number Edit:GetAdvance(string) - get the advance of a string using the same font as the control |  |
| `CMauiEdit:GetText` | string Edit:GetText() |  |
| `CMauiEdit:IsBackgroundVisible` | bool Edit:IsBackgroundVisible() |  |
| `CMauiEdit:IsCaretVisible` | bool Edit:IsCaretVisible() |  |
| `CMauiEdit:IsEnabled` | bool Edit:IsEnabled() |  |
| `CMauiEdit:SetCaretCycle` | edit:SetCaretCycle(float seconds, uint32 minAlpha, uint32 maxAlpha) |  |
| `CMauiEdit:SetCaretPosition` | SetCaretPosition(int) |  |
| `CMauiEdit:SetDropShadow` | SetDropShadow(bool) |  |
| `CMauiEdit:SetMaxChars` | Edit:SetMaxChars(int size) |  |
| `CMauiEdit:SetNewBackgroundColor` | Edit:SetNewBackgroundColor(color) |  |
| `CMauiEdit:SetNewCaretColor` | Edit:SetNewCaretColor(color) |  |
| `CMauiEdit:SetNewFont` | Edit:SetNewFont(family, pointsize) |  |
| `CMauiEdit:SetNewForegroundColor` | Edit:SetNewForegroundColor(color) |  |
| `CMauiEdit:SetNewHighlightBackgroundColor` | SetNewHighlightBackgroundColor(color) |  |
| `CMauiEdit:SetNewHighlightForegroundColor` | SetNewHightlightForegroundColor(color) |  |
| `CMauiEdit:SetText` | Edit:SetText(string text) |  |
| `CMauiEdit:ShowBackground` | Edit:ShowBackground(bool) |  |
| `CMauiEdit:ShowCaret` | Edit:ShowCaret(bool) |  |

## CMauiFrame

| Function | Help | Added |
|---|---|---|
| `CMauiFrame:GetTargetHead` | int GetTargetHead() |  |
| `CMauiFrame:GetTopmostDepth` | float GetTopmostDepth() |  |
| `CMauiFrame:SetTargetHead` | CMauiFrame:SetTargetHead(targetHead) |  |

## CMauiHistogram

| Function | Help | Added |
|---|---|---|
| `CMauiHistogram:SetData` | SetData(dataTable) |  |
| `CMauiHistogram:SetXIncrement` | CMauiHistogram:SetXIncrement(increment) |  |
| `CMauiHistogram:SetYIncrement` | CMauiHistogram:SetYIncrement(increment) |  |

## CMauiItemList

| Function | Help | Added |
|---|---|---|
| `CMauiItemList:AddItem` | itemlist = ItemList:AddItem('newitem') Add an new item to an itemlist. The new item must be a string. Returns the itemlist itself so you can chain calls. |  |
| `CMauiItemList:DeleteAllItems` | itemlist = ItemList:DeleteAllItems() |  |
| `CMauiItemList:DeleteItem` | itemlist = ItemList:DeleteItem(index) |  |
| `CMauiItemList:Empty` | bool ItemList:Empty() |  |
| `CMauiItemList:GetItem` | CMauiItemList:GetItem(index) |  |
| `CMauiItemList:GetItemCount` | int ItemList:GetItemCount() |  |
| `CMauiItemList:GetRowHeight` | float ItemList:GetRowHeight() |  |
| `CMauiItemList:GetSelection` | index = ItemList:GetSelection() |  |
| `CMauiItemList:GetStringAdvance` | number ItemList:GetAdvance(string) - get the advance of a string using the same font as the control |  |
| `CMauiItemList:ModifyItem` | itemlist = ItemList:ModifyItem(index, string) |  |
| `CMauiItemList:NeedsScrollBar` | bool NeedsScrollBar() - returns true if a scrollbar is needed, else false |  |
| `CMauiItemList:ScrollToBottom` | ItemList:ScrollToBottom() |  |
| `CMauiItemList:ScrollToTop` | ItemList:ScrollToTop() |  |
| `CMauiItemList:SetNewColors` | CMauiItemList:SetNewColors(foreground, background, selectedForeground, selectedBackground, highlightForeground, highlightBackground) |  |
| `CMauiItemList:SetNewFont` | ItemList:SetNewFont(family, pointsize) -- set the font to use in this ItemList control |  |
| `CMauiItemList:SetSelection` | CMauiItemList:SetSelection(index) |  |
| `CMauiItemList:ShowItem` | ItemList:ShowItem(index) |  |
| `CMauiItemList:ShowMouseoverItem` | ShowMouseoverItem(bool) - enable or disable the showing of the mouseover item |  |
| `CMauiItemList:ShowSelection` | ShowSelection(bool) - enable or disable the highlighting of the selected item |  |

## CMauiLuaDragger

| Function | Help | Added |
|---|---|---|
| `CMauiLuaDragger:Destroy` | Dragger:Destroy() -- destroy this dragger |  |

## CMauiMesh

| Function | Help | Added |
|---|---|---|
| `CMauiMesh:SetMesh` | SetMesh(meshBPName) |  |
| `CMauiMesh:SetOrientation` | SetOrientation(quaternion) |  |

## CMauiMovie

| Function | Help | Added |
|---|---|---|
| `CMauiMovie:GetFrameRate` | number GetFrameRate() - returns the frame rate of the movie in FPS |  |
| `CMauiMovie:GetNumFrames` | int GetNumFrames() - returns the number of frames in the movie |  |
| `CMauiMovie:InternalSet` | bool Movie:InternalSet(filename) |  |
| `CMauiMovie:IsLoaded` | IsLoaded() |  |
| `CMauiMovie:Loop` | Loop(bool) |  |
| `CMauiMovie:Play` | Play() |  |
| `CMauiMovie:Stop` | Stop() |  |

## CMauiScrollbar

| Function | Help | Added |
|---|---|---|
| `CMauiScrollbar:DoScrollLines` | DoScrollLines(float) |  |
| `CMauiScrollbar:DoScrollPages` | DoScrollPages(float) |  |
| `CMauiScrollbar:SetNewTextures` | SetNewTextures(backgroundTexture, thumbMiddleTexture, thumbTopTexture, thumbBottomTexture) |  |
| `CMauiScrollbar:SetScrollable` | Scrollbar:SetScrollable(scrollable) -- set the scrollable object connected to this scrollbar |  |

## CMauiText

| Function | Help | Added |
|---|---|---|
| `CMauiText:GetStringAdvance` | number Text:GetAdvance(string) - get the advance of a string using the same font as the text control |  |
| `CMauiText:GetText` | string Text:GetText() |  |
| `CMauiText:GetTextScale` | number Text:GetTextScale() | 2026.11.014 |
| `CMauiText:SetCenteredHorizontally` | Text:SetCenteredHorizontally(bool) |  |
| `CMauiText:SetCenteredVertically` | Text:SetCenteredVertically(bool) |  |
| `CMauiText:SetDropShadow` | Text:SetDropShadow(bool) |  |
| `CMauiText:SetEllipsis` | Text:SetEllipsis(bool) - with SetClipToWidth, a text wider than the control ends in '...' at the last whole character that fits, instead of being cut through a letter | next release |
| `CMauiText:SetNewClipToWidth` | SetNewClipToWidth(bool) - will cause the control to only render as many charachters as fit in its width |  |
| `CMauiText:SetNewColor` | Text:SetNewColor(color) |  |
| `CMauiText:SetNewFont` | Text:SetNewFont(family, pointsize) |  |
| `CMauiText:SetText` | CMauiText:SetText(text) |  |
| `CMauiText:SetTextScale` | Text:SetTextScale(scale[, pivotX, pivotY]) - draw the text larger or smaller without moving the layout. The pivots say which point of the control stays put, 0 to 1 across it; the middle by default | 2026.11.014 |

## CUIMapPreview

| Function | Help | Added |
|---|---|---|
| `CUIMapPreview:ClearTexture` | CUIMapPreview::ClearTexture() |  |
| `CUIMapPreview:SetTexture` | CUIMapPreview:SetTexture(texture_name) |  |
| `CUIMapPreview:SetTextureFromMap` | CUIMapPreview:SetTextureFromMap(map_name) |  |

## CUIWorldMesh

| Function | Help | Added |
|---|---|---|
| `CUIWorldMesh:Destroy` | WorldMesh:Destroy() -- destroy this world mesh |  |
| `CUIWorldMesh:GetInterpolatedAlignedBox` | Vector WorldMesh:GetInterpolatedAlignedBox() |  |
| `CUIWorldMesh:GetInterpolatedOrientedBox` | Vector WorldMesh:GetInterpolatedOrientedBox() |  |
| `CUIWorldMesh:GetInterpolatedPosition` | Vector WorldMesh:GetInterpolatedPosition() |  |
| `CUIWorldMesh:GetInterpolatedScroll` | Vector WorldMesh:GetInterpolatedScroll() |  |
| `CUIWorldMesh:GetInterpolatedSphere` | Vector WorldMesh:GetInterpolatedSphere() |  |
| `CUIWorldMesh:IsHidden` | bool WorldMesh:IsHidden() |  |
| `CUIWorldMesh:SetAuxiliaryParameter` | WorldMesh:SetAuxiliaryParameter(float param) |  |
| `CUIWorldMesh:SetColor` | WorldMesh:SetColor(bool hidden) |  |
| `CUIWorldMesh:SetFractionCompleteParameter` | WorldMesh:SetFractionCompleteParameter(float param) |  |
| `CUIWorldMesh:SetFractionHealthParameter` | WorldMesh:SetFractionHealthParameter(float param) |  |
| `CUIWorldMesh:SetHidden` | WorldMesh:SetHidden(bool hidden) |  |
| `CUIWorldMesh:SetLifetimeParameter` | WorldMesh:SetLifetimeParameter(float param) |  |
| `CUIWorldMesh:SetMesh` | WorldMesh:SetMesh(meshDesc) |  |
| `CUIWorldMesh:SetScale` | WorldMesh:SetScale(vector scale) |  |
| `CUIWorldMesh:SetStance` | WorldMesh:SetStance(vector position, [quaternion orientation]) |  |

## CUIWorldView

| Function | Help | Added |
|---|---|---|
| `CUIWorldView:__init` | moho.UIWorldView:__init(parent_control, cameraName, depth, isMiniMap, trackCamera) |  |
| `CUIWorldView:CameraReset` | moho.UIWorldView:Reset() |  |
| `CUIWorldView:EnableResourceRendering` | EnableResourceRendering(bool) |  |
| `CUIWorldView:GetRightMouseButtonOrder` | string moho.UIWorldView:GetRightMouseButtonOrder() |  |
| `CUIWorldView:GetScreenPos` | (vector2f\|nil) = GetScreenPos(unit) |  |
| `CUIWorldView:GetsGlobalCameraCommands` | moho.UIWorldView:GetsGlobalCameraCommands(bool getsCommands) |  |
| `CUIWorldView:HasHighlightCommand` | bool moho.UIWorldView:HasHighlightCommand() |  |
| `CUIWorldView:IsCartographic` | bool IsCartographic() |  |
| `CUIWorldView:IsInputLocked` | IsInputLocked(camera) |  |
| `CUIWorldView:IsInView` | WorldView:IsInView(position) | 2026.11.016 |
| `CUIWorldView:IsResourceRenderingEnabled` | bool IsResourceRenderingEnabled() |  |
| `CUIWorldView:LockInput` | LockInput(camera) |  |
| `CUIWorldView:Project` | VECTOR2 Project(self,VECTOR3) - given a point in world space, projects the point to control space |  |
| `CUIWorldView:ProjectMultiple` | WorldView:ProjectMultiple(vectors) |  |
| `CUIWorldView:SetCartographic` | SetCartographic(bool) |  |
| `CUIWorldView:SetCustomRender` | WorldView:SetCustomRender(bool) |  |
| `CUIWorldView:SetHighlightEnabled` | SetHighlightEnabled(bool) |  |
| `CUIWorldView:ShowConvertToPatrolCursor` | bool moho.UIWorldView:ShowConvertToPatrolCursor() |  |
| `CUIWorldView:UnlockInput` | UnlockInput(camera) |  |
| `CUIWorldView:ZoomScale` | ZoomScale(x, y, wheelRot, wheelDelta) - cause the world to zoom based on wheel rotation event |  |

## `FafChat_` functions

| Function | Help | Added |
|---|---|---|
| `FafChat_Channel` | table FafChat_Channel(channel) - a channel's topic and users. | 2026.11.016 |
| `FafChat_Join` | bool, string FafChat_Join(channel) - joins a channel. | 2026.11.016 |
| `FafChat_Leave` | bool, string FafChat_Leave(channel) - leaves a channel. | 2026.11.016 |
| `FafChat_Lines` | table FafChat_Lines(channel, from) - a channel's lines from a number on. | 2026.11.016 |
| `FafChat_Private` | FafChat_Private(nick) - a private conversation with that player among the channels. | 2026.11.016 |
| `FafChat_Say` | bool, string FafChat_Say(channel, text) - says it in the channel. | 2026.11.016 |
| `FafChat_Start` | bool, string FafChat_Start() - signs in to the FAF server's chat. | 2026.11.016 |
| `FafChat_Status` | table FafChat_Status() - the chat's state, nick and channels. | 2026.11.016 |

## `FafGameFiles_` functions

| Function | Help | Added |
|---|---|---|
| `FafGameFiles_ApplyNow` | bool, string FafGameFiles_ApplyNow() - puts the staged FAF game files into place and mounts them, no restart (no game running); then build the front end again (EngineStartFrontEndUI). | 2026.12.001 |
| `FafGameFiles_Prepare` | bool FafGameFiles_Prepare(mod, version, modVersion) - readies FAF's game files of that version (FafGameFiles_State). | 2026.11.016 |
| `FafGameFiles_ReplayVersion` | table, string FafGameFiles_ReplayVersion(path) - a replay's featured mod and game version. | 2026.11.016 |
| `FafGameFiles_State` | table FafGameFiles_State() - the game files download: state, step, message, key, result (init file). | 2026.11.016 |
| `FafGameFiles_Update` | bool, string FafGameFiles_Update() - stages FAF's latest game files for the next start (FafGameFiles_UpdateState). | 2026.12.001 |
| `FafGameFiles_UpdateState` | table FafGameFiles_UpdateState() - the latest game files check: state, step, message, result ('current &lt;version&gt;' or 'staged &lt;version&gt;'), and this start's apply: applied, applyRefused (log lines). | 2026.12.001 |

## `FafLibrary_` functions

| Function | Help | Added |
|---|---|---|
| `FafLibrary_Api` | number FafLibrary_Api(path, query) - reads FAF's API (/data/... or /me); FafLibrary_Job(id).data has it. | 2026.11.016 |
| `FafLibrary_DeleteReview` | number, string FafLibrary_DeleteReview{kind=, review=} - takes the player's review off FAF. | 2026.11.016 |
| `FafLibrary_DownloadReplay` | number FafLibrary_DownloadReplay(gameId, name) - downloads that game's replay; FafLibrary_Job(id) follows it. | 2026.11.016 |
| `FafLibrary_Downloads` | table FafLibrary_Downloads() - the map, mod and replay downloads under way: {kind, name, received, total, waiting, retryIn}. | 2026.12.001 |
| `FafLibrary_Events` | number FafLibrary_Events() - FAF's community events catalogue, as the job's data. | 2026.11.016 |
| `FafLibrary_GenerateMap` | number\|nil, string FafLibrary_GenerateMap{name=} - makes a generated map (FAF's map generator) in the maps folder; FafLibrary_Job(id) follows it. | 2026.12.004 |
| `FafLibrary_HasFetchedMod` | bool FafLibrary_HasFetchedMod(uid) - whether an earlier replay left that mod in the app's cache. | next release |
| `FafLibrary_InstallMap` | number FafLibrary_InstallMap{url=, name=, forGame=} - downloads a map from FAF's vault into the maps folder, mounted at once. | 2026.11.016 |
| `FafLibrary_InstallMod` | number FafLibrary_InstallMod{url=, uid=, name=, forGame=} - downloads a mod from FAF's vault and makes it usable at once. | 2026.11.016 |
| `FafLibrary_Job` | table FafLibrary_Job(id) - a search's or download's state, and its answer once done (then forgotten). | 2026.11.016 |
| `FafLibrary_LocalReplays` | table FafLibrary_LocalReplays() - the replays on this computer: {path, file, source, size, time}. | 2026.11.016 |
| `FafLibrary_LocalTime` | string FafLibrary_LocalTime(when) - seconds since 1970 or an ISO time, as this computer's local time. | 2026.11.016 |
| `FafLibrary_MapPreview` | string, number FafLibrary_MapPreview(folder) - a map's small preview from the content server, as Thumbnail. | 2026.11.016 |
| `FafLibrary_ModsFolder` | string FafLibrary_ModsFolder() - the vault's mods folder on disk. | 2026.11.016 |
| `FafLibrary_MountThumbnails` | bool FafLibrary_MountThumbnails() - makes the pictures downloaded since the last call readable. | 2026.11.016 |
| `FafLibrary_News` | number FafLibrary_News{page=, categories=, list=} - FAF's news posts or categories; FafLibrary_Job(id).data. | 2026.11.016 |
| `FafLibrary_PrepareReplay` | bool, string FafLibrary_PrepareReplay(path) - a file LaunchReplaySession plays (a FAF replay decoded). | 2026.11.016 |
| `FafLibrary_Releases` | number FafLibrary_Releases() - this engine's releases on GitHub, newest first, as the job's data. | 2026.11.016 |
| `FafLibrary_RemoveMap` | bool, string FafLibrary_RemoveMap(folder) - takes a vault map out of the game and off the disk. | 2026.11.016 |
| `FafLibrary_RemoveMod` | bool, string FafLibrary_RemoveMod(folder) - takes a mod out of the game and off the disk. | 2026.11.016 |
| `FafLibrary_ReplayInfo` | table, string FafLibrary_ReplayInfo(path) - what a replay's head says (title, map, players, mods...). | 2026.11.016 |
| `FafLibrary_ReplayLength` | number, string FafLibrary_ReplayLength(path) - the game's length in a replay, in game seconds. | 2026.11.016 |
| `FafLibrary_Report` | number, string FafLibrary_Report{reporter=, player=, text=, game=, time=} - sends the player's report of another player to FAF's moderators. | 2026.11.016 |
| `FafLibrary_SaveReview` | number, string FafLibrary_SaveReview{kind=, subject=, review=, player=, score=, text=} - writes the player's review of a map, mod or game to FAF. | 2026.11.016 |
| `FafLibrary_SearchMods` | number FafLibrary_SearchMods(query) - searches FAF's mod vault; FafLibrary_Job(id) has the answer. | 2026.11.016 |
| `FafLibrary_SearchReplays` | number FafLibrary_SearchReplays(query) - searches FAF's replay vault; FafLibrary_Job(id) has the answer. | 2026.11.016 |
| `FafLibrary_TakeSharedMods` | table FafLibrary_TakeSharedMods() - the UI mods the app took from a computer into the mods folder; their list, nil without any. | next release |
| `FafLibrary_Thumbnail` | string, number FafLibrary_Thumbnail(url) - a picture of FAF's content server: its game path, or a download. | 2026.11.016 |
| `FafLibrary_Upload` | number, string FafLibrary_Upload{kind=, folder=, ranked=} - uploads a vault map or mod folder to FAF. | 2026.11.016 |
| `FafLibrary_UseFetchedMods` | FafLibrary_UseFetchedMods(uids) - the mods in the app's cache that the replay just launched needs, until it ends. | next release |
| `FafLibrary_UtcDate` | string FafLibrary_UtcDate(daysAgo) - the UTC date that many days back, as 2026-10-28T00:00:00Z. | 2026.11.016 |
| `FafLibrary_UtcNow` | number FafLibrary_UtcNow() - seconds since 1970, UTC. | 2026.11.016 |

## `FafOnline_` functions

| Function | Help | Added |
|---|---|---|
| `FafOnline_CancelServerRequest` | bool, string FafOnline_CancelServerRequest() - cancels the player's request for a game on our servers. | 2026.11.016 |
| `FafOnline_CancelSignIn` | FafOnline_CancelSignIn() - stops waiting for the browser's approval. | 2026.11.016 |
| `FafOnline_Contacts` | table FafOnline_Contacts() - friends and foes: online ones with login, country, clan and rating, others by id. | 2026.11.016 |
| `FafOnline_DesktopNotice` | FafOnline_DesktopNotice(title, text) - show a launcher notification while another application has focus. | 2026.12.004 |
| `FafOnline_FeaturedModFiles` | bool, string FafOnline_FeaturedModFiles(mod) - whether the game can play on that featured mod (with a restart). | 2026.11.016 |
| `FafOnline_ForgetServerRequest` | FafOnline_ForgetServerRequest() - drops a finished request once shown. | 2026.11.016 |
| `FafOnline_GameListReady` | bool FafOnline_GameListReady() - whether FAF's lobby has supplied the first game list, even an empty one. | next release |
| `FafOnline_Games` | table FafOnline_Games() - open and running games. With open and a revision, returns changed open games or nil and the current revision. | 2026.11.016 |
| `FafOnline_Host` | bool, string FafOnline_Host{title, map, mod, password, visibility, ratingMin, ratingMax, enforceRating} - hosts a P2P game on FAF. | 2026.11.016 |
| `FafOnline_HostedGame` | table FafOnline_HostedGame() - the game this player hosts (running, status, listed, joining), or nil. | 2026.12.004 |
| `FafOnline_HostServerGame` | bool, string FafOnline_HostServerGame{name, map, scenario, seats, code, port} - hosts a game on a server this game starts, listed on the master server. | 2026.12.004 |
| `FafOnline_Join` | bool, string FafOnline_Join(uid, [password]) - asks FAF to join that game; the match starts in this game. | 2026.11.016 |
| `FafOnline_JoinServer` | bool, string FafOnline_JoinServer(key, [code]) - joins a game on our servers or a player's, or says why not. | 2026.11.016 |
| `FafOnline_LiveReplay` | bool, string FafOnline_LiveReplay([uid, checkOnly]) - check, start, poll or cancel a live replay. | next release |
| `FafOnline_MatchProblem` | FafOnline_MatchProblem(text) - the match's lobby couldn't start the game: logged, and the launcher shows it. | 2026.12.004 |
| `FafOnline_OpenSignInPage` | FafOnline_OpenSignInPage() - hands FAF's sign-in page to the browser (again). | 2026.11.016 |
| `FafOnline_Party` | table FafOnline_Party() - this player's matchmaker party: owner, members, invites. | 2026.11.016 |
| `FafOnline_PartyAccept` | bool, string FafOnline_PartyAccept(id) - joins the party of the player who invited this one. | 2026.11.016 |
| `FafOnline_PartyDecline` | bool, string FafOnline_PartyDecline(id) - forgets a party invite. | 2026.11.016 |
| `FafOnline_PartyInvite` | bool, string FafOnline_PartyInvite(id) - invites a player into this player's matchmaker party. | 2026.11.016 |
| `FafOnline_PartyKick` | bool, string FafOnline_PartyKick(id) - the party's owner removes a member. | 2026.11.016 |
| `FafOnline_PartyLeave` | bool, string FafOnline_PartyLeave() - leaves the matchmaker party. | 2026.11.016 |
| `FafOnline_Player` | table FafOnline_Player(login) - what FAF's lobby said about a player: id, country, clan, ratings; or nil. | 2026.11.016 |
| `FafOnline_Players` | list, number FafOnline_Players(text, limit) - the players online in FAF's lobby whose login holds the text. | 2026.11.016 |
| `FafOnline_PlayReplayOn` | bool, string FafOnline_PlayReplayOn(init, replay) - starts the game again on a replay's own game files (FafGameFiles_Prepare's init file), playing the replay; quit this one after. | 2026.11.016 |
| `FafOnline_Queues` | table FafOnline_Queues() - FAF's matchmaker queues and this player's search. | 2026.11.016 |
| `FafOnline_ReplayFilesDone` | bool FafOnline_ReplayFilesDone() - on a replay's own game files: the replay is over (or there is none), so the game goes back. | 2026.11.016 |
| `FafOnline_RequestServerGame` | bool, string FafOnline_RequestServerGame(table) - asks our control service for a game the player hosts. | 2026.11.016 |
| `FafOnline_RestartGame` | bool, string FafOnline_RestartGame([check]) - starts the game again on the files it was started on (options that take effect at a start), or with check only says whether it could; quit this one after. | next release |
| `FafOnline_RestartOn` | bool, string FafOnline_RestartOn(mod, action) - starts the game again on that featured mod's files, with the action for the new start; quit this one after. | 2026.11.016 |
| `FafOnline_RetryLobby` | bool FafOnline_RetryLobby() - connects to FAF's lobby again now, when the connection failed. | 2026.11.016 |
| `FafOnline_ReturnFromReplayFiles` | bool, string FafOnline_ReturnFromReplayFiles() - on a replay's own game files: starts the game again on the files it was first started on; quit this one after. | 2026.11.016 |
| `FafOnline_ReturnInit` | string FafOnline_ReturnInit() - on a replay's own game files, the init file the game goes back to; else nil. | 2026.11.016 |
| `FafOnline_Search` | bool, string FafOnline_Search(queue, on) - starts or stops searching in a matchmaker queue. | 2026.11.016 |
| `FafOnline_Server` | table FafOnline_Server() - the FAF server played on (name, title) and the servers there are, each with the account its kept sign-in is for. | 2026.11.016 |
| `FafOnline_ServerGames` | table FafOnline_ServerGames() - the games on our servers, from the control services in control-services.txt. | 2026.11.016 |
| `FafOnline_ServerRequest` | table FafOnline_ServerRequest() - the player's request for a game on our servers, or nil. | 2026.11.016 |
| `FafOnline_SetFactions` | bool, string FafOnline_SetFactions(list) - the factions the matchmaker may give this player. | 2026.11.016 |
| `FafOnline_SetFoe` | bool, string FafOnline_SetFoe(id, on) - adds that FAF player to the foes, or removes them. | 2026.11.016 |
| `FafOnline_SetFriend` | bool, string FafOnline_SetFriend(id, on) - adds that FAF player to the friends, or removes them. | 2026.11.016 |
| `FafOnline_SetServer` | bool, string FafOnline_SetServer(name) - plays on FAF's main or test server from now on. | 2026.11.016 |
| `FafOnline_SignIn` | FafOnline_SignIn() - starts FAF's sign-in by device code. | 2026.11.016 |
| `FafOnline_SignOut` | FafOnline_SignOut([forgetBrowser]) - forgets the kept sign-in and leaves FAF's lobby; with forgetBrowser also opens FAF's sign-out page in the browser. Returns ok, why. | 2026.11.016 |
| `FafOnline_Social` | table FafOnline_Social() - the player's FAF friends and foes: {friends = {[id] = true}, foes = {...}}. | 2026.11.016 |
| `FafOnline_Status` | table FafOnline_Status() - the in-game launcher's FAF sign-in, lobby and match state. Absent on the original executable. | 2026.11.016 |
| `FafOnline_StopHostedGame` | FafOnline_StopHostedGame() - takes the hosted game off the list and ends its server. | 2026.12.004 |
| `FafOnline_TakeDiscordJoin` | string\|nil FafOnline_TakeDiscordJoin() - the FAF game (uid) a friend's Join click in Discord asked for, once. | 2026.12.004 |
| `FafOnline_TakeResume` | table FafOnline_TakeResume() - what to do after a restart on another featured mod (once), or nil. | 2026.11.016 |

## `Griff_` functions

| Function | Help | Added |
|---|---|---|
| `Griff_Answer` | Griff_Answer(number) - griff.lua's answer to the engine's question | 2026.12.004 |
| `Griff_Box` | Griff_Box(count, middleX, middleY, left, top, right, bottom, viewLeft, viewTop, viewRight, viewBottom) - the selection's units on the screen, for Griff's handle, and the map's view; count 0: nothing is selected | 2026.12.004 |
| `Griff_Draft` | Griff_Draft(blueprintId) - Griff's draft opens with this building, or takes it for its next plans | 2026.12.004 |
| `Griff_DraftEnd` | Griff_DraftEnd() - Griff's empty draft ends, as an order mode is armed | 2026.12.004 |
| `Griff_DraftPlans` | Griff_DraftPlans() - how many plans Griff's draft holds; -1 without a draft | 2026.12.004 |
| `Griff_DraftRefused` | Griff_DraftRefused() - an order mode was refused while the draft has plans: a hint asks for its tick or cross first | 2026.12.004 |
| `Griff_Ended` | Griff_Ended() - Griff's game is over: what it set of FAF's goes back | 2026.12.004 |
| `Griff_Escapes` | Griff_Escapes() - whether Griff's Esc, the cross, shows: the draft, an armed command mode or the selection to put away | 2026.12.004 |
| `Griff_Frame` | Griff_Frame() - a frame of the session's UI, for Griff's work after its paint |  |
| `Griff_Ghost` | Griff_Ghost(blueprintId) - the mesh of a building of Griff's draft and its scale, for its ghost | 2026.12.004 |
| `Griff_Groups` | Griff_Groups(places) - each frame: Griff's groups kept, and with `places` their icons, four numbers each into it (x, y, count, all selected); answers how many, their side in the picture's pixels and the colour of one's own strategic icons | 2026.12.004 |
| `Griff_GroupStored` | Griff_GroupStored(group, appended, before, after) - a group of Griff's control groups was stored, by Plus's append (or while FAF's option to steal from other control groups is On) or not: the ids of the units it held before and of those now | 2026.12.004 |
| `Griff_Hud` | Griff_Hud() - how the touch layer has Griff's rail, undo button and draft's tick and cross: looks, undo, undoLeft | 2026.12.004 |
| `Griff_HudPlaces` | Griff_HudPlaces(left, top, right, bottom, aside, ...) - where griffhud.lua drew Box, Plus, the undo's button, the draft's tick and cross and the tick with Plus's + | 2026.12.004 |
| `Griff_Marked` | Griff_Marked() - the waypoint a resting finger marked for deletion: x, y, z where FAF draws it, and whether FAF's cursor hovers it | 2026.12.004 |
| `Griff_Opened` | Griff_Opened(left, top, right, bottom, ...) - what the player opened of FAF's that shows, which Griff's pieces step aside from | 2026.12.004 |
| `Griff_Ordered` | Griff_Ordered(commandType, attackMove, clear, unitIds, targetId) - FAF's UI gave an order: a watched gesture's is its record's, any other ends that | 2026.12.004 |
| `Griff_Plans` | Griff_Plans(places, ids) - Griff's draft for its ghosts: x, y, z and flags of each plan, line place and aim into places, their buildings' ids into ids; how many | 2026.12.004 |
| `Griff_Shown` | Griff_Shown(piece, values) - what Griff shows of the touch layer's and the game's (GriffShown.h): the piece's numbers into values; how many | 2026.12.004 |
| `Griff_Wanted` | Griff_Wanted() - whether the touch scheme Griff is on (Touch_SetScheme), so that it wants Griff_Box | 2026.12.004 |
| `Griff_Waypoint` | Griff_Waypoint(x, y, z, units) - as FAF's command graph draws an order of so many units at this world place on the main map: its waypoint's half side and its order line's width, in world units | 2026.12.004 |

## `IN_` functions

| Function | Help | Added |
|---|---|---|
| `IN_AddKeyMapTable` | IN_AddKeyMapTable(keyMapTable) - add a set of key mappings |  |
| `IN_ClearKeyMap` | IN_ClearKeyMap() - clears all key mappings |  |
| `IN_RemoveKeyMapTable` | IN_RemoveKeyMapTable(keyMapTable) - removes the keys from the key map |  |

## `ScfaDisk_` functions

| Function | Help | Added |
|---|---|---|
| `ScfaDisk_FileInfo` | FileInfo\|false ScfaDisk_FileInfo(path) - the engine's DiskGetFileInfo, never cached. |  |

## `ScfaLibrary_` functions

| Function | Help | Added |
|---|---|---|
| `ScfaLibrary_HasMap` | bool ScfaLibrary_HasMap(folder) - whether the game can see the map's files. | next release |

## `ScfaLogs_` functions

| Function | Help | Added |
|---|---|---|
| `ScfaLogs_Share` | bool, string ScfaLogs_Share() - the game's logs to the system's share sheet (Android), for a bug report. | 2026.12.004 |

## `ScfaNet_` functions

| Function | Help | Added |
|---|---|---|
| `ScfaNet_Graph` | table ScfaNet_Graph() - the net graph's numbers now: net_Graph's level, and the lockstep driver's beats and waits or a server game's view buffer, lanes and prediction. | next release |
| `ScfaNet_Links` | table ScfaNet_Links() - how this game's players are linked: the session's mode, who runs the links, and each link's numbers. | 2026.12.001 |
| `ScfaNet_PeerStyle` | string ScfaNet_PeerStyle(id) - a lobby player's own name colour (rrggbb), or nil. | 2026.12.001 |
| `ScfaNet_ReconnectPeer` | bool ScfaNet_ReconnectPeer(id) - request a reconnect for one native link using its text ID from ScfaNet_Links. | next release |

## `ScfaPhoneShare_` functions

| Function | Help | Added |
|---|---|---|
| `ScfaPhoneShare_Qr` | table ScfaPhoneShare_Qr(text) - a QR code of the text: {size, rows}, each row a string of # (dark) and . (light); nil and why when it's too long. | 2026.12.004 |
| `ScfaPhoneShare_Start` | bool, table\|string ScfaPhoneShare_Start(uiMods, folders) - shares Forged Alliance's and FAF's game files with the Android app on this network (ScfaPhoneShare_State), and the mods in the mounted folders with their list; true and the mods it leaves out with why, or false and why not. | 2026.12.004 |
| `ScfaPhoneShare_State` | table ScfaPhoneShare_State() - {running, stopped, port, pin, phone, sent, filesSent, total, files, announcing, addresses}. | 2026.12.004 |
| `ScfaPhoneShare_Stop` | ScfaPhoneShare_Stop() - stops the share; a transfer under way ends. | 2026.12.004 |

## `ScfaProfile_` functions

| Function | Help | Added |
|---|---|---|
| `ScfaProfile_Answer` | table ScfaProfile_Answer() - what became of the last file dialog, once: {chosen=, why=, data=}; nil until then. | next release |
| `ScfaProfile_Export` | bool, string ScfaProfile_Export(name, table) - asks where to save a profile; ScfaProfile_Answer() says when it is. | next release |
| `ScfaProfile_Import` | bool, string ScfaProfile_Import() - asks for a saved profile; ScfaProfile_Answer() has it then. | next release |
| `ScfaProfile_Platform` | string ScfaProfile_Platform() - 'windows', 'linux', 'macos' or 'android'. | next release |

## `ScfaSave_` functions

| Function | Help | Added |
|---|---|---|
| `ScfaSave_Answer` | ScfaSave_Answer(yes) - this player's answer to the running save vote. | 2026.12.004 |
| `ScfaSave_Arm` | bool, why ScfaSave_Arm(path [, replacements]) - the next game starts from this multiplayer save. | 2026.12.004 |
| `ScfaSave_Armed` | string ScfaSave_Armed() - the id of the save the next game starts from, or nil. | 2026.12.004 |
| `ScfaSave_Available` | bool, reason ScfaSave_Available() - whether this multiplayer game can be saved by a vote. | 2026.12.004 |
| `ScfaSave_Disarm` | ScfaSave_Disarm() - the next game starts fresh. | 2026.12.004 |
| `ScfaSave_Fetch` | bool, why ScfaSave_Fetch(hostId, id) - gets a lobby player's copy of a multiplayer save. | 2026.12.004 |
| `ScfaSave_FetchState` | table ScfaSave_FetchState() - the save being fetched: phase, id, received, total, path, text. | 2026.12.004 |
| `ScfaSave_Find` | string ScfaSave_Find(id) - the path of a multiplayer save with that id, or nil. | 2026.12.004 |
| `ScfaSave_Launch` | table, why ScfaSave_Launch(path) - a save's header with the scenario and each army's player options. | 2026.12.004 |
| `ScfaSave_List` | table ScfaSave_List() - the multiplayer saves in the save folder: path, id, map, time, beat, players, sameBuild. | 2026.12.004 |
| `ScfaSave_Request` | bool, reason ScfaSave_Request([rehost]) - asks every active player to agree to save the game (and rehost it). | 2026.12.004 |
| `ScfaSave_State` | table ScfaSave_State() - the save vote: phase, text, path, asker, askerIsLocal, secondsLeft, canAnswer, voters. | 2026.12.004 |

## `ScfaSimProbe_` functions

| Function | Help | Added |
|---|---|---|
| `ScfaSimProbe_Parse` | table ScfaSimProbe_Parse(text) - a probe curve's text as a table (build, cpu, cpus, time, seconds, gcBase, gcPerByte, steps), or nil. | next release |
| `ScfaSimProbe_Start` | bool ScfaSimProbe_Start() - measures this PC's sim speed in the background. | next release |
| `ScfaSimProbe_State` | table ScfaSimProbe_State() - the sim-speed probe: running, step, steps, elapsed, finished, outcome, curve, stale. | next release |

## `ScfaSimSpeed_` functions

| Function | Help | Added |
|---|---|---|
| `ScfaSimSpeed_Busy` | bool ScfaSimSpeed_Busy() - a sim-speed prediction is being made; ask ScfaSimSpeed_Predict again when it is done. | next release |
| `ScfaSimSpeed_NoteGame` | ScfaSimSpeed_NoteGame(game) - the game now starting (players, ai, mapSize), so its end refines this PC's curve. | next release |
| `ScfaSimSpeed_Predict` | table ScfaSimSpeed_Predict(game) - the sim speed the players' probe curves predict for a game (count, curves, players, ai, mapSize, requested, lag), from similar reference games; nil without them. | next release |

## `ScfaUi_` functions

| Function | Help | Added |
|---|---|---|
| `ScfaUi_Backdrop` | ScfaUi_Backdrop(areas) - the glass panels whose world is drawn blurred, each { left, top, right, bottom, cutTopLeft, cutTopRight, cutBottomRight, cutBottomLeft } in screen pixels; returns whether the last frame drew a world behind the interface. | next release |
| `ScfaUi_Box` | string ScfaUi_Box(widthPixels, heightPixels, radiusPixels, fill, [border], [borderWidth]) - a rounded box, as a texture path. | 2026.12.001 |
| `ScfaUi_BusyBox` | ScfaUi_BusyBox(control, text, remastered, lightArgb) - where the box the engine shows while the window stalls hangs (under control; the screen's top middle when nil), its words and its look. | next release |
| `ScfaUi_Corner` | string ScfaUi_Corner(corner, radiusPixels, fill, [border], [borderWidth]) - one rounded corner (0 top left, clockwise), as a texture path. | 2026.12.001 |
| `ScfaUi_Edges` | changed, shown, gone = ScfaUi_Edges(controls, out[, ownerKey, owner]) - for each shown control whose layout reads, seven entries in out (control, left, top, right, bottom, depth, alpha); changed when out held other values; gone counts destroyed controls and, with ownerKey, those whose field ownerKey is no longer owner. | next release |
| `ScfaUi_FrameOnChange` | ScfaUi_FrameOnChange(control, most) - calls control's OnFrame only when a control ScfaUi_Edges read changed or was shown or hidden, at least once in most + 1 frames, and in the next frame; 0 calls it every frame again. | next release |
| `ScfaUi_GraphBars` | bool ScfaUi_GraphBars() - whether ui_GraphBars is on: the net graph draws its bars as one GPU shape list per lane. | next release |
| `ScfaUi_Icon` | string ScfaUi_Icon(svgElements, sizePixels, color, [strokeWidth], [viewBox]) - an icon drawn from SVG elements, as a texture path. | 2026.12.001 |
| `ScfaUi_NativeLayout` | bool ScfaUi_NativeLayout() - whether ui.lua solves the layout of its builds in the engine (ui_NativeLayout). | next release |
| `ScfaUi_QuietFrames` | bool ScfaUi_QuietFrames([wake]) - whether ui_QuietFrames leaves out calls now; wake = true counts a change only Lua knows of, so every control that asked (ScfaUi_FrameOnChange) is called in the next frame. | next release |
| `ScfaUi_ShapesActive` | bool ScfaUi_ShapesActive() - whether Bitmap:SetShapes layers are drawn on this renderer; without it a bitmap draws its texture instead. | next release |
| `ScfaUi_ShapeScale` | number ScfaUi_ShapeScale([scale]) - screen pixels per design unit for every Bitmap:SetShapes layer (the interface's scale), set when given. | next release |
| `ScfaUi_SolveLayout` | bool ScfaUi_SolveLayout(rules, inputs, scale, out) - the edges of a ui.lua build solved in one call: 19 rule numbers per node, the root's 6 and 4 inputs per node, 6 numbers per node into out. | next release |
| `ScfaUi_Svg` | string ScfaUi_Svg(widthPixels, heightPixels, layers) - SVG documents drawn at that size, each blurred and faded on its own and laid over each other, as a texture path. | next release |

## `ScfaUpdate_` functions

| Function | Help | Added |
|---|---|---|
| `ScfaUpdate_Install` | bool, string ScfaUpdate_Install(restart) - installs the staged release once the game ends; restart: start the game again after (quit this one). | 2026.12.001 |
| `ScfaUpdate_LastResult` | table ScfaUpdate_LastResult() - the last install by setup ({tag, ok, message}) once, or nil. | 2026.12.001 |
| `ScfaUpdate_Start` | bool ScfaUpdate_Start(release) - downloads and checks a GitHub release for install (ScfaUpdate_State). | 2026.12.001 |
| `ScfaUpdate_State` | table ScfaUpdate_State() - the update download: state, step, message, key (tag), received, total. | 2026.12.001 |
| `ScfaUpdate_System` | table ScfaUpdate_System() - this build's package, its folder, canInstall and why not. | 2026.12.001 |

## ScriptedDecal

| Function | Help | Added |
|---|---|---|
| `ScriptedDecal:Destroy` | Kill it |  |
| `ScriptedDecal:SetOrientation` | Set the heading in radians about +y; the decal stays centred on its position | 2026.11.014 |
| `ScriptedDecal:SetPosition` | Set the position based on wolrd coords |  |
| `ScriptedDecal:SetPositionByScreen` | Set the position based on screen space mouse coords |  |
| `ScriptedDecal:SetScale` | Scale the text |  |
| `ScriptedDecal:SetTexture` | Set the texture and add it to the decal manager |  |

## `Touch_` functions

| Function | Help | Added |
|---|---|---|
| `Touch_Screen` | Touch_Screen() - whether the game takes a touch screen's fingers itself, as on a phone, so that the touch schemes (Touch_SetScheme) apply. Engine addition (issue #480). | 2026.12.004 |
| `Touch_SetFingers` | Touch_SetFingers(menu) - whether this game's touch screen fingers act as in the menus (a tap clicks, a drag scrolls a list), as for a game shown behind the menus, or as in a game. Outside a game they act as in the menus. Engine addition (issue #480). | 2026.12.004 |
| `Touch_SetHud` | Touch_SetHud(factor) - the UI factor of the session's HUD, by which the touch scheme Griff sizes its handle. Engine addition (issue #480). | 2026.12.004 |
| `Touch_SetScheme` | Touch_SetScheme(scheme) - how a touch screen's fingers play from now on: 'griff' (the touch scheme Griff), 'griff_enhanced' (Griff with what is being tried out in it), 'mouse' (a finger as the mouse) or 'off' (SDL's mouse, as on a desktop). Griff's pieces in FAF's UI come with the next game's UI. Engine addition (issue #480). | 2026.12.004 |
| `Touch_TipShown` | Touch_TipShown(shown, rightClicks) - whether a hover tip shows, FAF's tooltip or the launcher's tip: one that a finger held on the screen stays after the lift until the next finger comes, and the rest that read it clicks nothing, unless the right click of the tip's control does something of its own (rightClicks). Engine addition (issue #480). | next release |

## `UI_` functions

| Function | Help | Added |
|---|---|---|
| `UI_DrawCircle` | UI_DrawCircle(pos:vector, radius:float, color:string, thickness?=0.15:float) |  |
| `UI_DrawLine` | UI_DrawLine(pos1:vector, pos2:vector, color:string, thickness?=0.15:float) |  |
| `UI_DrawRect` | UI_DrawRect(pos:vector, size:float, color:string, thickness?=0.15:float) |  |

## UserUnit

| Function | Help | Added |
|---|---|---|
| `UserUnit:AddSelectionSet` | AddSelectionSet(string) -- add a selection set name to a unit |  |
| `UserUnit:CanAttackTarget` | UserUnit:CanAttackTarget(target, rangeCheck) |  |
| `UserUnit:ClearSelectionBracketPositionOverride` | UserUnit:ClearSelectionBracketPositionOverride() -- clear selection bracket center position override | 2026.11.016 |
| `UserUnit:GetArmy` | GetArmy() -- returns the army index |  |
| `UserUnit:GetBlueprint` | blueprint = UserUnit:GetBlueprint() |  |
| `UserUnit:GetBuildRate` | GetBuildRate() -- return current unit build rate |  |
| `UserUnit:GetCommandQueue` | table GetCommandQueue() - returns table of commands |  |
| `UserUnit:GetCreator` | GetCreator() -- returns the units creator, or nil |  |
| `UserUnit:GetCustomName` | string GetCustomName() -- get the current custom name, nil if none |  |
| `UserUnit:GetEconData` | GetEconData() - returns a table of economy data |  |
| `UserUnit:GetEntityId` | Entity:GetEntityId() |  |
| `UserUnit:GetFocus` | GetFocus() -- returns the unit this unit is currently focused on, or nil |  |
| `UserUnit:GetFootPrintSize` | UserUnit:GetFootPrintSize() |  |
| `UserUnit:GetFractionComplete` | UserUnit:GetFractionComplete() |  |
| `UserUnit:GetFuelRatio` | GetFuelRatio() |  |
| `UserUnit:GetGuardedEntity` | GetGuardedEntity() -- returns the units guard target, or nil |  |
| `UserUnit:GetHealth` | GetHealth() -- return current health |  |
| `UserUnit:GetInterpolatedPosition` | UserUnit:GetInterpolatedPosition() |  |
| `UserUnit:GetMaxHealth` | GetMaxHealth() -- return max health |  |
| `UserUnit:GetMissileInfo` | table GetMissileInfo() - returns a table of the missile info for this unit |  |
| `UserUnit:GetPosition` | VECTOR3 GetPosition() - returns the current world posititon of the unit |  |
| `UserUnit:GetSelectionSets` | table GetSelectionSets() -- get table of all selection sets unit belongs to |  |
| `UserUnit:GetShieldRatio` | GetShieldRatio() |  |
| `UserUnit:GetStat` | GetStat(Name[,defaultVal]) |  |
| `UserUnit:GetUnitId` | UserUnit:GetUnitId() |  |
| `UserUnit:GetWorkProgress` | GetWorkProgress() |  |
| `UserUnit:HasSelectionSet` | bool HasSelectionSet(string) -- see if a unit belongs to a given selection set |  |
| `UserUnit:HasUnloadCommandQueuedUp` | See if this unit already has an unload from transport queued up |  |
| `UserUnit:IsAutoMode` | bool = UserUnit:IsAutoMode() |  |
| `UserUnit:IsAutoSurfaceMode` | bool = UserUnit:IsAutoSurfaceMode() |  |
| `UserUnit:IsDead` | IsDead() -- return true if the unit has been destroyed |  |
| `UserUnit:IsIdle` | IsIdle() -- return true if the unit is idle |  |
| `UserUnit:IsInCategory` | bool = UserUnit:IsInCategory(category) |  |
| `UserUnit:IsOverchargePaused` | IsOverchargePaused() -- return current overcharge paused status |  |
| `UserUnit:IsRepeatQueue` | bool = UserUnit:IsRepeatQueue() |  |
| `UserUnit:IsStunned` | flag = UserUnit:IsStunned() |  |
| `UserUnit:ProcessInfo` | UserUnit:ProcessInfoPair() |  |
| `UserUnit:RemoveSelectionSet` | RemoveSelectionSet(string) -- remove a selection set name from a unit |  |
| `UserUnit:SetCustomName` | SetCustomName(string) -- Set a custom name for the unit |  |
| `UserUnit:SetSelectionBracketPositionOverride` | UserUnit:SetSelectionBracketPositionOverride(position) -- override selection bracket center position | 2026.11.016 |
