<!-- Made by tools/docs/lua_api.py from the source and data/lua-api.json: run its `render`, don't edit. -->

# Lua: `ScfaSave_` functions

12 functions this engine adds or changes. [All of them](../lua-added.md) · [the reference](../README.md)

## ScfaSave_Answer

```lua
ScfaSave_Answer( yes )
```

*Interface · since 2026.12.004 · [source](../../../src/moho/net/SessionSave.cpp)*

This player's answer to the running save vote.

**Arguments**

1. **yes**

## ScfaSave_Arm

```lua
bool, why ScfaSave_Arm( path, [replacements] )
```

*Interface · since 2026.12.004 · [source](../../../src/moho/net/SessionSave.cpp)*

The next game starts from this multiplayer save.

**Arguments**

1. **path**
2. **replacements** (optional)

**Returns**

1. `bool`
2. **why**

## ScfaSave_Armed

```lua
string ScfaSave_Armed()
```

*Interface · since 2026.12.004 · [source](../../../src/moho/net/SessionSave.cpp)*

The id of the save the next game starts from, or nil.

**Returns**

1. `string`

## ScfaSave_Available

```lua
bool, reason ScfaSave_Available()
```

*Interface · since 2026.12.004 · [source](../../../src/moho/net/SessionSave.cpp)*

Whether this multiplayer game can be saved by a vote.

**Returns**

1. `bool`
2. **reason**

## ScfaSave_Disarm

```lua
ScfaSave_Disarm()
```

*Interface · since 2026.12.004 · [source](../../../src/moho/net/SessionSave.cpp)*

The next game starts fresh.

## ScfaSave_Fetch

```lua
bool, why ScfaSave_Fetch( hostId, id )
```

*Interface · since 2026.12.004 · [source](../../../src/moho/net/SessionSave.cpp)*

Gets a lobby player's copy of a multiplayer save.

**Arguments**

1. **hostId**
2. **id**

**Returns**

1. `bool`
2. **why**

## ScfaSave_FetchState

```lua
table ScfaSave_FetchState()
```

*Interface · since 2026.12.004 · [source](../../../src/moho/net/SessionSave.cpp)*

The save being fetched: phase, id, received, total, path, text.

**Returns**

1. `table`

## ScfaSave_Find

```lua
string ScfaSave_Find( id )
```

*Interface · since 2026.12.004 · [source](../../../src/moho/net/SessionSave.cpp)*

The path of a multiplayer save with that id, or nil.

**Arguments**

1. **id**

**Returns**

1. `string`

## ScfaSave_Launch

```lua
table, why ScfaSave_Launch( path )
```

*Interface · since 2026.12.004 · [source](../../../src/moho/net/SessionSave.cpp)*

A save's header with the scenario and each army's player options.

**Arguments**

1. **path**

**Returns**

1. `table`
2. **why**

## ScfaSave_List

```lua
table ScfaSave_List()
```

*Interface · since 2026.12.004 · [source](../../../src/moho/net/SessionSave.cpp)*

The multiplayer saves in the save folder: path, id, map, time, beat, players, sameBuild.

**Returns**

1. `table`

## ScfaSave_Request

```lua
bool, reason ScfaSave_Request( [rehost] )
```

*Interface · since 2026.12.004 · [source](../../../src/moho/net/SessionSave.cpp)*

Asks every active player to agree to save the game (and rehost it).

**Arguments**

1. **rehost** (optional)

**Returns**

1. `bool`
2. **reason**

## ScfaSave_State

```lua
table ScfaSave_State()
```

*Interface · since 2026.12.004 · [source](../../../src/moho/net/SessionSave.cpp)*

The save vote: phase, text, path, asker, askerIsLocal, secondsLeft, canAnswer, voters.

**Returns**

1. `table`
