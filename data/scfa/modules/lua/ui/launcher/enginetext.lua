-- Added in our engine implementation: the sentences the engine itself hands to the interface in English (the save vote
-- and saves: src/moho/net/SessionSave.cpp, src/server/ServerSaveVote.h; who simulates: src/moho/net/CarryChoice.cpp and
-- CarryPlan.cpp; why a lobby's game doesn't start or a player is out of it: src/moho/net/MatchLobby.cpp,
-- MatchLobbyCarry.cpp, LaunchInfoBuilder.cpp, src/moho/app/SimulateStart.cpp, ServerRoomUi.cpp; a match of the launcher
-- and its sign-in: src/moho/app/OnlineLauncher.cpp, src/online/FafAuth.cpp), in the player's language. What the system
-- or a server gives as a further reason stays as it is. They are given to Say where they show; logs and other players' games keep the English.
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
    Mark("a game with observers has no carried players yet"),
    Mark("its players are not the ones the host's choice was made for"),
    -- why a game with carried players doesn't start
    Mark("This game was told no seat for its player in a game with carried players."),
    Mark("This game has no address for the PC that simulates for it."),
    Mark("simulates too"),
    Mark("is carried"),
    Mark("simulates for it"),
    Mark("simulates for it next"),
    Mark("the lobby's links can't carry this game"),
    Mark("this PC's end of the lobby's links didn't open for its simulating program"),
    Mark("this build can't play a game with carried players"),
    -- why a lobby's game doesn't start, or a player is out of it
    Mark("The game configuration couldn't be sent to the server."),
    Mark("This game uses experimental flow-field pathing (path_FlowField 1); you play without it."),
    Mark("You play with experimental flow-field pathing (path_FlowField 1); this game doesn't use it."),
    Mark("This game uses experimental flow-field pathing; your game doesn't have it."),
    Mark("Flow-field pathing needs the lobby's announcements (net_LobbyPeerFeatures 1) to check the players."),
    -- a match the launcher starts
    Mark("Preparing the game"),
    Mark("Connecting to the game server"),
    Mark("In the game"),
    Mark("On the game server: waiting for its lobby"),
    Mark("Downloading Java for FAF's map generator (once)"),
    Mark("no reason given"),
    Mark("The connection to the game server was lost."),
    -- a live replay
    Mark("Another live replay is still connecting or closing. Try again in a moment."),
    Mark("Sign in to FAF to watch live replays."),
    Mark("Leave the current game before watching a replay."),
    Mark("The five-minute spectator delay is still running."),
    Mark("This game is no longer available to watch live."),
    Mark("The live replay timed out. Try again or check the vault."),
    -- the sign-in
    Mark("Logging in to FAF..."),
    Mark("Logged in to FAF"),
    Mark("Asking FAF for a login code..."),
    Mark("The login was declined on FAF's page"),
    Mark("Sign-in cancelled"),
    Mark("The sign-in code ran out before it was approved; sign in again"),
    Mark("Logged out of FAF"),
    -- a missing map, and the room of a game on a server
    Mark("The game names no map."),
    Mark("The map does not support this number of players."),
    Mark("No valid game configurations found."),
    Mark("The game server is starting the match."),
} do
    known[text] = true
end

-- The lobby's options as the engine writes them, by their names in the option list.
local options = {
    ['Instant assist'] = Mark('Instant Assist'),
    ['Player handicap'] = Mark('Player Handicap'),
    ['Build from range'] = Mark('Build From Range'),
}

--- "A by B, C by B": each carried player with the one who carries them.
local function Carried(list)
    return (string.gsub(list, '([^,]+) by ([^,]+)', function(player, host)
        local _, _, space, name = string.find(player, '^(%s*)(.*)$')
        return space .. Lang.T('%s by %s', name, host)
    end))
end

-- The sentences with names or further reasons in them, which are looked up in turn; the first that fits.
local patterns = {
    -- what a download adds to its step
    { "^(.+); waiting: (.+)$", Mark("%s; waiting: %s") },
    { "^(.+): (%d+) %% %((.+) of (.+)%)$", Mark("%s: %s %% (%s of %s)") },
    { '^(.+) asks to save the game%.$', Mark('%s asks to save the game.') },
    { '^(.+) asks to save the game and rehost it without the players who dropped out%.$',
        Mark('%s asks to save the game and rehost it without the players who dropped out.') },
    { '^(.+) said no%.$', Mark('%s said no.') },
    { '^No save: (.+)$', Mark('No save: %s') },
    { '^The save failed: (.+)$', Mark('The save failed: %s') },
    { '^The save was written by another build %((.*)%)%.$', Mark('The save was written by another build (%s).') },
    { "^it can't be put in the save folder: (.+)$", Mark("it can't be put in the save folder: %s") },
    { '^the copy is damaged %((.+)%)$', Mark('the copy is damaged (%s)') },
    { '^Every PC simulates this game: (.+)%.$', Mark('Every PC simulates this game: %s.') },
    { "^Simulating: (.+)%. Carried: (.+)%. The PCs reach each other over the lobby's links%.$",
        Mark("Simulating: %s. Carried: %s. The PCs reach each other over the lobby's links."), Carried },
    { '^Simulating: (.+)%. Carried: (.+)%.$', Mark('Simulating: %s. Carried: %s.'), Carried },
    { '^This game has no link to (.+), which (.+)%.$', Mark('This game has no link to %s, which %s.') },
    { "^The game with carried players can't start here: (.+)$",
        Mark("The game with carried players can't start here: %s") },
    { "^this PC's end of the lobby's links didn't open: (.+)$",
        Mark("this PC's end of the lobby's links didn't open: %s") },
    { "^the simulating program didn't start: (.+)$", Mark("the simulating program didn't start: %s") },
    { '^unwritable: (.+)$', Mark('unwritable: %s') },
    { "^(.+) doesn't play with experimental flow%-field pathing, which this game uses%.$",
        Mark("%s doesn't play with experimental flow-field pathing, which this game uses.") },
    { "^(.+) plays with experimental flow%-field pathing, which this game doesn't use%.$",
        Mark("%s plays with experimental flow-field pathing, which this game doesn't use.") },
    { "^This game uses experimental flow%-field pathing; these players don't have it on: (.+)$",
        Mark("This game uses experimental flow-field pathing; these players don't have it on: %s") },
    { "^These players have experimental flow%-field pathing on, which this game doesn't use: (.+)$",
        Mark("These players have experimental flow-field pathing on, which this game doesn't use: %s") },
    { "^(.+) needs the lobby's announcements %(net_LobbyPeerFeatures 1%) to check the players%.$",
        Mark("%s needs the lobby's announcements (net_LobbyPeerFeatures 1) to check the players.") },
    { "^(.+) is on, and these players' games don't have it %(turn it off to play with them%): (.+)$",
        Mark("%s is on, and these players' games don't have it (turn it off to play with them): %s") },
    -- a match the launcher starts
    { "^Getting the map (.+)$", Mark("Getting the map %s") },
    { "^Downloading the map (.+)$", Mark("Downloading the map %s") },
    { "^Making the generated map (.+) with FAF's map generator %(up to a few minutes%)$",
        Mark("Making the generated map %s with FAF's map generator (up to a few minutes)") },
    { "^Downloading FAF's map generator for (.+)$", Mark("Downloading FAF's map generator for %s") },
    { "^The map (.+) was not made: (.+)%.$", Mark("The map %s was not made: %s.") },
    { "^The map (.+) was not downloaded: (.+)%.$", Mark("The map %s was not downloaded: %s.") },
    { "^The game couldn't start: (.+)$", Mark("The game couldn't start: %s") },
    { "^This game uses FAF's (.+) files%. Start the game with /init (.+) to join it%.$",
        Mark("This game uses FAF's %s files. Start the game with /init %s to join it.") },
    { "^the game server didn't start: (.+) %(its log: (.+)%)$",
        Mark("the game server didn't start: %s (its log: %s)") },
    { "^the game server didn't open its lobby in 2 minutes %(its log: (.+)%)$",
        Mark("the game server didn't open its lobby in 2 minutes (its log: %s)") },
    { "^Live playback needs the matching (.+) game files%.$", Mark("Live playback needs the matching %s game files.") },
    -- the sign-in
    { "^FAF's login stopped: (.+)$", Mark("FAF's login stopped: %s") },
    { "^FAF's login answered (.+)$", Mark("FAF's login answered %s") },
    { "^FAF's login didn't renew the sign%-in %(answer (.+)%); try again later$",
        Mark("FAF's login didn't renew the sign-in (answer %s); try again later") },
    { "^FAF's login refused the kept login %((.+)%); log in again$",
        Mark("FAF's login refused the kept login (%s); log in again") },
    -- a missing map, and the room of a game on a server
    { "^The map (.+) isn't on this computer, or can't be read%.$",
        Mark("The map %s isn't on this computer, or can't be read.") },
    { "^The game can't start here: (.+)$", Mark("The game can't start here: %s") },
    { "^The game server won't start this: (.+)%.$", Mark("The game server won't start this: %s.") },
    { "^The game server can't play this map: (.+)%.$", Mark("The game server can't play this map: %s.") },
    -- why the simulating program doesn't start
    { "^there is no folder for temporary files: (.+)$", Mark("there is no folder for temporary files: %s") },
    { "^can't use (.+): (.+)$", Mark("can't use %s: %s") },
    { "^can't make (.+): (.+)$", Mark("can't make %s: %s") },
    { "^no match file at (.+)$", Mark("no match file at %s") },
    { "^no simulating program at (.+)$", Mark("no simulating program at %s") },
}
Mark('%s by %s')

--- The engine's `text` in the player's language; a text it doesn't know (a system error) stays as it is.
function Say(text)
    if type(text) ~= 'string' then
        return text
    end
    if known[text] or options[text] then
        return Lang.T(options[text] or text)
    end
    for _, pattern in patterns do
        local parts = { string.find(text, pattern[1]) }
        if parts[1] then
            table.remove(parts, 1)
            table.remove(parts, 1)
            for i, part in parts do
                parts[i] = i == 2 and pattern[3] and pattern[3](part) or Say(part)
            end
            return Lang.T(pattern[2], unpack(parts))
        end
    end
    return text
end
