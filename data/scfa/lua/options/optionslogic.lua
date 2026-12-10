-- Engine hook (data/scfa, registered as a hook directory): appended to /lua/options/optionslogic.lua.
--
-- The renderer features the engine registers (src/moho/render/RenderFeatures.cpp: dynamic lights, anti-aliasing, ...) get one Options > Video
-- entry each, for the graphics API that is *running*: a feature the API cannot do has no entry, and the levels and the default are the ones
-- that API offers. The options module may be loaded before the device exists (reading the Graphics API option imports it), so the entries
-- are not added when options.lua loads but each time the options data is asked for, as soon as the engine knows the API; they are added once
-- per API. The level is stored as the key of the chosen state and applied to the feature's console variable. Changing the Graphics API needs
-- a restart, after which the list is built for the new API.
--
-- The Lua blocks of options.lua (and FAF's own file) keep working next to the registry: a feature whose key is already an option of the tab
-- (a block of options.lua, or FAF's file) is left out here, so every option shows once and a profile that stores the key keeps working.
do
    local baseGetOptionsData = GetOptionsData
    local syncedApi = nil

    function GetOptionsData()
        local data = baseGetOptionsData()
        if GetRenderFeatures then
            local info = GetRenderFeatures()
            -- The options of the ray-traced shadows (options.lua marks them requiresRayTracing) are listed wherever the engine has the
            -- commands; they do something only on a device that traces rays, so the others are left out once the device is known.
            if info.api ~= '' and not info.rayTracing then
                local video = data and data.video
                if video and video.items then
                    local kept = {}
                    for _, item in video.items do
                        if item.requiresRayTracing then
                            optionItemMap[item.key] = nil
                        else
                            table.insert(kept, item)
                        end
                    end
                    video.items = kept
                end
            end
            if info.api ~= '' and info.api ~= syncedApi then
                syncedApi = info.api
                local video = data and data.video
                if video and video.items then
                    -- drop the entries of an earlier sync, then add the ones of this API after the Graphics API entry
                    local kept = {}
                    for _, item in video.items do
                        if item.renderFeature then
                            optionItemMap[item.key] = nil
                        else
                            table.insert(kept, item)
                        end
                    end
                    video.items = kept
                    local function PositionAfter(key)
                        for index, item in video.items do
                            if item.key == key then
                                return index + 1
                            end
                        end
                        return nil
                    end
                    -- A feature is listed after the entry it names (a neighbour from FAF's file or another feature,
                    -- which is placed first when it is part of this list too). One that names none, or whose
                    -- neighbour is not on this tab, goes after the Graphics API entry, in the order the features
                    -- were registered, each after the last one placed that way.
                    local fallbackKey = 'graphics_api'
                    local function Place(feature)
                        if not optionItemMap[feature.key] then
                            local position = (feature.after ~= '' and PositionAfter(feature.after))
                            if not position then
                                position = PositionAfter(fallbackKey) or PositionAfter('graphics_api')
                                    or (table.getn(video.items) + 1)
                                fallbackKey = feature.key
                            end
                            -- The value a state sends to the console variable (the level when it names none), and
                            -- the keys a profile stores as numbers (options that existed before the registry). A
                            -- feature with numericKeys has only numbers; otherwise a key that is a whole number
                            -- ("0", "-1" of the ambient occlusion entry, which the old On / Off toggle stored as
                            -- numbers) is a number too, the others stay text.
                            local numeric = feature.numericKeys
                            local function KeyOf(text)
                                if numeric then
                                    return tonumber(text)
                                end
                                local number = tonumber(text)
                                if number ~= nil and tostring(number) == text then
                                    return number
                                end
                                return text
                            end
                            local states = {}
                            local valueOfKey = {}
                            for _, state in feature.states do
                                table.insert(states, { text = state.text, key = KeyOf(state.key) })
                                if state.value ~= '' then
                                    valueOfKey[KeyOf(state.key)] = state.value
                                else
                                    valueOfKey[KeyOf(state.key)] = tostring(state.level)
                                end
                            end
                            local console = feature.console
                            -- A feature stored under a new key (formerKey): a profile that holds nothing under it
                            -- gets the state it held under the former key as the default, unless that state is
                            -- formerKeyDropped (the old default, which the screen saved for every player). Read raw
                            -- (the engine's GetOptions): GetOption falls back on the defaults, which come from here.
                            local default = KeyOf(feature.default)
                            local rawOptions = rawget(_G, 'GetOptions')
                            if feature.formerKey and feature.formerKey ~= '' and rawOptions then
                                if rawOptions(feature.key) == nil then
                                    local former = rawOptions(feature.formerKey)
                                    if former ~= nil and tostring(former) ~= feature.formerKeyDropped
                                        and valueOfKey[KeyOf(tostring(former))] ~= nil then
                                        default = KeyOf(tostring(former))
                                    end
                                end
                            end
                            local item = {
                                title = feature.title,
                                key = feature.key,
                                type = 'toggle',
                                default = default,
                                restart = feature.restart,
                                tip = feature.tip,
                                renderFeature = true,
                                set = function(key, value, startup)
                                    -- a profile written while such a key was text ("0") still selects its state
                                    local send = valueOfKey[value]
                                    if send == nil and type(value) == 'string' and tonumber(value) ~= nil then
                                        send = valueOfKey[tonumber(value)]
                                    end
                                    if console and console ~= '' and send then
                                        ConExecute(console .. ' ' .. send)
                                    end
                                end,
                                custom = { states = states },
                            }
                            table.insert(video.items, position, item)
                            optionItemMap[feature.key] = item
                        end
                    end
                    local pending = info.features
                    while table.getn(pending) > 0 do
                        local waiting = {}
                        for _, feature in pending do
                            local anchorPending = false
                            if feature.after ~= '' and not PositionAfter(feature.after) then
                                for _, other in pending do
                                    if other.key == feature.after and other.key ~= feature.key then
                                        anchorPending = true
                                    end
                                end
                            end
                            if anchorPending then
                                table.insert(waiting, feature)
                            else
                                Place(feature)
                            end
                        end
                        if table.getn(waiting) == table.getn(pending) then
                            -- features that name each other: list them in registration order
                            for _, feature in waiting do
                                Place(feature)
                            end
                            waiting = {}
                        end
                        pending = waiting
                    end
                    -- A Lua block of options.lua whose neighbour is a feature of this list (sun shafts) could not
                    -- find it when options.lua ran and went to the end of the tab; it names that neighbour in
                    -- `follows` and moves next to it now, in the order of the tab.
                    local following = {}
                    for _, item in video.items do
                        if item.follows and not item.renderFeature then
                            table.insert(following, item)
                        end
                    end
                    for _, item in following do
                        local anchor = PositionAfter(item.follows)
                        if anchor then
                            for index, other in video.items do
                                if other == item then
                                    table.remove(video.items, index)
                                    if index < anchor then
                                        anchor = anchor - 1
                                    end
                                    break
                                end
                            end
                            table.insert(video.items, anchor, item)
                        end
                    end
                end
            end
        end
        return data
    end
end

-- Visual presets and lighter defaults on weak graphics cards (issue #553). Options > Video's Visual preset entry
-- (key 'scfa_visual_preset', options.lua) sets this engine's render additions together: Original turns every one off
-- (the shipped look), Balanced keeps the cheap ones (anti-aliasing, sharpening, grading, texture filtering, light water
-- reflections, shadows that stop at hills) and turns off the costly ones (ambient occlusion, the wave simulation, the
-- water's screen-space reflections and detail, the near shadow cascades, soft particles, the opt-in effects), Enhanced
-- gives every one the default the engine registers for the running graphics API. Changing one of them by hand makes the
-- preset Custom.
--
-- The engine reports a weak graphics card (GetRenderFeatures().lowPowerGpu: an integrated GPU, or one with less than
-- 2.5 GiB of its own memory; ren_LowPowerGpu overrides it). There the defaults of those options are Balanced's, so a
-- profile that holds none of them yet (a first start) starts on Balanced; values a profile holds are never changed.
-- This runs inside GetOptionsData, which GetCurrent calls before it saves the defaults of the options a profile lacks;
-- the engine first applies the options (OPTIONS_Apply) after it has created the device, so the card is known then.
ScfaVisualPresetOrder = { 'enhanced', 'balanced', 'original' }
ScfaVisualPresets = {
    -- every key at the default the engine or options.lua gives it
    enhanced = {},
    balanced = {
        ambient_occlusion = 0,
        water_sim = 0,
        water_quality = 1,
        water_reflections = 0,
        water_caustics = 1,
        water_detail = 0,
        shadow_cascades = 0,
        shadow_filtering = 'low',
        fxaa_on = 1,
        sharpen_level = 1,
        grade_on = 1,
        texture_anisotropy = 1,
        soft_particles = 'off',
        taa = 0,
        atmosphere = 0,
        bloom_wide_level = 0,
        dynlights_quality = 'off',
        ray_traced_shadows_optin = 0,
        ray_traced_ao_optin = 0,
        ray_water_optin = 0,
        ray_bounce_optin = 0,
    },
    original = {
        ambient_occlusion = 0,
        water_sim = 0,
        water_quality = 0,
        water_reflections = 0,
        water_caustics = 0,
        water_detail = 0,
        shadow_cascades = 0,
        shadow_filtering = 'off',
        fxaa_on = 0,
        sharpen_level = 0,
        grade_on = 0,
        texture_anisotropy = 0,
        soft_particles = 'off',
        taa = 0,
        atmosphere = 0,
        bloom_wide_level = 0,
        dynlights_quality = 'off',
        ray_traced_shadows_optin = 0,
        ray_traced_ao_optin = 0,
        ray_water_optin = 0,
        ray_bounce_optin = 0,
    },
}

do
    local presetKey = 'scfa_visual_preset'
    local applyingPreset = false
    -- The preset last picked on the screen (nil: the one the profile holds, or the entry's default).
    local chosenPreset = nil

    local function HasState(item, value)
        local states = item.custom and item.custom.states
        if not states then
            return false
        end
        for _, state in states do
            if state.key == value then
                return true
            end
        end
        return false
    end

    -- The value preset `name` gives `item`, or nil when the item has no such state on this graphics API.
    local function PresetValue(name, item)
        local preset = ScfaVisualPresets[name]
        if not preset then
            return nil
        end
        local value = preset[item.key]
        if value == nil then
            value = item.scfaBaseDefault
            if value == nil then
                value = item.default
            end
        end
        if HasState(item, value) then
            return value
        end
        return nil
    end

    local function ManagedItems()
        local items = {}
        local seen = {}
        for _, preset in ScfaVisualPresets do
            for key in preset do
                if not seen[key] then
                    seen[key] = true
                    local item = optionItemMap and optionItemMap[key]
                    if item then
                        table.insert(items, item)
                    end
                end
            end
        end
        return items
    end

    -- Options > Video's Visual preset: show the values of preset `name` on the screen (they wait for Apply there).
    function ScfaApplyVisualPreset(name)
        chosenPreset = name
        if not ScfaVisualPresets[name] then
            return
        end
        applyingPreset = true
        for _, item in ManagedItems() do
            local value = PresetValue(name, item)
            if value ~= nil then
                SetValue(item.key, value, true)
            end
        end
        applyingPreset = false
    end

    -- The preset whose values `valueOf(item)` all match, or 'custom'.
    local function MatchingPreset(valueOf)
        local items = ManagedItems()
        for _, name in ScfaVisualPresetOrder do
            local matches = true
            for _, item in items do
                local want = PresetValue(name, item)
                if want ~= nil and valueOf(item) ~= want then
                    matches = false
                    break
                end
            end
            if matches then
                return name
            end
        end
        return 'custom'
    end

    local baseGetOptionsData = GetOptionsData
    local settledApi = nil
    local loggedLowPower = false

    function GetOptionsData()
        local data = baseGetOptionsData()
        local info = GetRenderFeatures and GetRenderFeatures()
        if not info or info.api == '' or info.api == settledApi or not optionItemMap then
            return data
        end
        settledApi = info.api
        local saved = Prefs.GetFromCurrentProfile('options') or {}

        if info.lowPowerGpu then
            if not loggedLowPower then
                loggedLowPower = true
                LOG('Options: low-power graphics card (' .. tostring(info.lowPowerReason)
                    .. '); settings this profile does not hold yet start on the Balanced visual preset')
            end
            for key, value in ScfaVisualPresets.balanced do
                local item = optionItemMap[key]
                if item and saved[key] == nil and HasState(item, value) then
                    if item.scfaBaseDefault == nil then
                        item.scfaBaseDefault = item.default
                    end
                    item.default = value
                end
            end
        end

        -- A hand-made change to one of the preset's options makes the preset Custom. The registry's entries are
        -- made again for each graphics API, so each gets the watch when it is new.
        for _, item in ManagedItems() do
            if not item.scfaPresetWatch then
                item.scfaPresetWatch = true
                local watched = item
                local baseUpdate = item.update
                item.update = function(control, value)
                    if baseUpdate then
                        baseUpdate(control, value)
                    end
                    -- A value the chosen preset gives keeps it (Defaults sets the preset entry first, then each option).
                    if not applyingPreset then
                        local chosen = chosenPreset
                        if chosen == nil then
                            local savedNow = Prefs.GetFromCurrentProfile('options') or {}
                            local presetItem = optionItemMap[presetKey]
                            chosen = savedNow[presetKey]
                            if chosen == nil and presetItem then
                                chosen = presetItem.default
                            end
                        end
                        if chosen ~= 'custom' and PresetValue(chosen, watched) ~= value then
                            chosenPreset = 'custom'
                            SetValue(presetKey, 'custom', true)
                        end
                    end
                end
            end
        end

        -- The preset entry's default: the preset the profile's values (or the defaults it will get) match. A first
        -- start gets Enhanced, or Balanced on a weak card; a profile changed by hand before presets existed, Custom.
        local presetItem = optionItemMap[presetKey]
        if presetItem then
            presetItem.default = MatchingPreset(function(item)
                local value = saved[item.key]
                if value == nil then
                    value = item.default
                end
                return value
            end)
        end
        return data
    end
end
