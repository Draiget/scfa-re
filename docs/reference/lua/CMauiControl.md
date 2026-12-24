<!-- Made by tools/docs/lua_api.py from the source and data/lua-api.json: run its `render`, don't edit. -->

# Lua: CMauiControl

6 functions this engine adds or changes. [All of them](../lua-added.md) · [the reference](../README.md)

## CMauiControl:GetClip

```lua
bool CMauiControl:GetClip()
```

*Interface · since next release · [source](../../../src/moho/ui/CMauiControl.cpp)*

Return whether child controls are clipped to this control's bounds

**Returns**

1. `bool`

## CMauiControl:IsTransitioning

```lua
bool CMauiControl:IsTransitioning()
```

*Interface · since next release · [source](../../../src/moho/ui/UiTransitionLua.cpp)*

Whether a transition of this control runs

**Returns**

1. `bool`

## CMauiControl:SetClip

```lua
CMauiControl:SetClip( bool )
```

*Interface · since next release · [source](../../../src/moho/ui/CMauiControl.cpp)*

Clip child quads and lines (and axis-aligned glyphs) to this control's bounds

**Arguments**

1. `bool`

## CMauiControl:SetHideTransition

```lua
CMauiControl:SetHideTransition( spec )
```

*Interface · since next release · [source](../../../src/moho/ui/UiTransitionLua.cpp)*

The transition Hide() plays before the control leaves the screen; IsHidden() is true at once

**Arguments**

1. **spec** (or nil)

## CMauiControl:SetShowTransition

```lua
CMauiControl:SetShowTransition( spec )
```

*Interface · since next release · [source](../../../src/moho/ui/UiTransitionLua.cpp)*

The transition Show() plays (see Transition)

**Arguments**

1. **spec** (or nil)

## CMauiControl:Transition

```lua
CMauiControl:Transition( spec )
```

*Interface · since next release · [source](../../../src/moho/ui/UiTransitionLua.cpp)*

Fades, slides or scales the control and its children as drawn, in the engine: { alpha, x, y, scale (each a target, or { from, to }), seconds = 0.2, delay = 0, ease = 'out' ('linear', 'in', 'inout', 'back'), notify = false (calls OnTransitionDone(self, leaving) at the end) }. Layout and hit test stay.

**Arguments**

1. **spec**
