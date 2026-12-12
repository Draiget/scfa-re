
-- The single-player campaign (issue #573) on FAF's game data. FAF's OperationVictory only shows the result; the 2007 one
-- also saved it in the profile's campaign table, and that table is what unlocks the next operation
-- (IsOperationSelectable, GetLastCompletedOperation). It is saved again when the result names its campaign, operation
-- and difficulty, which the simInit hook adds in a single-player campaign game. Unlike 2007, a later failure doesn't
-- take back primary or secondary objectives an earlier run completed.
do
    local scfaOperationVictory = OperationVictory

    function OperationVictory(ovTable, skipDialog)
        local campaign = ovTable and ovTable.campaignID
        local opKey = ovTable and ovTable.opKey
        local difficulty = ovTable and tonumber(ovTable.difficulty)
        if campaign and opKey and difficulty and campaignSequence[campaign] then
            local campaignTable = GetCampaignTable()
            campaignTable[campaign] = campaignTable[campaign] or {}
            campaignTable[campaign][opKey] = campaignTable[campaign][opKey] or { {}, {}, {} }
            local result = campaignTable[campaign][opKey][difficulty] or {}
            result.allPrimary = result.allPrimary == true or ovTable.allPrimary == true
            result.allSecondary = result.allSecondary == true or ovTable.allSecondary == true
            campaignTable[campaign][opKey][difficulty] = result
            SetCampaignTable(campaignTable)
            LOG('Campaign: ' .. campaign .. ' ' .. opKey .. ' difficulty ' .. difficulty .. ' saved, all primary ' ..
                tostring(result.allPrimary))
        end
        return scfaOperationVictory(ovTable, skipDialog)
    end
end
