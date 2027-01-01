# What the check refuses, and rebuilding on another system

What `npm run check` refuses over the structure, and the order in which the kit is rebuilt elsewhere. The
levels stand in [The structure of the design](structure.md).

## What a check refuses

`npm run check` is the whole of it: four gates over the source, then the style sheets, then the generated files made
anew and compared, then the types and linters. [How to change the source](source.md#what-the-check-refuses) names
each gate. Over the structure itself, the check refuses, in one line — the file, the line, the field, what stands
there, and what is allowed:

- a member built of a level above its own: `"components/data-display/player-row" stands there; allowed: built only
  of foundations, primitives, components`;
- a folder whose group `groups.json` does not name in that level, naming the groups it does allow;
- the levels or their built-of list changed in `groups.json`: the order and the lists stand in the check itself, so
  a new level or a wider built-of is a change of the check with its reason, never a quiet edit;
- a passing notice outside Feedback, or a standing state inside it, read from the part's own `where`;
- a style value that is no token, a state of a part its sheet does not draw, a selector that names nothing, or a
  generated map that no longer matches `groups.json`.

Each of these mistakes is planted in the checks and expected to be refused. A refusal is fixed by moving the thing
or widening the rule with its reason — never by an exception for one file.

## Rebuild the kit on another system

Build in the order of the levels, and read only what ours hands over:

1. Make the folders above, empty levels and groups included, so every place stands before its first member.
2. Foundations, from the source: palette tokens, then purpose tokens built on them; each choice with an answer file
   for every token of that choice; icons as paths; the typeface files with their manifest; the words with the room
   each has; the limits every taking keeps.
3. Then primitives, components, widgets, layouts and screens: for each, its JSON first — anatomy, properties,
   states, events, rules, words, and what it is made of — then its own drawing on that platform, taking the values
   the JSON names. The values for every combination of choices stand generated, in `design/generated/web/` for the
   web and in `design/generated/game/design.lua` for the game; read them there instead of copying style sheets.
4. Check the rebuilt kit answer by answer with the same questions: does each thing stand in the level of the first
   yes, in a group that takes it, built only of what its level allows?

Do not copy values, names or words from a website or from another design system, and do not copy our web style
sheets as the look of another platform: the sheet is one drawing of the values, and the game's Lua reads the same
values in its own form. The functions, names and values of the screens come from the room's code on master and from
FAF. Never edit a generated file; change the source and generate.

