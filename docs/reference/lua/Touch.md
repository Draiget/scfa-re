<!-- Made by tools/docs/lua_api.py from the source and data/lua-api.json: run its `render`, don't edit. -->

# Lua: `Touch_` functions

6 functions this engine adds or changes. [All of them](../lua-added.md) · [the reference](../README.md)

## Touch_ReadsRightButton

```lua
Touch_ReadsRightButton( handler )
```

*Interface · since next release · [source](../../../src/moho/ui/TouchLayer.cpp)*

Whether a control's handler of a click reads the right button (event.Modifiers.Right), so that a finger's rest on the control is a right click also while its tip shows. False for what is no script function. Engine addition (issue #480).

**Arguments**

1. **handler**

## Touch_Screen

```lua
Touch_Screen()
```

*Interface · since 2026.12.004 · [source](../../../src/moho/ui/TouchLayer.cpp)*

Whether the game takes a touch screen's fingers itself, as on a phone, so that the touch schemes (Touch_SetScheme) apply. Engine addition (issue #480).

## Touch_SetFingers

```lua
Touch_SetFingers( menu )
```

*Interface · since 2026.12.004 · [source](../../../src/moho/ui/TouchMenus.cpp)*

Whether this game's touch screen fingers act as in the menus (a tap clicks, a drag scrolls a list), as for a game shown behind the menus, or as in a game. Outside a game they act as in the menus. Engine addition (issue #480).

**Arguments**

1. **menu**

## Touch_SetHud

```lua
Touch_SetHud( factor )
```

*Interface · since 2026.12.004 · [source](../../../src/moho/ui/TouchMenus.cpp)*

The UI factor of the session's HUD, by which the touch scheme Griff sizes its handle. Engine addition (issue #480).

**Arguments**

1. **factor**

## Touch_SetScheme

```lua
Touch_SetScheme( scheme )
```

*Interface · since 2026.12.004 · [source](../../../src/moho/ui/TouchLayer.cpp)*

How a touch screen's fingers play from now on: 'griff' (the touch scheme Griff), 'griff_enhanced' (Griff with what is being tried out in it), 'mouse' (a finger as the mouse) or 'off' (SDL's mouse, as on a desktop). Griff's pieces in FAF's UI come with the next game's UI. Engine addition (issue #480).

**Arguments**

1. **scheme**

## Touch_TipShown

```lua
Touch_TipShown( shown, rightClicks )
```

*Interface · since next release · [source](../../../src/moho/ui/TouchLayer.cpp)*

Whether a hover tip shows, FAF's tooltip or the launcher's tip: one that a finger held on the screen stays after the lift until the next finger comes, and the rest that read it clicks nothing, unless the right click of the tip's control does something of its own (rightClicks). Engine addition (issue #480).

**Arguments**

1. **shown**
2. **rightClicks**
