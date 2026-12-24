<!-- Made by tools/docs/lua_api.py from the source and data/lua-api.json: run its `render`, don't edit. -->

# Lua: `FafGameFiles_` functions

6 functions this engine adds or changes. [All of them](../lua-added.md) · [the reference](../README.md)

## FafGameFiles_ApplyNow

```lua
bool, string FafGameFiles_ApplyNow()
```

*Interface · since 2026.12.001 · [source](../../../src/moho/app/LauncherUpdates.cpp)*

Puts the staged FAF game files into place and mounts them, no restart (no game running); then build the front end again (EngineStartFrontEndUI).

**Returns**

1. `bool`
2. `string`

## FafGameFiles_Prepare

```lua
bool FafGameFiles_Prepare( mod, version, modVersion )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/LauncherUpdates.cpp)*

Readies FAF's game files of that version (FafGameFiles_State).

**Arguments**

1. **mod**
2. **version**
3. **modVersion**

**Returns**

1. `bool`

## FafGameFiles_ReplayVersion

```lua
table, string FafGameFiles_ReplayVersion( path )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/LauncherUpdates.cpp)*

A replay's featured mod and game version.

**Arguments**

1. **path**

**Returns**

1. `table`
2. `string`

## FafGameFiles_State

```lua
table FafGameFiles_State()
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/LauncherUpdates.cpp)*

The game files download: state, step, message, key, result (init file).

**Returns**

1. `table`

## FafGameFiles_Update

```lua
bool, string FafGameFiles_Update()
```

*Interface · since 2026.12.001 · [source](../../../src/moho/app/LauncherUpdates.cpp)*

Stages FAF's latest game files for the next start (FafGameFiles_UpdateState).

**Returns**

1. `bool`
2. `string`

## FafGameFiles_UpdateState

```lua
table FafGameFiles_UpdateState()
```

*Interface · since 2026.12.001 · [source](../../../src/moho/app/LauncherUpdates.cpp)*

The latest game files check: state, step, message, result ('current <version>' or 'staged <version>'), and this start's apply: applied, applyRefused (log lines).

**Returns**

1. `table`
