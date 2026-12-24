<!-- Made by tools/docs/lua_api.py from the source and data/lua-api.json: run its `render`, don't edit. -->

# Lua: `ScfaPhoneShare_` functions

4 functions this engine adds or changes. [All of them](../lua-added.md) · [the reference](../README.md)

## ScfaPhoneShare_Qr

```lua
table, string ScfaPhoneShare_Qr( string text )
```

*Interface · since 2026.12.004 · [source](../../../src/moho/app/LauncherPhoneShare.cpp)*

A QR code of the text: {size, rows}, each row a string of # (dark) and . (light); nil and why when it's too long.

**Arguments**

1. `string` **text**: what the code says

**Returns**

1. `table` **code**: `size` and `rows`, each row a string of `#` (dark) and `.` (light); nil when the text is too long
2. `string` **why**: the reason when `code` is nil

**Example**

```lua
local code = ScfaPhoneShare_Qr('http://192.0.2.10:8080/#1234')
if code then
    for y, row in code.rows do
        for x = 1, code.size do
            if string.sub(row, x, x) == '#' then DarkSquare(x, y) end
        end
    end
end
```

## ScfaPhoneShare_Start

```lua
boolean, table | string ScfaPhoneShare_Start( table uiMods, table folders )
```

*Interface · since 2026.12.004 · [source](../../../src/moho/app/LauncherPhoneShare.cpp)*

Shares Forged Alliance's and FAF's game files with the Android app on this network (ScfaPhoneShare_State), and the mods in the mounted folders with their list; true and the mods it leaves out with why, or false and why not.

**Arguments**

1. `table` **uiMods**: the mods to share with their list
2. `table` **folders**: the mounted folders the mods are in

**Returns**

1. `boolean` **ok**: true when the share started
2. `table | string` **result**: the mods it leaves out, each with why, when it started; the reason when it did not

## ScfaPhoneShare_State

```lua
table ScfaPhoneShare_State()
```

*Interface · since 2026.12.004 · [source](../../../src/moho/app/LauncherPhoneShare.cpp)*

{running, stopped, port, pin, phone, sent, filesSent, total, files, announcing, addresses}.

**Returns**

1. `table`: `running`, `stopped`, `port`, `pin`, `phone`, `sent`, `filesSent`, `total`, `files`, `announcing` and `addresses`

## ScfaPhoneShare_Stop

```lua
ScfaPhoneShare_Stop()
```

*Interface · since 2026.12.004 · [source](../../../src/moho/app/LauncherPhoneShare.cpp)*

Stops the share; a transfer under way ends.
