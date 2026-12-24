<!-- Made by tools/docs/lua_api.py from the source and data/lua-api.json: run its `render`, don't edit. -->

# Lua: `Griff_` functions

20 functions this engine adds or changes. [All of them](../lua-added.md) · [the reference](../README.md)

## Griff_Answer

```lua
Griff_Answer( number )
```

*Interface · since 2026.12.004 · [source](../../../src/moho/ui/Griff.cpp)*

griff.lua's answer to the engine's question

**Arguments**

1. `number`

## Griff_Box

```lua
Griff_Box(
    count,
    middleX,
    middleY,
    left,
    top,
    right,
    bottom,
    viewLeft,
    viewTop,
    viewRight,
    viewBottom
)
```

*Interface · since 2026.12.004 · [source](../../../src/moho/ui/Griff.cpp)*

The selection's units on the screen, for Griff's handle, and the map's view; count 0: nothing is selected

**Arguments**

1. **count**
2. **middleX**
3. **middleY**
4. **left**
5. **top**
6. **right**
7. **bottom**
8. **viewLeft**
9. **viewTop**
10. **viewRight**
11. **viewBottom**

## Griff_Draft

```lua
Griff_Draft( blueprintId )
```

*Interface · since 2026.12.004 · [source](../../../src/moho/ui/Griff.cpp)*

Griff's draft opens with this building, or takes it for its next plans

**Arguments**

1. **blueprintId**

## Griff_DraftEnd

```lua
Griff_DraftEnd()
```

*Interface · since 2026.12.004 · [source](../../../src/moho/ui/Griff.cpp)*

Griff's empty draft ends, as an order mode is armed

## Griff_DraftPlans

```lua
Griff_DraftPlans()
```

*Interface · since 2026.12.004 · [source](../../../src/moho/ui/Griff.cpp)*

How many plans Griff's draft holds; -1 without a draft

## Griff_DraftRefused

```lua
Griff_DraftRefused()
```

*Interface · since 2026.12.004 · [source](../../../src/moho/ui/Griff.cpp)*

An order mode was refused while the draft has plans: a hint asks for its tick or cross first

## Griff_Ended

```lua
Griff_Ended()
```

*Interface · since 2026.12.004 · [source](../../../src/moho/ui/Griff.cpp)*

Griff's game is over: what it set of FAF's goes back

## Griff_Escapes

```lua
Griff_Escapes()
```

*Interface · since 2026.12.004 · [source](../../../src/moho/ui/Griff.cpp)*

Whether Griff's Esc, the cross, shows: the draft, an armed command mode or the selection to put away

## Griff_Ghost

```lua
Griff_Ghost( blueprintId )
```

*Interface · since 2026.12.004 · [source](../../../src/moho/ui/Griff.cpp)*

The mesh of a building of Griff's draft and its scale, for its ghost

**Arguments**

1. **blueprintId**

## Griff_Groups

```lua
Griff_Groups( places )
```

*Interface · since 2026.12.004 · [source](../../../src/moho/ui/Griff.cpp)*

Each frame: Griff's groups kept, and with `places` their icons, four numbers each into it (x, y, count, all selected); answers how many, their side in the picture's pixels and the colour of one's own strategic icons

**Arguments**

1. **places**

## Griff_GroupStored

```lua
Griff_GroupStored( group, appended, before, after )
```

*Interface · since 2026.12.004 · [source](../../../src/moho/ui/Griff.cpp)*

A group of Griff's control groups was stored, by Plus's append (or while FAF's option to steal from other control groups is On) or not: the ids of the units it held before and of those now

**Arguments**

1. **group**
2. **appended**
3. **before**
4. **after**

## Griff_Hud

```lua
Griff_Hud()
```

*Interface · since 2026.12.004 · [source](../../../src/moho/ui/Griff.cpp)*

How the touch layer has Griff's rail, undo button and draft's tick and cross: looks, undo, undoLeft

## Griff_HudPlaces

```lua
Griff_HudPlaces( left, top, right, bottom, aside, ... )
```

*Interface · since 2026.12.004 · [source](../../../src/moho/ui/Griff.cpp)*

Where griffhud.lua drew Box, Plus, the undo's button, the draft's tick and cross and the tick with Plus's +

**Arguments**

1. **left**
2. **top**
3. **right**
4. **bottom**
5. **aside**
6. **...**

## Griff_Marked

```lua
Griff_Marked()
```

*Interface · since 2026.12.004 · [source](../../../src/moho/ui/Griff.cpp)*

The waypoint a resting finger marked for deletion: x, y, z where FAF draws it, and whether FAF's cursor hovers it

## Griff_Opened

```lua
Griff_Opened( left, top, right, bottom, ... )
```

*Interface · since 2026.12.004 · [source](../../../src/moho/ui/Griff.cpp)*

What the player opened of FAF's that shows, which Griff's pieces step aside from

**Arguments**

1. **left**
2. **top**
3. **right**
4. **bottom**
5. **...**

## Griff_Ordered

```lua
Griff_Ordered( commandType, attackMove, clear, unitIds, targetId )
```

*Interface · since 2026.12.004 · [source](../../../src/moho/ui/Griff.cpp)*

FAF's UI gave an order: a watched gesture's is its record's, any other ends that

**Arguments**

1. **commandType**
2. **attackMove**
3. **clear**
4. **unitIds**
5. **targetId**

## Griff_Plans

```lua
Griff_Plans( places, ids )
```

*Interface · since 2026.12.004 · [source](../../../src/moho/ui/Griff.cpp)*

Griff's draft for its ghosts: x, y, z and flags of each plan, line place and aim into places, their buildings' ids into ids; how many

**Arguments**

1. **places**
2. **ids**

## Griff_Shown

```lua
Griff_Shown( piece, values )
```

*Interface · since 2026.12.004 · [source](../../../src/moho/ui/GriffShown.cpp)*

What Griff shows of the touch layer's and the game's (GriffShown.h): the piece's numbers into values; how many

**Arguments**

1. **piece**
2. **values**

## Griff_Wanted

```lua
Griff_Wanted()
```

*Interface · since 2026.12.004 · [source](../../../src/moho/ui/Griff.cpp)*

Whether the touch scheme Griff is on (Touch_SetScheme), so that it wants Griff_Box

## Griff_Waypoint

```lua
Griff_Waypoint( x, y, z, units )
```

*Interface · since 2026.12.004 · [source](../../../src/moho/ui/Griff.cpp)*

As FAF's command graph draws an order of so many units at this world place on the main map: its waypoint's half side and its order line's width, in world units

**Arguments**

1. **x**
2. **y**
3. **z**
4. **units**
