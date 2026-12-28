-- Engine hook (data/scfa, mounted by the engine at /scfa and registered as a hook directory): appended to FAF's
-- /lua/ui/lobby/lobbyOptions.lua, so this file's locals are FAF's.
--
-- The options' texts are "<LOC scfa_lobopt_...>English": every place that shows an option gives it to LOC, which looks the
-- English up in launcher/lang.lua (userInit.lua), so a language change shows at once.
local langMod
local function Lang()
    if langMod == nil then
        local ok, m = pcall(import, '/scfa/modules/lua/ui/launcher/lang.lua')
        langMod = ok and type(m) == 'table' and type(m.T) == 'function' and m or false
    end
    return langMod or nil
end
local function T(text, ...)
    local m = Lang()
    if m then return m.T(text, unpack(arg)) end
    return arg.n > 0 and string.format(text, unpack(arg)) or text
end
local function N(count, one, other, ...)
    local m = Lang()
    if m and type(m.N) == 'function' then return m.N(count, one, other, unpack(arg)) end
    return string.format(count == 1 and one or other, count, unpack(arg))
end

-- Instant assist (src/moho/sim/FafGameVersion.h, EScfaSimFix::InstantAssist): an engineer told to assist a factory or
-- other structure it already stands in build range of works from where it stands instead of walking up first. It
-- changes what the sim computes, so it is a game option: the launch carries it to every player's sim and into the
-- replay, and the engine starts such a game only when every player's game has the feature.
table.insert(globalOpts, {
    default = 1,
    label = "<LOC scfa_lobopt_0001>Instant Assist",
    help = "<LOC scfa_lobopt_0002>Engineers told to assist a factory or other structure they are already in build range of work from where they stand, without walking up to it first. Every player needs this engine.",
    key = 'FafInstantAssist',
    values = {
        {
            text = "<LOC scfa_lobopt_0003>Off",
            help = "<LOC scfa_lobopt_0004>Engineers walk up to a factory before assisting it, as in the original game.",
            key = 'Off',
        },
        {
            text = "<LOC scfa_lobopt_0005>On",
            help = "<LOC scfa_lobopt_0006>Engineers in build range of a factory or structure assist it from where they stand.",
            key = 'On',
        },
    },
})

-- Build from range (EScfaSimFix::BuildFromReach, src/moho/unit/tasks/BuildReach.h): an engineer stops at the edge of its
-- build range, where it reaches as many of its queued buildings as it can. A game option for the same reason.
table.insert(globalOpts, {
    default = 1,
    label = "<LOC scfa_lobopt_0007>Build From Range",
    help = "<LOC scfa_lobopt_0008>Engineers build from as far away as they can reach. For several buildings in a row they stop on the way where they reach the most of them, so they drive less often. Every player needs this engine.",
    key = 'ScfaBuildFromReach',
    values = {
        {
            text = "<LOC scfa_lobopt_0003>Off",
            help = "<LOC scfa_lobopt_0009>An engineer that doesn't reach the next building drives right up to it, as in the original game.",
            key = 'Off',
        },
        {
            text = "<LOC scfa_lobopt_0005>On",
            help = "<LOC scfa_lobopt_0010>Engineers stop at the edge of their build range, where they reach the most of what they have queued.",
            key = 'On',
        },
    },
})

-- Player handicap (src/moho/sim/FafGameVersion.h, EScfaSimFix::ResourceBonus): with it on, the host can give a player
-- more income from the player's menu (lobby.lua), to even out a game. It changes what the sim computes, so the launch
-- carries it as it does instant assist. Off in every new lobby, whatever the host's last one had.
table.insert(globalOpts, {
    default = 1,
    label = "<LOC scfa_lobopt_0011>Player Handicap",
    help = "<LOC scfa_lobopt_0012>Lets the host give a weaker player extra income: click the player's name in the lobby. Such a game isn't rated. Every player needs this engine.",
    key = 'ScfaPlayerHandicap',
    values = {
        {
            text = "<LOC scfa_lobopt_0003>Off",
            help = "<LOC scfa_lobopt_0013>Every player has the normal income.",
            key = 'Off',
        },
        {
            text = "<LOC scfa_lobopt_0005>On",
            help = "<LOC scfa_lobopt_0014>The host can give each player up to 100% more mass and energy from their units and buildings. The bonus shows after the player's name. The game isn't rated.",
            key = 'On',
        },
    },
})

-- Carried players (docs/network/CARRIED_PLAYERS_LOBBY.md, issue #722): the lobby host's choice of a game in which only
-- the fastest PCs simulate. The host's game tells the engine (lobby.lua, CLobby.SetCarriedPlayers), which chooses who
-- simulates from what every player's game announced; the option itself changes nothing in the sim. A game server
-- simulates for everyone, so its own list of settings (server --describe-settings) doesn't have the option.
if not rawget(_G, 'ServerProgramSettings') then table.insert(globalOpts, {
    default = 1,
    label = "<LOC scfa_lobopt_0015>Carried Players",
    help = "<LOC scfa_lobopt_0016>When a PC would slow the game down, only the fastest PCs simulate it and the others are carried: a carried PC gets what its player sees from a simulating PC and sends its orders through it. Every player needs this engine. It changes nothing in a game on a server or restored from a save.",
    key = 'ScfaCarriedPlayers',
    values = {
        {
            text = "<LOC scfa_lobopt_0003>Off",
            help = "<LOC scfa_lobopt_0017>Every PC simulates the game, as in the original game.",
            key = 'Off',
        },
        {
            text = "<LOC scfa_lobopt_0005>On",
            help = "<LOC scfa_lobopt_0018>The fastest PCs simulate and carry the slower ones. The chat and the sim speed column say who.",
            key = 'On',
        },
    },
}) end

-- Spectator delay (src/server/HostedLaunch.h, SpectatorDelaySeconds): how far behind the game the people watching it
-- from outside are, so that nobody can tell a player what the enemy does now. The keys are seconds, as text. The game
-- server sends the game to its spectators itself, so only a game on a server has the option: lobby.lua puts it in the
-- list there (ScfaSpectatorDelayOption) and takes it out again elsewhere.
local spectatorDelay = {
    default = 5,
    label = "<LOC scfa_lobopt_0019>Spectator Delay",
    help = "<LOC scfa_lobopt_0020>How far behind the game spectators watch, so that nobody can tell a player what the enemy is doing now. Referees watch live, and so does a player whose whole team is out.",
    key = 'ScfaSpectatorDelay',
    values = {
        {
            text = "<LOC scfa_lobopt_0003>Off",
            help = "<LOC scfa_lobopt_0021>Spectators watch the game live.",
            key = '0',
        },
    },
}
local delayMinutes = { 1, 2, 5, 10, 15, 20, 30, 60 }
for _, minutes in delayMinutes do
    table.insert(spectatorDelay.values, { key = tostring(minutes * 60) })
end

-- The minutes in the language in use now: their number stands in the text, so they are written for each lobby.
local function NameDelays()
    for index, minutes in delayMinutes do
        local value = spectatorDelay.values[index + 1]
        value.text = N(minutes, '%d minute', '%d minutes')
        value.help = T("Spectators see the game %s late. When it is over, they get the rest at once.", value.text)
    end
end

--- Puts the option in the list (`shown`), or takes it out. Safe to repeat.
function ScfaSpectatorDelayOption(shown)
    NameDelays()
    for index, option in globalOpts do
        if option.key == spectatorDelay.key then
            if not shown then
                table.remove(globalOpts, index)
            end
            return
        end
    end
    if shown then
        table.insert(globalOpts, spectatorDelay)
    end
end
ScfaSpectatorDelayOption(rawget(_G, 'ServerProgramSettings') or rawget(_G, 'ServerLobbySession'))
