-- Added in our engine implementation (issue #712): the engine's own changes to FAF's interface that are on by default
-- are opt-in in a game or replay that FAF's client started, so FAF's players see FAF's interface until they choose
-- otherwise. Such an option has three states: false, true, and 'auto' (its default), which is on except there.

--- Whether FAF's client started this run (GetEngineInfo().FafClientStart); false on an engine without the field.
function FromFafClient()
    local info = rawget(_G, 'GetEngineInfo')
    if not info then
        return false
    end
    local ok, engine = pcall(info)
    return ok and type(engine) == 'table' and engine.FafClientStart == true
end

--- Whether the option `key` is on: true or false as the player set it, and 'auto' (or no value) on unless FAF's client
--- started this run.
function On(key)
    local value = import('/lua/user/prefs.lua').GetOption(key)
    if value == true or value == false then
        return value
    end
    return not FromFafClient()
end
