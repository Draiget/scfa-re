-- Updated UI visuals (Options > Interface, option key scfa_ui_remaster, off by default): the in-game interface drawn
-- with the remastered textures. Every faction gets the same machined-metal parts; a faction changes only the colour
-- of the light. Panels keep their size and place, so the layouts don't change: a texture the game asks for is looked
-- up under /scfa/textures/ui/remaster/<skin>/ first, then /scfa/textures/ui/remaster/common/, and the game's own
-- texture is used when neither has it. With the option off nothing here changes what the game draws.
--
-- The textures are made from the design by tools/ui-textures (README.md there).

local Prefs = import('/lua/user/prefs.lua')

local root = '/scfa/textures/ui/remaster/'

-- The option's value, read once and then kept by OnChosen; nil until first read.
local enabled = nil

--- Whether the updated visuals are on.
function Enabled()
    if enabled == nil then
        enabled = Prefs.GetOption('scfa_ui_remaster') == true
    end
    return enabled
end

-- What each looked-up name resolved to, per skin: a path, or false for "the game's own".
local cache = {}

--- The remastered texture for `filespec` (a name relative to a skin's texture folder, such as
--- '/game/resource-panel/resources_panel_bmp.dds') in `skin`, or nil when there is none or the option is off.
function Lookup(filespec, skin)
    if not Enabled() or type(filespec) ~= 'string' then
        return nil
    end
    local key = (skin or '') .. filespec
    local found = cache[key]
    if found == nil then
        found = false
        local candidates = { root .. (skin or 'uef') .. filespec, root .. 'common' .. filespec }
        for _, path in candidates do
            if DiskGetFileInfo(path) then
                found = path
                break
            end
        end
        cache[key] = found
    end
    return found or nil
end

-- A game's interface is up (not the menus, not the loading screen).
local function GameUiActive()
    return SessionIsActive() and not WorldIsLoading()
end

--- The options screen's `set` of scfa_ui_remaster. At startup the value is only taken; chosen in a game or a replay,
--- the interface is skinned and laid out again, as the rotate-skin key does, with the panels' state kept. Runs a frame
--- later, after the options screen has saved its table.
function OnChosen(value, startup)
    local on = value == true
    if startup then
        enabled = on
        return
    end
    ForkThread(function()
        WaitSeconds(0)
        if enabled == on then
            return
        end
        enabled = on
        cache = {}
        if GameUiActive() then
            local UIUtil = import('/lua/ui/uiutil.lua')
            UIUtil.UpdateCurrentSkin({})
        end
    end)
end
