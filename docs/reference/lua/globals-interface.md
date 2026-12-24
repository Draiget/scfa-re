<!-- Made by tools/docs/lua_api.py from the source and data/lua-api.json: run its `render`, don't edit. -->

# Lua: Global functions (interface)

14 functions this engine adds or changes. [All of them](../lua-added.md) · [the reference](../README.md)

## GetDisplayScale

```lua
number GetDisplayScale()
```

*Interface · since 2026.11.014 · [source](../../../src/moho/sim/UserLuaSession.cpp)*

The system's scale of the display the game window is on: 1.0 at 100 %, 1.5 at 150 %. Absent on the original executable.

**Returns**

1. `number`: 1.0 at 100 %, 1.5 at 150 %

## GetEngineInfo

```lua
table GetEngineInfo()
```

*Interface · since 2026.11.014 · [source](../../../src/moho/sim/UserLuaSession.cpp)*

The engine running the UI: Name 'faf-re', Version (release or nightly tag), Commit, TestedGameVersions (the FAF game versions its replay checks play), OldestGameVersion and LatestGameVersion (the FAF game versions whose engine patches it carries), FafClientStart (FAF's client started this game or replay). Absent on the original executable.

**Returns**

1. `table`: `Name`, `Version`, `Commit`, `TestedGameVersions`, `OldestGameVersion`, `LatestGameVersion` and `FafClientStart`

**Example**

The function does not exist on the original executable, so a mod that runs on both looks it up first.

```lua
local info = rawget(_G, 'GetEngineInfo') and GetEngineInfo()
if info then
    LOG('running on ' .. info.Name .. ' ' .. info.Version)
end
```

## GetRenderFeatures

```lua
GetRenderFeatures()
```

*Interface · since 2026.12.001 · [source](../../../src/moho/render/RenderFeatures.cpp)*

The renderer features of the active graphics API, for the Options screen

## GetReplayKeyframeTicks

```lua
table GetReplayKeyframeTicks()
```

*Interface · since 2026.11.014 · [source](../../../src/moho/sim/UserLuaSession.cpp)*

The ticks with a keyframe to move back to, in order.

**Returns**

1. `table`: a list of ticks, in order

## GetReplayMomentLines

```lua
table, boolean GetReplayMomentLines( [number from] )
```

*Interface · since next release · [source](../../../src/moho/sim/UserLuaSession.cpp)*

The replay's key moments found ahead of the viewer, as lines of text, from line `from` (1 if not given) on, empty when nothing prepares the replay ahead; and whether more can come (the hidden process still runs). Absent on the original executable.

**Arguments**

1. `number` **from** (optional): the first line wanted; 1 without it

**Returns**

1. `table` **lines**: a list of strings; empty when nothing prepares the replay ahead
2. `boolean` **more**: true while more lines can still come

## GetReplayTotalTicks

```lua
number GetReplayTotalTicks()
```

*Interface · since 2026.11.014 · [source](../../../src/moho/sim/UserLuaSession.cpp)*

The replay's length in ticks; 0 when not known.

**Returns**

1. `number`: the replay's length in ticks; 0 when not known

## LoadFont

```lua
string LoadFont( string path )
```

*Interface · since 2026.11.014 · [source](../../../src/moho/ui/CMauiText.cpp)*

Load a .ttf or .otf under /mods/<mod>/fonts/ and return the family to pass to SetFont, or nil when it is refused

**Arguments**

1. `string` **path**: a `.ttf` or `.otf` file under `/mods/<mod>/fonts/`

**Returns**

1. `string`: the font's family name, to pass to `Text:SetFont`; nil when the file is refused

**Example**

```lua
local family = LoadFont('/mods/mymod/fonts/Orbitron-Bold.ttf')
if family then
    title:SetFont(family, 18)
end
```

## QueueMoveCommand

```lua
boolean QueueMoveCommand( number commandId, number targetCommandId )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/ui/UserQueueReorder.cpp)*

**Arguments**

1. `number` **commandId**: the id of the queued order to move
2. `number` **targetCommandId**: the id of the order it is put before

**Returns**

1. `boolean`: true when the request was sent to the simulation

## QueueTakeFirst

```lua
boolean QueueTakeFirst( number commandId )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/ui/UserQueueReorder.cpp)*

**Arguments**

1. `number` **commandId**: the id of the queued order to do first

**Returns**

1. `boolean`: true when the request was sent to the simulation

## ReplayCancelSeek

```lua
ReplayCancelSeek()
```

*Interface · since 2026.11.014 · [source](../../../src/moho/sim/UserLuaSession.cpp)*

Stops a seek where it is.

## ReplaySeek

```lua
ReplaySeek( number tick )
```

*Interface · since 2026.11.014 · [source](../../../src/moho/sim/UserLuaSession.cpp)*

Moves the replay to a tick, either way, keeping the view.

**Arguments**

1. `number` **tick**: the tick to move to; an earlier one loads a keyframe and plays forward from it

**Example**

```lua
local total = GetReplayTotalTicks()
if total > 0 then
    ReplaySeek(math.floor(total / 2))
end
```

## ReplaySeekKind

```lua
string ReplaySeekKind( number tick )
```

*Interface · since 2026.11.014 · [source](../../../src/moho/sim/UserLuaSession.cpp)*

What ReplaySeek(tick) would do now: 'load' a keyframe or 'play' forward; nil when nothing or not known yet.

**Arguments**

1. `number` **tick**: a tick of the replay

**Returns**

1. `string`: `'load'` when a keyframe would be loaded, `'play'` when the replay would play forward; nil when nothing would happen or it is not known yet

## ReplaySeekProgress

```lua
table ReplaySeekProgress()
```

*Interface · since 2026.11.014 · [source](../../../src/moho/sim/UserLuaSession.cpp)*

targetTick, currentTick, progress, restarting; nil when not seeking.

**Returns**

1. `table`: `targetTick`, `currentTick`, `progress` and `restarting`; nil when the replay is not seeking

## SelectCargoUnits

```lua
SelectCargoUnits( table unitList, [boolean addToCurSel] )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/sim/UserLuaUnits.cpp)*

**Arguments**

1. `table` **unitList**: the units to select, such as a transport's cargo; only living units of the player's own army are taken
2. `boolean` **addToCurSel** (optional): true to add to the selection in place of replacing it
