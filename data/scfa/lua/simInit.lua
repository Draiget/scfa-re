-- Engine hook on /lua/simInit.lua (appended to FAF's file).
--
-- The launcher's changelog preview starts a sandbox skirmish with the game option ScfaPreview (the unit and its
-- changed values); the scene is built once the session has begun. Any other game is untouched.

do
    local beginSession = BeginSession
    function BeginSession()
        beginSession()
        local options = ScenarioInfo.Options or {}
        if type(options.ScfaPreview) == 'table' then
            ForkThread(import('/scfa/modules/lua/sim/unitpreview.lua').Run, options.ScfaPreview)
        end
    end
end

-- The single-player campaign (issue #573) on FAF's game data, which expects pieces only FAF's co-op mode supplies:
-- * FAF's /lua/cinematics.lua loops over ScenarioInfo.HumanPlayers (army name -> army index) when a cinematic ends,
--   and only co-op's simInit hook fills it. The script stopped there, so the tutorial never made its commander.
-- * FAF's /lua/scenariotriggers.lua (AreaTriggerThread) calls ScenarioUtils.GetUnitsInArea and FindUnitInArea, which
--   FAF's /lua/sim/scenarioutilities.lua no longer has (now GetUnitsInMultiRect, FindUnitInMultiRect); co-op replaces
--   that thread. Operation 1's area triggers stopped with "access to nonexistent global variable".
-- Both only in a single-player campaign game: not a skirmish, no HumanPlayers from co-op, one human army. Co-op,
-- skirmish and every multiplayer game stay as they were.
do
    local fillHumanPlayers = false

    local function IsSinglePlayerCampaign()
        if ScenarioInfo.type == 'skirmish' or ScenarioInfo.HumanPlayers ~= nil then
            return false
        end
        local humans = 0
        for _, army in (ScenarioInfo.ArmySetup or {}) do
            if army.Human then
                humans = humans + 1
            end
        end
        return humans == 1
    end

    local campaignSetupSession = SetupSession
    function SetupSession()
        campaignSetupSession()
        fillHumanPlayers = IsSinglePlayerCampaign()
        if fillHumanPlayers then
            ScenarioInfo.HumanPlayers = {}
            local ScenarioUtils = import('/lua/sim/scenarioutilities.lua')
            if not rawget(ScenarioUtils, 'GetUnitsInArea') and ScenarioUtils.GetUnitsInMultiRect then
                rawset(ScenarioUtils, 'GetUnitsInArea', function(rectangles, category, aiBrain, requireBuilt)
                    return ScenarioUtils.GetUnitsInMultiRect(category, rectangles, aiBrain, requireBuilt)
                end)
            end
            if not rawget(ScenarioUtils, 'FindUnitInArea') and ScenarioUtils.FindUnitInMultiRect then
                rawset(ScenarioUtils, 'FindUnitInArea', ScenarioUtils.FindUnitInMultiRect)
            end
            LOG('Campaign: single-player campaign game, co-op pieces filled in')
        end
    end

    local campaignOnCreateArmyBrain = OnCreateArmyBrain
    function OnCreateArmyBrain(index, brain, name, nickname)
        campaignOnCreateArmyBrain(index, brain, name, nickname)
        local info = ScenarioInfo.ArmySetup[name]
        if fillHumanPlayers and info and info.Human then
            ScenarioInfo.HumanPlayers[name] = index
        end
    end
end

-- The launcher's background battle (game option ScfaMenuBattle): AI armies fight behind the launcher; the player
-- watches (/scfa/modules/lua/sim/menubattle.lua).
do
    local battleBeginSession = BeginSession
    function BeginSession()
        battleBeginSession()
        local options = ScenarioInfo.Options or {}
        if options.ScfaMenuBattle == true or options.ScfaMenuBattle == 'true' then
            ForkThread(import('/scfa/modules/lua/sim/menubattle.lua').Run, options)
        end
    end
end
