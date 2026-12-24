<!-- Made by tools/docs/lua_api.py from the source and data/lua-api.json: run its `render`, don't edit. -->

# Lua: CMauiBitmap

4 functions this engine adds or changes. [All of them](../lua-added.md) · [the reference](../README.md)

## CMauiBitmap:SetBars

```lua
CMauiBitmap:SetBars( bars )
```

*Interface · since next release · [source](../../../src/moho/ui/CMauiBitmap.cpp)*

Filled rectangles drawn as GPU shapes where the GPU can, five values each: left, top, width, height in screen pixels from the bitmap's top-left, and a colour; replaces a SetPlot graph

**Arguments**

1. **bars** (or nil)

## CMauiBitmap:SetPicture

```lua
bool CMauiBitmap:SetPicture( name, [color], [strokeScale] )
```

*Interface · since next release · [source](../../../src/moho/ui/CMauiBitmap.cpp)*

A picture of the interface's vector pack drawn by the GPU in place of the texture, `color` its currentColor, its strokes `strokeScale` times as wide; false when it can't be (no pack, no such picture, no GPU path): the texture stays

**Arguments**

1. **name** (or nil)
2. **color** (optional)
3. **strokeScale** (optional)

**Returns**

1. `bool`

## CMauiBitmap:SetPlot

```lua
CMauiBitmap:SetPlot( values, top, lineColor, lineWidth, [fillColor], [slots] )
```

*Interface · since next release · [source](../../../src/moho/ui/CMauiBitmap.cpp)*

A line graph across the bitmap drawn as GPU shapes where the GPU can: values spread evenly, the last at the right edge over `slots` places, `top` at the top; widths in design units

**Arguments**

1. **values** (or nil)
2. **top**
3. **lineColor**
4. **lineWidth**
5. **fillColor** (optional)
6. **slots** (optional)

## CMauiBitmap:SetShapes

```lua
CMauiBitmap:SetShapes( layers, [scale] )
```

*Interface · since next release · [source](../../../src/moho/ui/CMauiBitmap.cpp)*

Vector layers drawn in place of the texture where the GPU can, each { kind = 'box'|'line'|'circle', l, t, r, b, w, h, cut, round, notch, fill, scan, line, core, glow, halo, haloBlur, intensity, wash, washColor, washAlpha, washBlur, edge, edgeColor, shadow, shadowAlpha, shadowDrop, alpha, points, anchor }, lengths in design units times scale

**Arguments**

1. **layers** (or nil)
2. **scale** (optional)
