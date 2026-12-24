<!-- Made by tools/docs/lua_api.py from the source and data/lua-api.json: run its `render`, don't edit. -->

# Lua: `ScfaUi_` functions

14 functions this engine adds or changes. [All of them](../lua-added.md) · [the reference](../README.md)

## ScfaUi_Backdrop

```lua
ScfaUi_Backdrop( areas )
```

*Interface · since next release · [source](../../../src/moho/ui/UiArtLua.cpp)*

The glass panels whose world is drawn blurred, each { left, top, right, bottom, cutTopLeft, cutTopRight, cutBottomRight, cutBottomLeft } in screen pixels; returns whether the last frame drew a world behind the interface.

**Arguments**

1. **areas**

## ScfaUi_Box

```lua
string ScfaUi_Box( widthPixels, heightPixels, radiusPixels, fill, [border], [borderWidth] )
```

*Interface · since 2026.12.001 · [source](../../../src/moho/ui/UiArtLua.cpp)*

A rounded box, as a texture path.

**Arguments**

1. **widthPixels**
2. **heightPixels**
3. **radiusPixels**
4. **fill**
5. **border** (optional)
6. **borderWidth** (optional)

**Returns**

1. `string`

## ScfaUi_BusyBox

```lua
ScfaUi_BusyBox( control, text, remastered, lightArgb )
```

*Interface · since next release · [source](../../../src/moho/ui/UiBusyDraw.cpp)*

Where the box the engine shows while the window stalls hangs (under control; the screen's top middle when nil), its words and its look.

**Arguments**

1. **control**
2. **text**
3. **remastered**
4. **lightArgb**

## ScfaUi_Corner

```lua
string ScfaUi_Corner( corner, radiusPixels, fill, [border], [borderWidth] )
```

*Interface · since 2026.12.001 · [source](../../../src/moho/ui/UiArtLua.cpp)*

One rounded corner (0 top left, clockwise), as a texture path.

**Arguments**

1. **corner**
2. **radiusPixels**
3. **fill**
4. **border** (optional)
5. **borderWidth** (optional)

**Returns**

1. `string`

## ScfaUi_Edges

```lua
changed, shown, gone ScfaUi_Edges( controls, out, [ownerKey], [owner] )
```

*Interface · since next release · [source](../../../src/moho/ui/UiArtLua.cpp)*

For each shown control whose layout reads, seven entries in out (control, left, top, right, bottom, depth, alpha); changed when out held other values; gone counts destroyed controls and, with ownerKey, those whose field ownerKey is no longer owner.

**Arguments**

1. **controls**
2. **out**
3. **ownerKey** (optional)
4. **owner** (optional)

**Returns**

1. **changed**
2. **shown**
3. **gone**

## ScfaUi_FrameOnChange

```lua
ScfaUi_FrameOnChange( control, most )
```

*Interface · since next release · [source](../../../src/moho/ui/UiArtLua.cpp)*

Calls control's OnFrame only when a control ScfaUi_Edges read changed or was shown or hidden, at least once in most + 1 frames, and in the next frame; 0 calls it every frame again.

**Arguments**

1. **control**
2. **most**

## ScfaUi_GraphBars

```lua
bool ScfaUi_GraphBars()
```

*Interface · since next release · [source](../../../src/moho/ui/UiArtLua.cpp)*

Whether ui_GraphBars is on: the net graph draws its bars as one GPU shape list per lane.

**Returns**

1. `bool`

## ScfaUi_Icon

```lua
string ScfaUi_Icon( svgElements, sizePixels, color, [strokeWidth], [viewBox] )
```

*Interface · since 2026.12.001 · [source](../../../src/moho/ui/UiArtLua.cpp)*

An icon drawn from SVG elements, as a texture path.

**Arguments**

1. **svgElements**
2. **sizePixels**
3. **color**
4. **strokeWidth** (optional)
5. **viewBox** (optional)

**Returns**

1. `string`

## ScfaUi_NativeLayout

```lua
bool ScfaUi_NativeLayout()
```

*Interface · since next release · [source](../../../src/moho/ui/UiLayoutLua.cpp)*

Whether ui.lua solves the layout of its builds in the engine (ui_NativeLayout).

**Returns**

1. `bool`

## ScfaUi_QuietFrames

```lua
bool ScfaUi_QuietFrames( [wake] )
```

*Interface · since next release · [source](../../../src/moho/ui/UiArtLua.cpp)*

Whether ui_QuietFrames leaves out calls now; wake = true counts a change only Lua knows of, so every control that asked (ScfaUi_FrameOnChange) is called in the next frame.

**Arguments**

1. **wake** (optional)

**Returns**

1. `bool`

## ScfaUi_ShapesActive

```lua
bool ScfaUi_ShapesActive()
```

*Interface · since next release · [source](../../../src/moho/ui/UiArtLua.cpp)*

Whether Bitmap:SetShapes layers are drawn on this renderer; without it a bitmap draws its texture instead.

**Returns**

1. `bool`

## ScfaUi_ShapeScale

```lua
number ScfaUi_ShapeScale( [scale] )
```

*Interface · since next release · [source](../../../src/moho/ui/UiArtLua.cpp)*

Screen pixels per design unit for every Bitmap:SetShapes layer (the interface's scale), set when given.

**Arguments**

1. **scale** (optional)

**Returns**

1. `number`

## ScfaUi_SolveLayout

```lua
bool ScfaUi_SolveLayout( rules, inputs, scale, out )
```

*Interface · since next release · [source](../../../src/moho/ui/UiLayoutLua.cpp)*

The edges of a ui.lua build solved in one call: 19 rule numbers per node, the root's 6 and 4 inputs per node, 6 numbers per node into out.

**Arguments**

1. **rules**
2. **inputs**
3. **scale**
4. **out**

**Returns**

1. `bool`

## ScfaUi_Svg

```lua
string ScfaUi_Svg( widthPixels, heightPixels, layers )
```

*Interface · since next release · [source](../../../src/moho/ui/UiArtLua.cpp)*

SVG documents drawn at that size, each blurred and faded on its own and laid over each other, as a texture path.

**Arguments**

1. **widthPixels**
2. **heightPixels**
3. **layers**

**Returns**

1. `string`
