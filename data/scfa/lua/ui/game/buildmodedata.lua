-- Engine hook (data/scfa, appended to FAF's /lua/ui/game/buildmodedata.lua): build mode (B, then a letter) works
-- with a UEF engineering drone selected. Build mode looks the selected builder up in buildModeKeys by blueprint, and
-- FAF's table has no entry for the drones, so the first letter only played the error sound and left build mode
-- (issue #555). The commander's drone builds what the commander builds (uea0001, BUILTBYCOMMANDER UEF), the support
-- commander's drone what a T3 engineer builds (uea0003, BUILTBYTIER3ENGINEER UEF); build mode still offers only what
-- the selection can build (buildmode.lua CanBuild).
do
    for drone, builder in { uea0001 = 'uel0001', uea0003 = 'uel0309' } do
        if not buildModeKeys[drone] and buildModeKeys[builder] then
            buildModeKeys[drone] = buildModeKeys[builder]
        end
    end
end
