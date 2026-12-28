<!-- Made by tools/docs/lua_api.py from the source and data/lua-api.json: run its `render`, don't edit. -->

# Lua: `ScfaAndroid_` functions

1 function this engine adds or changes. [All of them](../lua-added.md) · [the reference](../README.md)

## ScfaAndroid_OpenGameFiles

```lua
boolean, string ScfaAndroid_OpenGameFiles()
```

*Interface · since next release · [source](../../../src/moho/app/NetworkTray.cpp)*

Requests reopening Android's Game files setup screen after the game exits.

**Returns**

1. `boolean` **ok**: true when the app accepted the restart request
2. `string` **why**: the reason when it did not; nil otherwise
