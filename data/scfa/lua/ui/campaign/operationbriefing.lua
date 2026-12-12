
-- The single-player campaign (issue #573) on FAF's game data, whose briefing can't start an operation:
-- * CreateUI makes the Launch button and disables it, and nothing enables it again (FAF plays its campaign through the
--   co-op lobby). The 2007 briefing leaves it enabled, so it is enabled again here once the briefing is built.
-- * /lua/ui/campaign/selectcampaign.lua opens operation 1 after the first-time timeline movie as
--   CreateUI('X1CA_001', operationData), the old call shape; FAF's CreateUI takes (parent, scenarioPath) and stopped
--   there with a gsub error. That call is turned into the one the operation list makes, CreateUI(nil, opMap).
do
    local scfaBriefingCreateUI = CreateUI

    function CreateUI(parent, scenarioPath)
        if type(parent) == 'string' and type(scenarioPath) == 'table' and scenarioPath.opMap then
            parent, scenarioPath = nil, scenarioPath.opMap
        end

        local createButtonStd = UIUtil.CreateButtonStd
        local launchButton = nil
        UIUtil.CreateButtonStd = function(buttonParent, filename, label, ...)
            local button = createButtonStd(buttonParent, filename, label, unpack(arg))
            if label == '<LOC opbrief_0003>Launch' then
                launchButton = button
            end
            return button
        end
        local ok, err = pcall(scfaBriefingCreateUI, parent, scenarioPath)
        UIUtil.CreateButtonStd = createButtonStd
        if not ok then
            error(err, 0)
        end

        if launchButton then
            launchButton:Enable()
        end
    end
end
