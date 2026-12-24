<!-- Made by tools/docs/lua_api.py from the source and data/lua-api.json: run its `render`, don't edit. -->

# Lua: `ScfaProfile_` functions

4 functions this engine adds or changes. [All of them](../lua-added.md) · [the reference](../README.md)

## ScfaProfile_Answer

```lua
table ScfaProfile_Answer()
```

*Interface · since next release · [source](../../../src/moho/app/LauncherProfile.cpp)*

What became of the last file dialog, once: {chosen=, why=, data=}; nil until then.

**Returns**

1. `table`

## ScfaProfile_Export

```lua
bool, string ScfaProfile_Export( name, table )
```

*Interface · since next release · [source](../../../src/moho/app/LauncherProfile.cpp)*

Asks where to save a profile; ScfaProfile_Answer() says when it is.

**Arguments**

1. **name**
2. `table`

**Returns**

1. `bool`
2. `string`

## ScfaProfile_Import

```lua
bool, string ScfaProfile_Import()
```

*Interface · since next release · [source](../../../src/moho/app/LauncherProfile.cpp)*

Asks for a saved profile; ScfaProfile_Answer() has it then.

**Returns**

1. `bool`
2. `string`

## ScfaProfile_Platform

```lua
string ScfaProfile_Platform()
```

*Interface · since next release · [source](../../../src/moho/app/LauncherProfile.cpp)*

'windows', 'linux', 'macos' or 'android'.

**Returns**

1. `string`
