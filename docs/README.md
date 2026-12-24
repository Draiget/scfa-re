<!-- Made by tools/docs/index.py from docs/index.json: change that file and run `render`, don't edit. -->

# Documentation

The documentation of scfa-re, by subject. Each page is listed once with what it covers and its kind: *guide* (how to use or do something), *reference* (a list to look things up in), *design* (how a part works and why), *report* (measurements taken at a date), *plan* (work that is not finished).

- [Start here](#start-here): What the project is and how to get a build running.
- [What changed and what exists](#what-changed-and-what-exists): Lists made from the source and from each release's data. Agents read the JSON files beside them.
- [Playing](#playing): Features a player meets, and how to use them.
- [Modding](#modding): What a mod or a map can use that the original game doesn't have.
- [Graphics](#graphics): How the renderers and each graphics feature work. The list of features with their settings is reference/graphics.md.
- [Multiplayer network](#multiplayer-network): How players' games connect to each other and to FAF.
- [Game servers](#game-servers): Games where one server runs the simulation, and the services around it.
- [Building and contributing](#building-and-contributing): The commands, the toolchain and the checks a change goes through.
- [Measurements and studies](#measurements-and-studies): Numbers taken at a date, and experiments with their results. A report says what was true when it was measured.
- [For agents and tools](#for-agents-and-tools): the same content as JSON.

## Start here

What the project is and how to get a build running.

| Page | What it covers |
|---|---|
| [scfa-re](../README.md) | What scfa-re is, what it adds to Forged Alliance, how to install and run it. <sub>guide</sub> |
| [From nothing to your first pull request, fast](DEVELOPING.md) | From an empty machine to a first pull request, with the smallest command that proves each step. <sub>guide</sub> |
| [How to build right](BUILDING.md) | Which build command to use, which settings may change and which may not. <sub>guide</sub> |
| [Architecture](ARCHITECTURE.md) | How the engine is put together, in diagrams, with links into the detail pages. <sub>design</sub> |
| [Contributing](../CONTRIBUTING.md) | The project's rules for changes: simulation parity, commit titles, player notes, pull requests. <sub>guide</sub> |

## What changed and what exists

Lists made from the source and from each release's data. Agents read the JSON files beside them.

| Page | What it covers |
|---|---|
| [Changelog](changelog/README.md) | Every release: what is new, changed, faster, fixed and removed, each entry with its commit. <sub>reference</sub> |
| [Reference](reference/README.md) | The index of the generated reference: Lua functions, graphics features, switches. <sub>reference</sub> |
| [Lua functions this engine adds](reference/lua-added.md) | The Lua functions this engine adds for mods and FAF's Lua, with arguments, return values and the release each came in. <sub>reference</sub> |
| [Graphics features](reference/graphics.md) | Every row the engine adds to Options > Video: choices, default, console variable, renderers, and what each preset sets. <sub>reference</sub> |
| [Switches by area](reference/switches.md) | The switches by area, one sentence each. <sub>reference</sub> |
| [Switches](SWITCHES.md) | Every console variable, start-up flag, environment variable and build option the engine adds, explained in full with measurements. <sub>reference</sub> |
| [Each command, with all its arguments](COMMAND-REFERENCE.md) | What `scfa help <command>` prints for every command, and the systems each runs on. <sub>reference</sub> |

## Playing

Features a player meets, and how to use them.

| Page | What it covers |
|---|---|
| [Forged Alliance (scfa-re) on a Mac](MACOS.md) | The Mac app: installing it, what it downloads, building it yourself. <sub>guide</sub> |
| [Display, full screen and graphics card](DISPLAY.md) | Where the window goes, the full-screen modes, and which graphics card draws the game. <sub>guide</sub> |
| [Touch controls](TOUCH_CONTROLS.md) | Playing with fingers on a phone or tablet: the touch schemes and every gesture. <sub>design</sub> |
| [Share to phone](PHONE_SHARE.md) | Sending the game's files from a computer to the Android app over the local network. <sub>guide</sub> |
| [Replay viewer](REPLAY_VIEWER.md) | How the replay timeline moves back and forward through a game. <sub>design</sub> |
| [Multiplayer saves](MULTIPLAYER_SAVES.md) | Saving a multiplayer game together and continuing it later from a lobby. <sub>design</sub> |
| [Lobby connection test](CONNECTION_TEST.md) | The lobby's Lag Test: what it measures and how to read its rows. <sub>guide</sub> |
| [Map editor](MAP_EDITOR.md) | The map editor program: its tools and panels, and the files it reads and writes. <sub>guide</sub> |

## Modding

What a mod or a map can use that the original game doesn't have.

| Page | What it covers |
|---|---|
| [Fonts and text scale for mods](MOD_FONTS.md) | Loading a mod's own font and following the interface's text scale. <sub>guide</sub> |
| [Water bodies: lakes at their own levels](WATER_BODIES.md) | Lakes, pools and rivers at their own water levels, set in a map's scenario file. <sub>guide</sub> |
| [Peer features](PEER_FEATURES.md) | Features that need every player on this engine: which they are, how players learn what the others have, how to add one. <sub>design</sub> |

## Graphics

How the renderers and each graphics feature work. The list of features with their settings is reference/graphics.md.

| Page | What it covers |
|---|---|
| [Renderer backends](RENDERER_BACKENDS.md) | The Direct3D 11, Direct3D 12 and Vulkan renderers: how one is chosen, how effects are translated, the feature registry, image quality. <sub>design</sub> |
| [Dynamic lights](DYNAMIC_LIGHTS.md) | Light from explosions, weapons, beams and fire on the ground, units and water. <sub>design</sub> |
| [Lighting V2: lights without caps, shadows from every light, cost independent of the light count](LIGHTING_V2.md) | The second version of the dynamic lights: no cap on the number of lights, shadows from every light. <sub>design</sub> |
| [Modern lighting](MODERN_LIGHTING.md) | Units and ground lit in linear light with sky light, exposure and a film curve. <sub>design</sub> |
| [Shadow filtering](SHADOW_FILTERING.md) | Softer, filtered shadows, a larger shadow map, and shadows cast by hills. <sub>design</sub> |
| [Ambient occlusion](AMBIENT_OCCLUSION.md) | Darkening where geometry closes in: under units, at the feet of buildings. <sub>design</sub> |
| [Ray tracing (ambient light, bounce light, water reflections)](RAY_TRACING.md) | Ray-traced ambient light, bounce light and water reflections on cards that trace rays. <sub>design</sub> |
| [Water simulation](WATER_SIMULATION.md) | Water that moves: waves, wakes, splashes, foam, and the reflection quality setting. <sub>design</sub> |
| [What the water shows of the scene around it](WATER_REFLECTIONS.md) | What the water shows of the scene: terrain, buildings and trees in the reflection, depth, caustics. <sub>design</sub> |
| [FAF SFD movies](SCFA_SFD_COMPATIBILITY.md) | The engine's own player for the game's SFD movies, built on FFmpeg, and what it doesn't do yet. <sub>design</sub> |

## Multiplayer network

How players' games connect to each other and to FAF.

| Page | What it covers |
|---|---|
| [The game's own network (native mode)](LAUNCHER_NATIVE_NETWORK.md) | The game running every peer link itself, with no ICE adapter beside it. <sub>design</sub> |
| [Net channel](NET_CHANNEL.md) | The transport under server games and links between two of our builds: reliable and unreliable messages over UDP, encryption. <sub>design</sub> |
| [Starting the game from a FAF client (handoff)](LAUNCHER_HANDOFF.md) | How a FAF client hands a match to the game when it starts it. <sub>design</sub> |
| [Starting the game from FAF's Java client (legacy GPGNet launch)](LEGACY_GPGNET.md) | Starting the game from FAF's unchanged Java client over GPGNet, as the original game is started. <sub>design</sub> |
| [GPGNet messages](LAUNCHER_LINK_MESSAGES.md) | Every message between the game and the FAF client, ICE adapter and lobby server, as a JSON Schema per message. <sub>reference</sub> |
| [Running the engine from FAF's client: a staged plan](FAF_CLIENT_INTEGRATION.md) | The stages from today's FAF client to games where the engine runs its own network. <sub>plan</sub> |
| [Desync diagnostics](DESYNC_DIAGNOSTICS.md) | Finding why players' simulations stopped agreeing: the recorder, the reports and the tools that compare them. <sub>guide</sub> |
| [Carried players: a carried player becomes a simulating one](CARRIED_PLAYERS_TAKEOVER.md) | Games where only some players' PCs simulate: how a carried player takes over when a simulating one leaves. <sub>design</sub> |
| [Carried players in a P2P lobby](CARRIED_PLAYERS_LOBBY.md) | Games where only some players' PCs simulate: how a lobby chooses who simulates and how each PC starts its part of the game. <sub>design</sub> |

## Game servers

Games where one server runs the simulation, and the services around it.

| Page | What it covers |
|---|---|
| [Client-server games](CLIENT_SERVER.md) | Server games: where the simulation runs, what a player's game receives, and how it stays smooth. <sub>design</sub> |
| [Running dedicated servers with the dashboard](SERVER_DASHBOARD.md) | Running dedicated servers on a host and driving them from the web dashboard. <sub>guide</sub> |
| [Control service](CONTROL_SERVICE.md) | The web side of the servers: sign-in with a FAF account, roles, tournaments, hosts, lobbies. <sub>design</sub> |
| [Working under a master server](MASTER_LINK.md) | How an operator's control service works under a master server. <sub>design</sub> |
| [Provisioning game hosts](PROVISIONING.md) | Letting a control service make and remove its game hosts' machines at cloud providers. <sub>guide</sub> |
| [Focus gate](FOCUS_GATE.md) | The replay check that a server's simulation gives the same game whichever army it watches. <sub>guide</sub> |

## Building and contributing

The commands, the toolchain and the checks a change goes through.

| Page | What it covers |
|---|---|
| [The launch commands: decisions and reasons](COMMANDS.md) | The launch commands: what was decided about each, why, and what a change needs. <sub>design</sub> |
| [Toolchains](TOOLCHAINS.md) | Where every tool's version is set, for each system. <sub>reference</sub> |
| [PR replay check](PR_REPLAY_CHECK.md) | The replays to play before a pull request that can change the simulation, and how to read the result. <sub>guide</sub> |
| [Retail replay parity](RETAIL_REPLAY_PARITY.md) | How replays are checked bit for bit against the original game, and the latest results. <sub>report</sub> |
| [rules/](rules/) | The project's build and tooling rules, one short page each. <sub>reference</sub> |

## Measurements and studies

Numbers taken at a date, and experiments with their results. A report says what was true when it was measured.

| Page | What it covers |
|---|---|
| [Performance](PERFORMANCE.md) | How fast the engine simulates and draws against the original game, and what each speed-up gave. <sub>report</sub> |
| [Performance audit of the render stack](PERFORMANCE_AUDIT.md) | What each render feature cost on three renderers, November 2026. <sub>report</sub> |
| [Simulation bottlenecks](RESEARCH_PERF_BOTTLENECKS.md) | Where a simulation tick's time goes, and what the speed-up experiments found. <sub>report</sub> |
| [Network: four ways to connect, a model of each, and bench measurements](NETWORK_MEASUREMENTS.md) | The four ways to connect players compared on simulated networks, with a model that predicts each figure. <sub>report</sub> |
| [Four ways to connect: the same games, the same networks](NETWORK_COMPARISON.md) | Whole 4-player games played four ways on the same simulated networks. <sub>report</sub> |
| [Client-server: network measurements](SERVER_NETWORK_MEASUREMENTS.md) | The server design measured on its own: one real internet path and simulated links. <sub>report</sub> |
| [Carried players: lab measurements](CARRIED_PLAYERS_MEASUREMENTS.md) | What a game gains when its slow PC doesn't simulate, measured in the lab. <sub>report</sub> |
| [Virtualized geometry: what was measured, what was kept](VIRTUAL_GEOMETRY.md) | Whether a Nanite-like system would help Forged Alliance: what was measured and what was kept. <sub>report</sub> |

## For agents and tools

The same content as data, so nothing has to be scraped from a page:

- [index.json](index.json): this index, every page with its group, title, kind and one sentence about it.
- [changelog/data/](changelog/data/): one JSON file for each release, every entry with its type, area, commits.
- [reference/data/lua-api.json](reference/data/lua-api.json): every Lua function with its state, class, help, arguments, return values, whether this engine added it and since which release.
- [reference/data/graphics.json](reference/data/graphics.json): every Video option the engine adds with its choices, default, console variable, renderers and preset values.
- [reference/data/switches.json](reference/data/switches.json): every switch with its kind, area, default and full text.

The pages made from data say so in their first line and name the tool that writes them; change the source and run the tool, don't edit the page.
