<!-- Made by tools/docs/lua_api.py from the source and data/lua-api.json: run its `render`, don't edit. -->

# Lua: `ScfaPhoneShare_` functions

4 functions this engine adds or changes. [All of them](../lua-added.md) · [the reference](../README.md)

## ScfaPhoneShare_Qr

```lua
table ScfaPhoneShare_Qr( text )
```

*Interface · since 2026.12.004 · [source](../../../src/moho/app/LauncherPhoneShare.cpp)*

A QR code of the text: {size, rows}, each row a string of # (dark) and . (light); nil and why when it's too long.

**Arguments**

1. **text**

**Returns**

1. `table`

## ScfaPhoneShare_Start

```lua
bool, table|string ScfaPhoneShare_Start( uiMods, folders )
```

*Interface · since 2026.12.004 · [source](../../../src/moho/app/LauncherPhoneShare.cpp)*

Shares Forged Alliance's and FAF's game files with the Android app on this network (ScfaPhoneShare_State), and the mods in the mounted folders with their list; true and the mods it leaves out with why, or false and why not.

**Arguments**

1. **uiMods**
2. **folders**

**Returns**

1. `bool`
2. `table|string`

## ScfaPhoneShare_State

```lua
table ScfaPhoneShare_State()
```

*Interface · since 2026.12.004 · [source](../../../src/moho/app/LauncherPhoneShare.cpp)*

{running, stopped, port, pin, phone, sent, filesSent, total, files, announcing, addresses}.

**Returns**

1. `table`

## ScfaPhoneShare_Stop

```lua
ScfaPhoneShare_Stop()
```

*Interface · since 2026.12.004 · [source](../../../src/moho/app/LauncherPhoneShare.cpp)*

Stops the share; a transfer under way ends.
