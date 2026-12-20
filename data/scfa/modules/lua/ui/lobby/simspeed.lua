-- The lobby's sim speed (issue #779): it replaces FAF's CPU score in both lobby screens, ours
-- (/scfa/modules/lua/ui/room/roomview.lua) and FAF's classic one (the hook in /scfa/lua/ui/lobby/lobby.lua).
--
-- The engine measures this PC with the sim-speed probe, a short sim on a thread of its own (ScfaSimProbe_Start), and
-- keeps the result, the probe curve, in the preferences: SimProbeCurve, with CPUBenchmark holding its regular beat at
-- 5,000 units in tenths of a ms. The lobby sends both in FAF's CPUBenchmark message (Result and Curve). From every
-- player's curve and reference games like the one being set up, ScfaSimSpeed_Predict gives what the slot shows: the
-- speed the game settles on, game time per real time, the p99 beat, and the share of similar games in which the speed
-- falls below +0, with the minutes when it starts.

local MapUtil = import('/lua/ui/maputil.lua')

local curves = {} -- player name -> curve text
local startedOnce = false
local mapSizes = {} -- scenario file -> map width in game units

--- Whether this engine has the probe (an older build or the shipped game doesn't).
function Available()
    return rawget(_G, 'ScfaSimProbe_State') ~= nil and rawget(_G, 'ScfaSimSpeed_Predict') ~= nil
end

--- ScfaSimProbe_State(), or nil.
function State()
    return Available() and ScfaSimProbe_State() or nil
end

--- This PC's curve text, when it has a usable one.
function LocalCurve()
    local state = State()
    return state and state.curve or nil
end

--- The probe's progress while it runs: "step k of n", or nil.
function Progress()
    local state = State()
    if not state or not state.running then
        return nil
    end
    if state.step < 0 then
        return 'loading'
    end
    return string.format('step %d of %d', state.step + 1, state.steps)
end

--- Starts the probe when this PC has no fresh curve (none, another build or CPU, or 30 days old), or always with
--- `force`. Once a session, unless a game's start or the lobby's map load stopped it. True when it started.
function MaybeStart(force)
    local state = State()
    if not state or state.running then
        return false
    end
    if not force and (not state.stale or (startedOnce and state.outcome ~= 'stopped')) then
        return false
    end
    if ScfaSimProbe_Start() then
        startedOnce = true
        LOG('scfa-re: sim-speed probe started' .. (force and ' (asked for)' or ' (no fresh curve)'))
        return true
    end
    return false
end

--- Waits for a running probe; true when it ended with a new curve. `onTick(progress)` is called each half second.
function Wait(onTick)
    local state = State()
    if not state then
        return false
    end
    local before = state.finished
    while state.running do
        if onTick then
            onTick(Progress())
        end
        WaitSeconds(0.5)
        state = State()
    end
    return state.finished > before and state.outcome == 'done'
end

--- The local player's value as FAF's lobby stores it: CPUBenchmark, the regular beat at 5,000 probe units in tenths
--- of a ms, when the curve behind it is usable.
function LocalValue()
    if not LocalCurve() then
        return nil
    end
    local value = GetPreference('CPUBenchmark')
    return type(value) == 'number' and value or nil
end

--- Keeps a player's curve text; longer than the engine accepts (4,096 characters), it is dropped. True when it changed.
function SetCurve(name, text)
    if name and type(text) == 'string' and text ~= '' and string.len(text) <= 4096 and curves[name] ~= text then
        curves[name] = text
        return true
    end
    return false
end

function Curve(name)
    return name and curves[name] or nil
end

function Curves()
    return curves
end

--- Forgets every other player's curve (a new lobby).
function Reset()
    curves = {}
end

local function MapSize(scenarioFile)
    if not scenarioFile or scenarioFile == '' then
        return nil
    end
    if mapSizes[scenarioFile] == nil then
        local ok, scenario = pcall(MapUtil.LoadScenario, scenarioFile)
        mapSizes[scenarioFile] = ok and scenario and scenario.size and scenario.size[1] or false
    end
    return mapSizes[scenarioFile] or nil
end

--- The speed the game starts at: +4 for "fast", +0 otherwise (LaunchInfoBuilder.cpp).
local function RequestedSpeed(options)
    return options and options.GameSpeed == 'fast' and 4 or 0
end

--- The prediction for the lobby's game: { references, game, bySlot = { [slot] = prediction } }, or nil. A prediction
--- is { known, speed, throughput, p99, share, from, to, beyond }; `known` is false for a player without a curve, and
--- the game's has `missing`, the players it leaves out. While the engine works it out on its own thread, the answer is
--- { pending = true, bySlot = {} }: ask again once Busy() is false.
function Predict(gameInfo, maxSlots)
    if not Available() or not gameInfo or not gameInfo.PlayerOptions then
        return nil
    end
    local slots, texts = {}, {}
    local armies, ai = 0, false
    for slot = 1, maxSlots or 16 do
        local player = gameInfo.PlayerOptions[slot]
        if player then
            armies = armies + 1
            if player.Human then
                table.insert(slots, slot)
                table.insert(texts, Curve(player.PlayerName) or false)
            else
                ai = true
            end
        end
    end
    if armies == 0 then
        return nil
    end
    local options = gameInfo.GameOptions or {}
    local result = ScfaSimSpeed_Predict({
        count = table.getn(slots),
        curves = texts,
        players = armies,
        ai = ai,
        mapSize = MapSize(options.ScenarioFile) or 512,
        requested = RequestedSpeed(options),
        lag = 500,
    })
    if not result then
        return nil
    end
    result.bySlot = {}
    if result.pending then
        return result
    end
    for i, slot in slots do
        result.bySlot[slot] = result.players[i]
    end
    return result
end

--- Whether the engine is still working out a prediction (ScfaSimSpeed_Busy).
function Busy()
    return rawget(_G, 'ScfaSimSpeed_Busy') ~= nil and ScfaSimSpeed_Busy() or false
end

local function Percent(share)
    return string.format('%d%%', math.floor(share * 100 + 0.5))
end

--- A prediction's look: 'good' when the game holds +0 in every similar game, 'warn' below a third, 'bad' above.
function Severity(p)
    if not p or not p.known then
        return 'muted'
    elseif p.share <= 0 then
        return 'good'
    elseif p.share < 1 / 3 then
        return 'warn'
    end
    return 'bad'
end

--- The slot's short text: the share of similar games that fall below +0 ("0%" holds), "..." while this PC measures
--- or the prediction is being worked out, "?" without a curve.
function Short(p, measuring)
    if measuring then
        return '...'
    elseif not p or not p.known then
        return '?'
    end
    return Percent(p.share)
end

local function Signed(speed)
    return speed >= 0 and ('+' .. speed) or tostring(speed)
end

--- The tooltip's lines for a player's (or the game's) prediction. `measuring` is true while this PC measures, and
--- 'predicting' while the engine works out the prediction.
function Describe(p, references, measuring)
    if measuring == 'predicting' then
        return 'Working out the sim speed for this game.'
    elseif measuring then
        return 'Measuring this PC\'s sim speed (' .. (Progress() or 'starting') .. '). The lobby stays usable.'
    elseif not p or not p.known then
        return 'No sim-speed measurement from this player yet. Players on an older build or the FAF client send none.'
    end
    local lines = {
        string.format('Game speed: %s.', Signed(p.speed)),
        string.format('Game time per real time: %.2f.', p.throughput),
        string.format('Slowest 1 %% of beats: %d ms or longer.', math.floor(p.p99 + 0.5)),
    }
    if p.share > 0 then
        local when = p.from >= 0 and (p.to - p.from >= 1 and
            string.format(', from minute %d to %d', math.floor(p.from), math.ceil(p.to)) or
            string.format(', near minute %d', math.floor(p.from + 0.5))) or ''
        table.insert(lines, string.format('Falls below +0 in %s of %d similar games%s.', Percent(p.share),
            references or 0, when))
    else
        table.insert(lines, string.format('Holds +0 in all %d similar games.', references or 0))
    end
    if p.beyond then
        table.insert(lines, 'Some of those games have more units than the measurement reached: less certain.')
    end
    if p.missing and p.missing > 0 then
        table.insert(lines, string.format('Leaves out %d %s without a measurement, who may be slower.', p.missing,
            p.missing == 1 and 'player' or 'players'))
    end
    return table.concat(lines, '\n')
end

--- At a game's start (gamemain.lua): what the engine needs to compare the game, once it ends, with reference games like
--- it, so played games refine this PC's curve. Not for replays or the launcher's background battle.
function NoteGame()
    if rawget(_G, 'ScfaSimSpeed_NoteGame') == nil then
        return
    end
    local info = SessionGetScenarioInfo()
    local armies = GetArmiesTable().armiesTable or {}
    local count, ai = 0, false
    for _, army in armies do
        if not army.civilian then
            count = count + 1
            if not army.human then
                ai = true
            end
        end
    end
    ScfaSimSpeed_NoteGame({ players = count, ai = ai, mapSize = info and info.size and info.size[1] or 0 })
end
