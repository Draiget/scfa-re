# Interface book

The design of the game's own interface, drawn and working in a browser: its screens from the launcher to the end of a game, the parts they are made of, and the colours, signs and movements under them. It is where a screen is tried before it is built in the engine.

```
node tools/interface-book/serve.js
```

Open the address it prints. There is nothing to install: the book is plain scripts, and [scfa.draiget.dev/storybook](https://scfa.draiget.dev/storybook/) shows the same files as they are on `master`. Its font, Exo 2, comes from Google Fonts, so without a connection words have another width, and the Checks page says so.

## What is in it

| Page | What it shows |
|---|---|
| Library | Each part alone, and it works there: click it, drag its slider, write into its field. Beside it its switches, under it how it looks under the pointer and pressed, each of its choices, all four factions, the screens it is on, and the call that draws it |
| Foundations | The colours of each faction's light, metal and glass, type, signs, and how long each movement takes |
| Screen map | Every screen and window as a tree from the launcher on, to drag, zoom and unfold: what is in the game, what is only drawn, and what the game has that is still to draw here. The eye opens one, and the one under the pointer shows where its buttons lead |
| A screen | The screen on one of 18 displays, as it opens or in another of its states (the room as a guest or an observer, the launcher's pages, sixteen places, a window that is open). It works as in the game, with made-up data: fields take words, searches and filters find, lists sort, sliders move, a unit gets orders and builds, players answer. Its buttons lead on to the next screen. Under it: its parts, where it leads and where one comes from. Zoom from 25 to 300 %, or as large as on a real display of that kind once you have said how many inches your own screen has |
| Checks | Opens every screen and state on the chosen display and measures it: words that are cut, lie over other words, leave the screen or are too small, buttons that are too small or covered, and what lies behind a phone's camera |

The address holds everything that is chosen around a part or screen: its switches or state, faction and display. So a link shows someone else the same. What is done inside a screen afterwards isn't in the address, and is gone when the screen is opened again. When a state is worth a link, give it a line in `design/states.js`.

## Pictures

The game's own pictures and its Zeroes font are not ours to give away, so they are not in this repository. The book draws a simple stand-in for each unit, map and background; the project's logo is the real one. To see the real ones, give the server a folder with them:

```
node tools/interface-book/serve.js --art <folder>
```

A picture's file has the name that the design asks for: `u_uel0401.png` for a unit, `mp_scmp_009.png` for a map, `world.webp` and `world_blur.webp` for the battle behind the windows, `font_Zeroes.ttf` for a font. Nothing is copied from the folder.

## How it is made

| Path | What it is |
|---|---|
| `design/` | The design. Each screen and part is a function that returns SVG; `stage.html` loads them in order |
| `design/kit.js`, `design/metal.js` | What everything is drawn from: glass, light, brackets, buttons, signs, the factions' colours |
| `design/fields.js` | Writing. `typed()` draws a field, and a click on it lays an input of the browser over it |
| `design/input.js`, `design/flow.js` | The pointer and the keys, what each button does, and the way from screen to screen |
| `design/battle.js`, `design/launcher_live.js` | What the battle's panels and the launcher do when they are used |
| `design/parts.js` | The library's list. A new part gets a line here |
| `design/screens-table.js`, `LISTG` in `design/flow.js` | The screens, and the screen map with how far the game has each |
| `design/map.js` | What stands under what on the screen map |
| `design/states.js` | The states that a screen can be opened in |
| `design/links.js` | What leads where and which parts a screen has. `check.js --write` writes it, from pressing the buttons |
| `design/in-game.js` | The game's file for each screen that it has, and the game's pages and windows that aren't drawn here |
| `design/art.js` | The stand-ins for pictures |
| `design/data/` | Units, maps and patch notes that the screens show |
| `book/` | The book around it. It knows the design only through `Stage` in `design/stage.js` |
| `check.js` | Draws every screen and part for every faction without a browser, presses the buttons, writes into the fields, and fails for a button that does nothing, a field that doesn't show its words, a missing value, markup that doesn't close, a script that stops, a state that changes nothing, a screen that isn't on the map, a screen of the game whose file is gone or a faction's colour that isn't the game's |

`stage.html#lobby/aeon` opens one screen alone. Words after the faction set its state, such as `stage.html#lobby/uef/guest` for a player who isn't the host; the comment at the end of each file in `design/` lists its words.

After a change run `node tools/interface-book/check.js --write`, which also brings `design/links.js` up to date, then look at the Checks page.

## What it doesn't show yet

Only the game room and the patch notes have layouts of their own for small displays and for touch. Every other screen is drawn for 1920 x 1080 and scaled, with empty sides on a display of another shape. In the game, panels stand at the edges of any display. The library shows a part at rest, under the pointer and pressed, and not how it looks with the keyboard's focus or switched off. A film is its picture with a clock, a download only counts up, and links to the FAF website open there. The pages and windows marked "to draw" on the screen map are in the game and not in the book. The phone's camera lies over the picture; in the game the interface moves away from it. The game doesn't read its colours and sizes from here: `check.js` only compares the factions' colours with the game's. Players, chat and games in the book are made up; a name that a real player has is there by chance.
