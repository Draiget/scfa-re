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

1. `number`

## GetEngineInfo

```lua
table GetEngineInfo()
```

*Interface · since 2026.11.014 · [source](../../../src/moho/sim/UserLuaSession.cpp)*

The engine running the UI: Name 'faf-re', Version (release or nightly tag), Commit, TestedGameVersions (the FAF game versions its replay checks play), OldestGameVersion and LatestGameVersion (the FAF game versions whose engine patches it carries), FafClientStart (FAF's client started this game or replay). Absent on the original executable.

**Returns**

1. `table`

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

1. `table`

## GetReplayMomentLines

```lua
table, bool GetReplayMomentLines( from )
```

*Interface · since next release · [source](../../../src/moho/sim/UserLuaSession.cpp)*

The replay's key moments found ahead of the viewer, as lines of text, from line `from` (1 if not given) on, empty when nothing prepares the replay ahead; and whether more can come (the hidden process still runs). Absent on the original executable.

**Arguments**

1. **from**

**Returns**

1. `table`
2. `bool`

## GetReplayTotalTicks

```lua
int GetReplayTotalTicks()
```

*Interface · since 2026.11.014 · [source](../../../src/moho/sim/UserLuaSession.cpp)*

The replay's length in ticks; 0 when not known.

**Returns**

1. `int`

## LoadFont

```lua
string LoadFont( path )
```

*Interface · since 2026.11.014 · [source](../../../src/moho/ui/CMauiText.cpp)*

Load a .ttf or .otf under /mods/<mod>/fonts/ and return the family to pass to SetFont, or nil when it is refused

**Arguments**

1. **path**

**Returns**

1. `string`

## QueueMoveCommand

```lua
QueueMoveCommand( commandId, targetCommandId )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/ui/UserQueueReorder.cpp)*

**Arguments**

1. **commandId**
2. **targetCommandId**

## QueueTakeFirst

```lua
QueueTakeFirst( commandId )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/ui/UserQueueReorder.cpp)*

**Arguments**

1. **commandId**

## ReplayCancelSeek

```lua
ReplayCancelSeek()
```

*Interface · since 2026.11.014 · [source](../../../src/moho/sim/UserLuaSession.cpp)*

Stops a seek where it is.

## ReplaySeek

```lua
ReplaySeek( tick )
```

*Interface · since 2026.11.014 · [source](../../../src/moho/sim/UserLuaSession.cpp)*

Moves the replay to a tick, either way, keeping the view.

**Arguments**

1. **tick**

## ReplaySeekKind

```lua
string ReplaySeekKind( tick )
```

*Interface · since 2026.11.014 · [source](../../../src/moho/sim/UserLuaSession.cpp)*

What ReplaySeek(tick) would do now: 'load' a keyframe or 'play' forward; nil when nothing or not known yet.

**Arguments**

1. **tick**

**Returns**

1. `string`

## ReplaySeekProgress

```lua
table ReplaySeekProgress()
```

*Interface · since 2026.11.014 · [source](../../../src/moho/sim/UserLuaSession.cpp)*

targetTick, currentTick, progress, restarting; nil when not seeking.

**Returns**

1. `table`

## SelectCargoUnits

```lua
SelectCargoUnits( unitList, [addToCurSel] )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/sim/UserLuaUnits.cpp)*

**Arguments**

1. **unitList**
2. **addToCurSel** (optional)
