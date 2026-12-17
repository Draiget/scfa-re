-- Engine hook (data/scfa, mounted by the engine at /scfa and registered as a hook directory): appended to
-- /lua/ui/uiutil.lua.
--
-- The rotate-skin key (UI_RotateSkin) calls RotateSkin, which calls SetCurrentSkin(name) without the override table
-- SetCurrentSkin reads (`overrideTable.faction_font_color`), so the key stopped with a Lua error. An empty table
-- is what "no overrides" means there.

do
    local OldSetCurrentSkin = SetCurrentSkin
    function SetCurrentSkin(skin, overrideTable)
        return OldSetCurrentSkin(skin, overrideTable or {})
    end
end

-- FAF's layout key lays the interface out again (SetCurrentLayout, then gamemain.lua's SetLayout). That pass anchors
-- a collapsed panel in the window again (an observer's economy panel in a replay came back empty) and makes the unit
-- view's ability frame anew at full opacity while the unit view stays faded out (an empty frame at the bottom of the
-- window). The UI Scale change keeps both as they were (/scfa/modules/lua/ui/uiscale.lua, KeepHud); so does the
-- layout key here.

-- Updated UI visuals (/scfa/modules/lua/ui/remaster/remaster.lua): with the option on, a texture of the current skin
-- comes from the remastered set when it has one. FAF's own lookup runs first in any case: it reads the current skin,
-- so a SkinnableFile still follows a skin change, and the option's switch (which sets the skin again) reaches it.

do
    local OldUIFile = UIFile
    local Remaster = nil
    function UIFile(filespec, checkMods)
        local found = OldUIFile(filespec, checkMods)
        if not Remaster then
            Remaster = import('/scfa/modules/lua/ui/remaster/remaster.lua')
        end
        if Remaster.Enabled() then
            return Remaster.Lookup(filespec, GetCurrentSkinName()) or found
        end
        return found
    end
end

do
    local OldSetCurrentLayout = SetCurrentLayout
    function SetCurrentLayout(layout)
        import('/scfa/modules/lua/ui/uiscale.lua').KeepHud(function()
            OldSetCurrentLayout(layout)
        end)
    end
end
