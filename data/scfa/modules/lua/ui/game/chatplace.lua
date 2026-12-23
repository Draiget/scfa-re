-- The chat's window at the design's place (the ChatInterface.lua hook), until the player gives it one: asked anew each
-- frame, as the place depends on the UI scale, the unit view and the minimap.

--- One frame's look at `win`: puts it at the place `win._scfaWanted` says (its top and bottom), if it has one, and says
--- whether its height changed, so that it is drawn for the new one. While FAF's Window moves or sizes the window by a
--- drag (_sizeLock), it is left to the drag, whose end drops _scfaWanted.
function Follow(win)
    if not win._scfaWanted or win._sizeLock then
        return false
    end
    local top, bottom = win._scfaWanted()
    if top == win.Top() and bottom == win.Bottom() then
        return false
    end
    local resized = bottom - top ~= win.Bottom() - win.Top()
    win.Top:Set(top)
    win.Bottom:Set(bottom)
    return resized
end
