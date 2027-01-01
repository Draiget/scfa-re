# Decisions of the design

What was decided for `design/`, why, what else was weighed, and what keeps it so.

## One source, read by the web and by the game

The browser and the game show the same screens. Two lists of values would part without anybody noticing. So the values are data
that belongs to neither, and both files are generated in `design/generated/`: the web's in `generated/web/`, the game's\nLua in `generated/game/design.lua`. The game
does not load its file yet; `tests/lua/LuaDesignTests.cpp` reads it with the game's own Lua and compares every value.

*Kept by:* `npm run check`, which makes the files anew and compares them.

## The source is JSON with a schema and gates of our own

Seven mistakes were planted in the same data in three forms.

| Form | What it let pass | Cost |
| ---- | ---------------- | ---- |
| JSON with JSON Schema alone | a key that stands twice, a scale that falls | none, editors know it |
| CUE | a missing unit | a program of 24 MB for each system |
| Pkl | a missing unit | a program of 88 MB for each system, before its first stable version |

JSON won, as the design tokens' format is JSON already, and the two mistakes are found by our gates. Ajv judges the form, Momoa
gives the lines, Terrazzo writes the tokens' style sheet. Should the last gate grow too big, CUE is the first to look at: it
checks the same JSON.

*Kept by:* the planted mistakes in `checks/source/gates.test.ts`.

## How a part looks is CSS, written by hand

Each part has one `.module.css`. Its values are tokens, `var(--token)`; states are selectors, kinds and sizes are data
attributes. There are no styles in TypeScript, no style objects and no `style` attribute. Data that is known only when the page
runs reaches CSS without them: the sizes of the picked screen are generated rules that a data attribute picks, and a length that
the viewer measures, such as the size and the place of a picture on its canvas, is the width and height of an empty `svg`.
Weighed was a part's look as data, from which its style sheet was generated: that is a language of our own beside one that everybody knows.

What differs by kind, size or state of one part is a token of that part, in `tokens.json` beside the part under
`<level>/<group>/<part>/`, so that the game's Lua reads the same
value. What is the same for all parts, such as the typeface or the ring of the focus, comes from the shared tokens.

*Kept by:* `checks/styles/` for values and selectors, `checks/settings/oxlint.jsonc` for styles in TypeScript.

## Preact

It is many times smaller than React with its DOM, and
the parts need nothing that only React has. The game takes neither of them.

## A file has one topic, and a limit of characters

Who reads a file by pages overlooks what lies on a later page. So a file has one topic, which its first sentence says,
and each folder has a map made from these sentences. A file that grows too long has two topics and is cut there, never into a
"part 1" and "part 2".

The limit stands in `checks/settings/file-size.json` and counts Unicode characters, the end of a line as one. Lines are not
limited, and no linter may limit them: a line may have three characters or a hundred, so their number says nothing about what is
read. Tokens are not counted, as each model cuts them its own way.

A higher limit makes a map longer and hides more on later pages. It is changed with a measurement that shows the new length being
read whole, by the maintainer's decision, and never to let one file through.

*Kept by:* `checks/files/`, with a planted mistake for each rule.
