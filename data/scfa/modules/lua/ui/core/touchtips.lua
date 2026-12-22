-- Added in our engine implementation (issue #480): which hover tips show, for a touch screen. A finger has no hover: a
-- tip shows while the finger is on its control, and the pointer leaves 300 ms after the last finger lifted, which took
-- the tip away as soon as the finger no longer covered it. A tip that a finger held on the screen now stays until the
-- next finger comes, or until it goes by itself (src/platform/touch/HeldTip.h). FAF's tooltips (the tooltip.lua hook)
-- and the launcher's tips (theme.lua Tip) say here when one shows and goes; the engine hears whether any shows
-- (Touch_TipShown, which only a game that takes a touch screen's fingers itself has a use for).

local shown = {}
local count = 0

local function Tell()
    local tell = rawget(_G, 'Touch_TipShown')
    if tell then
        tell(count > 0)
    end
end

--- `tip`, a control, shows: until it says Goes, or is destroyed where Watch watches it.
function Shows(tip)
    if tip and not shown[tip] then
        shown[tip] = true
        count = count + 1
        if count == 1 then
            Tell()
        end
    end
end

--- `tip` went: hidden or destroyed.
function Goes(tip)
    if tip and shown[tip] then
        shown[tip] = nil
        count = count - 1
        if count == 0 then
            Tell()
        end
    end
end

--- A tip that goes by being destroyed: it says so as it goes, ahead of the OnDestroy it had.
function Watch(tip)
    local onDestroy = tip.OnDestroy
    tip.OnDestroy = function(self)
        Goes(self)
        if onDestroy then
            return onDestroy(self)
        end
    end
end
