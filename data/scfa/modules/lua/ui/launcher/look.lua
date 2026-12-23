-- The launcher's look, which every screen of it takes from theme.lua: Metal, dark machined glass lit by light tubes
-- along cut corners, the game's title face for headings (the remastered interface's look, on Windows and other
-- desktops), or Modern, frameless translucent panels with rounded corners over the battle and one accent (the Android
-- app). The player's choice (option scfa_launcher_look) or /launcherlook <metal|modern> overrides the system's. Panels
-- are drawn by the GPU as vector shapes (Bitmap:SetShapes) where the renderer can, flat where it can't.

local Prefs = import('/lua/user/prefs.lua')

local kLooks = { metal = true, modern = true }

-- A start-up argument's values, or nil (also where the host has no command line, as the Lua tests).
local function Arg(name)
    local get = rawget(_G, 'GetCommandLineArg')
    local values = get and get(name, 1)
    return values and values[1] or nil
end

-- Whether the game's files hold `path`.
local function HasFile(path)
    local info = rawget(_G, 'DiskGetFileInfo')
    return info ~= nil and info(path) and true or false
end

local chosen = nil

--- The system the game runs on: 'windows', 'android', 'macos' or 'linux'. /lookplatform <name> stands in for it in
--- what follows it here (the look, which options a game opens, the remastered look's default): a test hook, so the
--- Android app's screens can be checked on a desktop.
function Platform()
    local test = Arg('/lookplatform')
    if test then
        return string.lower(tostring(test))
    end
    local platform = rawget(_G, 'ScfaProfile_Platform')
    return platform and platform() or 'windows'
end

--- The look the system gets when the player hasn't chosen one.
function Default()
    return Platform() == 'android' and 'modern' or 'metal'
end

--- 'metal' or 'modern'.
function Name()
    if chosen == nil then
        local flag = Arg('/launcherlook')
        local wanted = flag and string.lower(tostring(flag)) or Prefs.GetOption('scfa_launcher_look')
        chosen = kLooks[wanted] and wanted or Default()
    end
    return chosen
end

function Metal()
    return Name() == 'metal'
end

function Modern()
    return Name() == 'modern'
end

--- Takes the look chosen in the options (`value` 'auto', 'metal' or 'modern'); true when it changed.
function OnChosen(value)
    local was = Name()
    chosen = kLooks[value] and value or Default()
    return chosen ~= was
end

--- Takes `value` as OnChosen does and, when the look changed, paints the launcher's pieces and builds the menus again
--- in it (the option, and a switch to a profile that chose another look).
function Choose(value)
    ForkThread(function()
        WaitSeconds(0)
        if OnChosen(value) then
            import('/scfa/modules/lua/ui/launcher/theme.lua').ApplyLook()
            local UiScale = import('/scfa/modules/lua/ui/uiscale.lua')
            if UiScale.CanRebuildMenus() then
                UiScale.RebuildMenus()
            end
        end
    end)
end

--- Follows the option of the profile now in use, after a profile switch.
function FollowProfile()
    Choose(Prefs.GetOption('scfa_launcher_look'))
end

--- Whether panels are drawn as GPU shapes on this renderer.
function Shaped()
    local active = rawget(_G, 'ScfaUi_ShapesActive')
    return active ~= nil and active() and true or false
end

-- The light of the remastered look (remaster/vector.lua's UEF palette): the launcher has no faction.
local kLight = { core = 'f2fdff', glow = '8ed3de', dim = '6a98a2' }

local function A(alpha, rgb)
    return string.format('%02x', math.max(0, math.min(255, math.floor(alpha * 255 + 0.5)))) .. rgb
end

Light = kLight

-- The colours of theme.lua's Colors in each look, from the mockup's launcher (tmp/claude/uiremaster/src/launcher.js
-- lnKit): Metal's dark glass and dimmed light, Modern's white veils on a near-black ground. battleDim darkens the
-- battle behind the launcher: the mockup's dark layer over the world (Metal's holo glass adds its own; Modern's is
-- its dark layer and side fade in one).
local kColors = {
    metal = {
        page = 'ff030608', rail = 'e004080a', bar = '00000000', panel = A(0.64, '04080a'), field = A(0.78, '04080a'),
        raised = A(0.7, '04080a'), hover = A(0.16, kLight.glow), selected = A(0.2, kLight.glow),
        line = A(0.55, kLight.dim), lineStrong = A(0.9, kLight.dim), accent = 'ff' .. kLight.glow,
        accentDeep = A(0.3, kLight.glow), accentHover = A(0.45, kLight.glow), text = 'ffe9f1f3', muted = 'ffb3c2c6',
        subtle = 'ff8fa0a5', good = 'ff8fe06a', warn = 'ffffc04a', bad = 'ffff5a4a', gold = 'ffe0b55a',
        violet = 'ffa98bf5', clear = '00000000', battleDim = A(0.55, '020507'),
    },
    modern = {
        page = 'ff03060a', rail = 'd105080b', bar = 'd105080b', panel = A(0.86, '0a1015'), field = A(0.06, 'ffffff'),
        raised = A(0.07, 'ffffff'), hover = A(0.12, 'ffffff'), selected = A(0.14, kLight.glow),
        line = A(0.09, 'ffffff'), lineStrong = A(0.16, 'ffffff'), accent = 'ff' .. kLight.glow,
        accentDeep = 'ff' .. kLight.glow, accentHover = 'ffb4e4ec', text = 'ffe9f1f3', muted = 'ffb3c2c6',
        subtle = 'ff8fa0a5', good = 'ff8fe06a', warn = 'ffffc04a', bad = 'ffff6a5e', gold = 'ffe0b55a',
        violet = 'ffa98bf5', clear = '00000000', battleDim = A(0.69, '03060a'),
    },
}

--- The look's colours, for theme.lua's Colors.
function Colors()
    return kColors[Name()]
end

--- Text on the accent (Modern's filled buttons and chips).
OnAccent = 'ff061014'

-- Corners per kind of panel, in layout units: Metal cuts them, Modern rounds them (a pill is half the height).
local kCorners = {
    metal = { panel = 9, card = 9, button = 6, field = 6, chip = 6, row = 5, tag = 3, box = 3, choice = 6, pop = 10 },
    modern = { panel = 12, card = 12, button = 10, field = 17, chip = 15, row = 8, tag = 9, box = 5, choice = 16, pop = 14 },
}

--- The shape layers of a panel of kind `kind` with `fill` and a one-unit `line` (colours 'aarrggbb'); `lit` adds
--- Metal's light tube and its wash along the outline (a selected or focused panel), Modern's accent outline.
function PanelLayers(kind, fill, line, lit)
    local corner = kCorners[Name()][kind or 'panel'] or 8
    local layer = { l = 0, t = 0, r = 0, b = 0 }
    if Modern() then
        layer.round = corner
    else
        layer.cut = corner
    end
    if fill and string.sub(fill, 1, 2) ~= '00' then
        layer.fill = fill
    end
    local layers = { layer }
    if lit and Metal() then
        local tube = { l = 0, t = 0, r = 0, b = 0, cut = corner, line = 1, core = 'ff' .. kLight.core,
            glow = 'ff' .. kLight.glow, intensity = 0.7, wash = 14, washColor = 'ff' .. kLight.glow, washAlpha = 0.3 }
        table.insert(layers, tube)
    elseif line and line ~= fill and string.sub(line, 1, 2) ~= '00' then
        layer.line = lit and 1.5 or 1
        layer.core = line
    end
    return layers
end

--- The look's body face and its bold one: Exo 2 (scfa-ui.nx2) where the archive has it, else the game's Arial.
function BodyFont()
    if HasFile('/scfa/fonts/Exo2-SemiBold.ttf') then
        return 'Exo 2 SemiBold'
    end
    return 'Arial'
end

function BoldFont()
    if HasFile('/scfa/fonts/Exo2-Bold.ttf') then
        return 'Exo 2 Bold'
    end
    return 'Arial Bold'
end
