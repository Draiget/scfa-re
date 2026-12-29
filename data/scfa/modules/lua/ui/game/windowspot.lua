-- Added in our engine implementation: where a window that the player moves and resizes rests on the screen (the options,
-- gamemenu.lua): in the screen's pixels, with its size in units as well, which a new interface scale keeps.

local LayoutHelpers = import('/lua/maui/layouthelpers.lua')
local Scale = LayoutHelpers.ScaleNumber

--- A window of `width` x `height` units whose upper left corner is at `left`, `top` in its root, in units too.
function New(width, height, left, top)
    return { left = Scale(left), top = Scale(top), width = Scale(width), height = Scale(height), units = { width, height } }
end

--- The player moved or resized it to these pixels of the screen.
function Move(spot, root, left, top, width, height)
    spot.left, spot.top = left - root.Left(), top - root.Top()
    if width ~= spot.width or height ~= spot.height then
        spot.width, spot.height = width, height
        spot.units = { LayoutHelpers.InvScaleNumber(width), LayoutHelpers.InvScaleNumber(height) }
    end
end

--- The interface has another scale, or the game's window another size: `panel` grows or shrinks with it about its
--- middle, no larger than the screen, and all of it stays there. With its corner where it was, a larger scale took the
--- buttons at its lower edge off the screen.
function Fit(spot, root, panel)
    local across, down = root.Width(), root.Height()
    local width, height = math.min(Scale(spot.units[1]), across), math.min(Scale(spot.units[2]), down)
    local left = math.floor(spot.left + (spot.width - width) / 2)
    local top = math.floor(spot.top + (spot.height - height) / 2)
    spot.left, spot.top = math.max(0, math.min(left, across - width)), math.max(0, math.min(top, down - height))
    spot.width, spot.height = width, height
    panel.Left:Set(root.Left() + spot.left)
    panel.Top:Set(root.Top() + spot.top)
    panel.Width:Set(width)
    panel.Height:Set(height)
end
