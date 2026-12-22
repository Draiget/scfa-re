-- Interface text (Options > Video, option key interface_text) as the engine draws it: the player's choice, or Smooth
-- while the remastered UI look is on (/scfa/modules/lua/ui/remaster/remaster.lua), whose panels are made for the
-- distance-field text. Applied when either option is chosen and when a game, a replay or the menus start, since the
-- look's "In replays" choice turns it on only in replays.

local Prefs = import('/lua/user/prefs.lua')

-- Option values are levels, so a saved preference never reaches the commands as text.
-- 13: the GDI glyphs' hinting matters most below about 13 px, where MSDF text is softer and dimmer.
local modes = {
    [0] = { on = '0', minSize = '1' },
    [1] = { on = '1', minSize = '13' },
    [2] = { on = '1', minSize = '1' },
}
local smooth = 2

-- The player's choice, once taken from the option or the profile.
local choice = nil

--- Whether the engine has the console command `command`.
function Supported(command)
    -- The engine's Lua reports C functions as 'cfunction'.
    local kind = type(ConTextMatches)
    if kind ~= 'function' and kind ~= 'cfunction' then
        return false
    end
    local ok, matches = pcall(ConTextMatches, command)
    if not ok or type(matches) ~= 'table' then
        return false
    end
    for _, name in ipairs(matches) do
        if name == command then
            return true
        end
    end
    return false
end

--- Whether the remastered UI look is on now, which draws every interface text smooth.
function RemasterForcesSmooth()
    local ok, on = pcall(function() return import('/scfa/modules/lua/ui/remaster/remaster.lua').Enabled() end)
    return ok and on == true
end

--- Sets the engine's text switches: `value` is the player's newly chosen level, or nil to keep the one taken before.
function Apply(value)
    if not (Supported('ren_MsdfText') and Supported('ren_MsdfTextMinSize')) then
        return
    end
    if value ~= nil then
        choice = value
    elseif choice == nil then
        choice = Prefs.GetOption('interface_text')
    end
    local level = RemasterForcesSmooth() and smooth or choice
    local mode = modes[level] or modes[smooth]
    ConExecute('ren_MsdfTextMinSize ' .. mode.minSize)
    ConExecute('ren_MsdfText ' .. mode.on)
end

--- The options screens' check of interface_text: while the values being edited turn the remastered look on, why the
--- row can't be changed and the level it shows (Smooth); nil when it can.
function Locked(pending)
    if pending and pending.scfa_ui_remaster == true then
        return 'The remastered UI look always draws interface text Smooth. Turn the look off to choose here.', smooth
    end
    return nil
end
