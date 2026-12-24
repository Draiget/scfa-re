<!-- Made by tools/docs/lua_api.py from the source and data/lua-api.json: run its `render`, don't edit. -->

# Lua: `FafChat_` functions

8 functions this engine adds or changes. [All of them](../lua-added.md) · [the reference](../README.md)

## FafChat_Channel

```lua
table FafChat_Channel( channel )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

A channel's topic and users.

**Arguments**

1. **channel**

**Returns**

1. `table`

## FafChat_Join

```lua
bool, string FafChat_Join( channel )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

Joins a channel.

**Arguments**

1. **channel**

**Returns**

1. `bool`
2. `string`

## FafChat_Leave

```lua
bool, string FafChat_Leave( channel )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

Leaves a channel.

**Arguments**

1. **channel**

**Returns**

1. `bool`
2. `string`

## FafChat_Lines

```lua
table FafChat_Lines( channel, from )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

A channel's lines from a number on.

**Arguments**

1. **channel**
2. **from**

**Returns**

1. `table`

## FafChat_Private

```lua
FafChat_Private( nick )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

A private conversation with that player among the channels.

**Arguments**

1. **nick**

## FafChat_Say

```lua
bool, string FafChat_Say( channel, text )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

Says it in the channel.

**Arguments**

1. **channel**
2. **text**

**Returns**

1. `bool`
2. `string`

## FafChat_Start

```lua
bool, string FafChat_Start()
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

Signs in to the FAF server's chat.

**Returns**

1. `bool`
2. `string`

## FafChat_Status

```lua
table FafChat_Status()
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

The chat's state, nick and channels.

**Returns**

1. `table`
