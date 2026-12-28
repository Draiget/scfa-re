-- Added in our engine implementation: the sentences the engine itself hands to the interface in English (the save vote
-- and saves: src/moho/net/SessionSave.cpp, src/server/ServerSaveVote.h; who simulates: src/moho/net/CarryChoice.cpp),
-- in the player's language. They are given to Say where they show; logs and other players' games keep the English.
-- LuaLauncherLangTests checks this list against the engine's source, both ways.

local Lang = import('/scfa/modules/lua/ui/launcher/lang.lua')
local Mark = Lang.Mark

local known = {}
for _, text in {
    -- the save vote
    Mark("Waiting for every player to agree..."),
    Mark("Waiting for every player to agree to save and rehost..."),
    Mark("Saving the game..."),
    Mark("Everyone agreed. Saving the game..."),
    Mark("Game saved."),
    Mark("Game saved. To go on, the host opens a new lobby and picks it with Load save; the seats of the players who dropped out are open to anyone."),
    Mark("Game saved on the server. To go on later, the host starts a new game from this save."),
    Mark("A player said no."),
    Mark("Not every player answered in time."),
    Mark("A player left during the vote."),
    Mark("The player who asked left."),
    Mark("The save couldn't be started."),
    Mark("The player who asked went on without everyone's yes, so this game didn't."),
    Mark("The game left the dropped players before the save could be taken."),
    Mark("This game can't write its launch settings."),
    Mark("This game can't save its sim."),
    Mark("No save: the server didn't answer. It may not save games."),
    -- why no vote starts
    Mark("Multiplayer saves are off in this game."),
    Mark("Every player's game has to support multiplayer saves."),
    Mark("No multiplayer game is running."),
    Mark("A save vote is already running."),
    Mark("Wait a little before asking again."),
    Mark("Wait a minute before asking again."),
    Mark("Only a player still in the game can ask for a save."),
    Mark("Too many players."),
    Mark("Nobody has dropped out of the game."),
    Mark("The game hasn't started."),
    Mark("The server can't be reached."),
    Mark("A game on a server keeps the seats of players who dropped out; save it with a normal vote."),
    -- why a save can't be used
    Mark("The save can't be opened."),
    Mark("This isn't a multiplayer save."),
    Mark("The save is cut short."),
    Mark("The save's header is damaged."),
    Mark("The save's launch settings are damaged."),
    Mark("The save's launch settings can't be read."),
    Mark("The saved game is damaged."),
    Mark("The saved game can't be unpacked."),
    Mark("The save's replay is cut short."),
    Mark("The save's replay is damaged."),
    -- the host's copy of a save
    Mark("There is no lobby to fetch it through."),
    Mark("the host sent something that isn't a multiplayer save"),
    Mark("the host sent another save"),
    Mark("it can't be written to the save folder"),
    Mark("the host hasn't got it either"),
    Mark("the host sent a file of another size"),
    Mark("a piece of the file came out of order"),
    Mark("the lobby closed"),
    -- why every PC simulates although the lobby has Carried Players on
    Mark("the host turned carried players off"),
    Mark("a player's game can't play with carried players"),
    Mark("too few players for carried players"),
    Mark("every PC is fast enough"),
    Mark("the fast PCs' upload can't carry the others"),
    Mark("too few PCs can simulate"),
    Mark("a player's game is linked through a relay"),
} do
    known[text] = true
end

-- The sentences with a name or a further reason in them, which is looked up in turn.
local patterns = {
    { '^(.+) asks to save the game%.$', Mark('%s asks to save the game.') },
    { '^(.+) asks to save the game and rehost it without the players who dropped out%.$',
        Mark('%s asks to save the game and rehost it without the players who dropped out.') },
    { '^(.+) said no%.$', Mark('%s said no.') },
    { '^No save: (.+)$', Mark('No save: %s') },
    { '^The save failed: (.+)$', Mark('The save failed: %s') },
    { '^The save was written by another build %((.*)%)%.$', Mark('The save was written by another build (%s).') },
    { "^it can't be put in the save folder: (.+)$", Mark("it can't be put in the save folder: %s") },
    { '^the copy is damaged %((.+)%)$', Mark('the copy is damaged (%s)') },
}

--- The engine's `text` in the player's language; a text it doesn't know (a system error) stays as it is.
function Say(text)
    if type(text) ~= 'string' then
        return text
    end
    if known[text] then
        return Lang.T(text)
    end
    for _, pattern in patterns do
        local _, _, part = string.find(text, pattern[1])
        if part then
            return Lang.T(pattern[2], Say(part))
        end
    end
    return text
end
