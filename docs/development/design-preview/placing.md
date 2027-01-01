# Placing a thing, and adding a part

Where hard cases stand, and the steps that add a new part in the right level and group. The levels stand in
[The structure of the design](structure.md).

## Hard cases

- **Tabs** stand in Components, Navigation, not in Selection and not in Primitives. A tab does more than take a
  press: it tells which page is shown and asks for another, and the one that placed it shows that page. Choosing a
  value inside a page would be Selection; changing the page is Navigation. Its press is the primitive `pressable`;
  the meaning is the component's. Tabs are never used to hide what fits beside each other.
- **A toast** stands in Components, Feedback, not in Status and not in Widgets, Dialogs. It tells something that
  just happened, for a short time, above the page. The check proves the word: a component whose `where` says "short
  time" must stand in Feedback, and one in Feedback must say it. A standing state — a chip, a count — stays visible
  and is Status. A toast is one notice with, where there is one, a button that takes the change back; it holds no
  question of its own, so it is no dialog.
- **The line of a player** (`player-row`) stands in Components, Data display: it shows one thing completely, one
  place with who has it. Its cells are pressed each for itself — made of a button, a tick, signs and the rest — but
  the line is one fact, so it is no widget. Its columns are not its own: captions and every line share the tracks
  of the primitive `player-columns`, so no line moves when a cell is empty or holds more than its room.
- **The list of players** (`player-list`) stands in Widgets, Lists. It gathers such lines under a head and captions
  that are its own, keeps states of its own (who only looks on, a measuring of sim speed), and is of use alone
  beside the map. One line would be Data display; the whole section, with its own content, is a widget. It is no
  Layout, because a layout holds no content.

## Add a part, step by step

1. Answer the questions of the levels from the top; the first yes decides the level.
2. In that level, take the group whose "when to add one" says yes and whose "instead" does not claim the thing. If
   none does, add the group first: a row in `groups.json` with what its members share, when to add one there, and
   what belongs to a neighbour instead. Run `npm run generate` in `design/`; the maps are made anew.
3. Make the folder `<level>/<group>/<name>/` under `design/source/`, with `<name>.json`: what it is, where it
   stands, its anatomy, properties, states, events and rules, the words it says, and what it is made of — no level
   above the one the table allows. A value of its own goes in `tokens.json` beside it, taken from the tokens by what
   they are for, never straight from the palette.
4. Draw it by hand in `design/web/<level>/<group>/<name>/`: its `.tsx` and one `.module.css`. The sheet takes token
   values alone; states are selectors, kinds and sizes are data attributes. Show it in the catalogue sample
   `design/web/catalogue/samples/<level>/<group>/<name>.tsx`. A test stands beside it only for a rule of its own;
   what is pressed stands on `primitives/interaction/pressable` with its states.
5. Run `npm run generate`, then `npm run check` in `design/`, and fix what the check refuses. Nothing is passed.

A screen is added the same way, in its place: a page file under `screens/<section>/`, reached `from` the page before
it, with its modes, its parts and its words; a screen drawn whole also has its scene under `screens/scenes/<name>/`
and its sample. The first layout does the same in Layouts: its group in `groups.json` first, then the layout itself.

