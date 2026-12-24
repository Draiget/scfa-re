<!-- Made by tools/docs/lua_api.py from the source and data/lua-api.json: run its `render`, don't edit. -->

# Lua: `ScfaUpdate_` functions

5 functions this engine adds or changes. [All of them](../lua-added.md) · [the reference](../README.md)

## ScfaUpdate_Install

```lua
bool, string ScfaUpdate_Install( restart )
```

*Interface · since 2026.12.001 · [source](../../../src/moho/app/LauncherUpdates.cpp)*

Installs the staged release once the game ends; restart: start the game again after (quit this one).

**Arguments**

1. **restart**

**Returns**

1. `bool`
2. `string`

## ScfaUpdate_LastResult

```lua
table ScfaUpdate_LastResult()
```

*Interface · since 2026.12.001 · [source](../../../src/moho/app/LauncherUpdates.cpp)*

The last install by setup ({tag, ok, message}) once, or nil.

**Returns**

1. `table`

## ScfaUpdate_Start

```lua
bool ScfaUpdate_Start( release )
```

*Interface · since 2026.12.001 · [source](../../../src/moho/app/LauncherUpdates.cpp)*

Downloads and checks a GitHub release for install (ScfaUpdate_State).

**Arguments**

1. **release**

**Returns**

1. `bool`

## ScfaUpdate_State

```lua
table ScfaUpdate_State()
```

*Interface · since 2026.12.001 · [source](../../../src/moho/app/LauncherUpdates.cpp)*

The update download: state, step, message, key (tag), received, total.

**Returns**

1. `table`

## ScfaUpdate_System

```lua
table ScfaUpdate_System()
```

*Interface · since 2026.12.001 · [source](../../../src/moho/app/LauncherUpdates.cpp)*

This build's package, its folder, canInstall and why not.

**Returns**

1. `table`
