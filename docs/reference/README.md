# Reference

Lists made from the engine's source, so they say what the code has today. Each list has a data file under [data/](data/) for programs and agents, and pages for people made from that file. Don't edit the pages: change the source, then run the tool named below.

## Lua functions

The functions the engine gives to the game's Lua: mods, FAF's game code and the interface call them.

| Page | What it lists |
|---|---|
| [Functions this engine adds](lua-added.md) | the functions the original game and FAF's patches don't have, with the release each first shipped in |
| [Simulation](lua-sim.md) | every function of the simulation state: units, armies, AI |
| [Interface](lua-interface.md) | every function of the interface state: screen, launcher, lobby, replays |
| [Both](lua-both.md) | the functions both states have |
| [Start-up](lua-startup.md) | the functions of the script that mounts the game's files |

- Data: [data/lua-api.json](data/lua-api.json) holds every function with its state, class, help text, origin (`game` or `scfa-re`), the release it is in since, and the source file that registers it. [data/lua-original.json](data/lua-original.json) is the list of functions the game had before this engine; a function that is not on it counts as added.
- Every function this engine added, and every one of the game's that it changed, has its own section under [lua/](lua/), one page for each family: the call with its types, what it does, each argument and return value, and an example. The names in the tables lead there. What the source's help line doesn't say (types, what an argument means, examples, what changed) is kept by hand in [data/lua-notes.json](data/lua-notes.json); `python tools/docs/lua_api.py check` lists the added functions that still lack types or descriptions.
- Tool: `python tools/docs/lua_api.py render` reads the registrations in `src/` and writes the data file and the pages. `python tools/docs/lua_api.py release <tag>` does the same when a release is made and marks every function no release had yet as new in `<tag>`. A release's [changelog](../changelog/README.md) lists its new functions from the same data.
- The text beside a function is the engine's own help line, the one the console command `LUADOC` prints. Under it are the function's arguments and what it returns, with types where they are known. For the game's functions these come from FAF's annotated engine Lua, kept in [data/lua-signatures.json](data/lua-signatures.json) (`python tools/docs/lua_api.py signatures --engine <checkout of FAForever/fa>` refreshes it). For the functions this engine adds they come from the call the help line starts with: write a new function's help as `bool, string Name(id: number, [text: string]) - what it does` and the page shows the names, types and optional arguments.

## Graphics features

- [Graphics features](graphics.md): every row this engine adds to Options > Video, by the group the options screen lists it in: what it does, its choices and default, the console variable behind it, the renderers that have it, and what each Graphics preset sets it to.
- Data: [data/graphics.json](data/graphics.json).
- Tool: `python tools/docs/graphics.py render` reads the render feature registry in `src/`, the option blocks and groups in `data/scfa/lua/options/`, the rows' help and the presets' table, and writes the data file and the page. `python tools/docs/graphics.py check` lists rows it could not describe.

## Switches

The engine's settings that have no row in the Options window, or that an option sets for you: console variables, start-up flags, environment variables and build options.

- [Switches by area](switches.md): the rows of [SWITCHES.md](../SWITCHES.md) grouped by area (graphics by feature: water, shadows, light, sky, terrain and so on), one sentence each, with the default and how to set it. SWITCHES.md stays the place where a switch is written down and explained in full.
- Data: [data/switches.json](data/switches.json) holds every row whole.
- Tool: `python tools/docs/switches.py render` after changing SWITCHES.md; `python tools/docs/switches.py check` compares the rows with the console variables the source declares.
