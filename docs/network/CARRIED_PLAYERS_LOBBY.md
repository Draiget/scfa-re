# Carried players in a P2P lobby

A lobby game in which only the fastest PCs simulate (#717): how the lobby chooses who simulates (#722) and how each PC starts its part of the game (#720). The game itself is described in [CARRIED_PLAYERS_TAKEOVER.md](CARRIED_PLAYERS_TAKEOVER.md) and measured in [CARRIED_PLAYERS_MEASUREMENTS.md](../measurements/CARRIED_PLAYERS_MEASUREMENTS.md).

The mode is off by default. The lobby's host turns it on with `net_CarriedPlayers 1`. A lobby with a player on another exe, or one where every PC is fast enough, plays today's P2P game.

## Terms

- A **simulating PC** runs the game's simulation, in lockstep with the other simulating PCs.
- A **carried PC** does not simulate. A simulating PC sends it what its player sees and takes its orders.
- The **simulating program** is a second program a simulating PC's game runs beside itself. On Windows it is `headless_live_x64.exe`, built with the game and copied beside it by `build.ps1`, as `<name>_headless_live.exe` for a build kept under another name. On Linux and macOS it is `headless_live`, which a build with `SCFA_HEADLESS_LIVE` makes. It simulates and serves players; the game window itself only shows the game, on every PC.

## Why a second program

A game window shows one player's army: the simulation's scripts read which army has the focus, effects are left out for armies the focus doesn't see, and unit poses are reduced to what that army needs. A simulation that serves several players' views has no focus army. So a simulating PC runs the simulation in a program of its own, and its game window joins that program the same way a carried PC's window joins it. When the program ends, its player goes on through another simulating PC.

## What the lobby does

1. Every game that can play the mode says so in its lobby announcement (`CarriedPlayers`, [PEER_FEATURES.md](../modding/PEER_FEATURES.md)). Once a link to another player is up, it tells that player its **offer**: its speed, its upload (`net_CarryUploadKbps`), the port its simulating program would serve at (`net_CarryPort`), whether it has the simulating program, and whether its lobby links run through a relay on its own PC. The speed is the game time the PC simulates per real time at the heaviest step of its speed probe (1000 = real time); `net_CarrySimSpeed` sets it by hand, and a PC the probe never ran on counts as fast enough. A game tells its offer again when it changes, for example when its probe ends while it is in the lobby.
2. The host's game makes a **plan** whenever a player comes, goes or changes its offer (`MakeCarryPlan`, `src/moho/net/CarryPlan.h`, over `ChooseCarryPlan`): the PCs fast enough simulate, at least two of them, and each other player goes to the simulating PC with the most upload left. A PC without the simulating program never simulates. When any player's game says that its links run through a relay, the plan is a plain P2P game. The plan holds a random token for each player's seat.
3. The host's game sends the plan to every player. A simulating PC is told every token, because its program lets any of the game's players in; a carried PC is told only its own. The lobby's chat says who simulates and who is carried when that changes.
4. At launch every game holds the same game config and the same plan. A game whose config has observers, or whose human players are not the plan's, plays a plain P2P game; every game comes to that answer from the same data.

The plan message comes before the host's launch on the same link, so a player's game always launches by the plan the host's game launched by.

## What each PC does at launch

A simulating PC's game:

1. writes the match file for its program: the lobby's game config with its keys in a fixed order (`LuaSourceText`), the lobby's seed, the carried players and the tokens;
2. starts the simulating program with that match, to serve at `net_CarryPort`;
3. keeps its lobby links to the other simulating PCs and carries the programs' link offers over them, so the programs link to each other the way the lobby's players were linked; an offer that arrives while this game is still in its lobby is kept for its launch;
4. joins its own program as its player once the program says that it serves.

A carried PC's game joins the simulating PC the plan gave it, at that PC's address as the lobby knows it and the port from the plan. It asks again every second until that PC's program serves.

The simulating program writes the game's replay where the game would have written it: to `/savereplay`'s target when the game was started with one, otherwise as the profile's last game. It is an ordinary lockstep replay. A carried PC's game writes none.

Every game also knows a second simulating PC and goes on with it when its own has been silent for `net_ServerFallbackSeconds`.

A simulating program says that it is ready for the first beat once its own game and the players it carries have loaded, or after 180 seconds. The lockstep game starts when every simulating program is ready, so the first beat waits for every player as a P2P game does.

## When something ends

- A simulating program ends (a crash, or its PC is too slow and the others put it out): its player and the players it carried go on through another simulating PC.
- A simulating PC's game closes or crashes: its program ends with the game's process, and the other simulating PCs go on as when a player quits a P2P game.
- A simulating PC's game window is minimised or stops answering: its program goes on simulating, so the other players notice nothing. A minimised window keeps taking its views and is up to date when it is shown again.
- A carried PC's game closes or stays silent for 30 seconds (`--live-carried-gone-seconds`): its army is ended, as a P2P player's is.

## From the command line

`/simulate <match file>` starts a simulating PC's part without a lobby, for tests: the game starts the simulating program with that match and joins it. See [SWITCHES.md](../reference/SWITCHES.md) for the switches that go with it.

## Limits

- A carried PC reaches its simulating PC directly, by UDP, at the address the lobby has for that player. The mode works on a LAN and between PCs that reach each other directly; reaching a simulating PC through the lobby's own links is not built. A relay on the player's own PC (FAF's ICE adapter) gives the other players an address at `127.x`, and the engine's own links give each a made-up one. A game that sees either says so in its offer, and the lobby plays a plain P2P game. The chat says that a player's game is linked through a relay. A lobby whose players are all on one PC at `127.0.0.1` counts as relayed too. A relay on another machine is not recognised: there a carried PC asks its simulating PC for five minutes and then leaves the game.
- Observers: a game with observers plays as plain P2P.
- A carried player can't take over a seat (#725) in a game started from a lobby yet: the lobby hands out no seat keys.
- The release packages don't hold the simulating program yet: a PC with such an install is carried, never simulating. The same goes for Linux and macOS, where no build preset makes the program and a macOS app has no place for it.
- A game that the launcher records as a stream (`/savereplay gpgnet://...`) has not been played in this mode: the simulating program is given the stream's address, and nothing has checked that the launcher takes it.
