# The source of the design

Every value and every word of the game's screens before a match stands once, as plain data in
[`design/source/`](../../../design/source/README.md), which knows no platform. The browser's style sheets and the game's
Lua file are made from it into `design/generated/`.
This page says how to change it, and what a refusal of `npm run check` means. [The structure of the
design](structure.md) says what stands in which level and group, and in which order another system rebuilds it.

```text
source.json            which files belong together, and what a player or a device chooses
groups.json            the levels of the structure and the group of each of them
foundations/tokens/    palette/ raw values, one file a family; purpose/ values by what they are for
foundations/themes/    values that change with a choice: themes/<choice>/<answer>.json
foundations/icons/     the signs, each drawn once as paths, in the colour of whoever shows it
foundations/typeface/  the whole font files, and files.json: their origin, licence and roles
foundations/words/     the words, with their place and the most letters that fit there
foundations/limits/    what a number may be, which values rise, and how well writing can be read
<level>/<group>/<part>/  what a part is (anatomy, properties, states, events) and, where it has own values, tokens.json beside it
screens/<section>/     the pages, in the section of the screen tree they stand in
schema/                the form of each of these files
planned.json           values that wait for their part
```

How a part looks stands in none of them. It is CSS, written by hand: `design/web/<level>/<group>/<part>/<part>.module.css`.

## Change something

Run everything in `design/`, once after `npm ci --ignore-scripts`.

| To do | Change | Then |
| ----- | ------ | ---- |
| A colour, a size, a time | its token in `foundations/tokens/`, or the answer that changes it in `foundations/themes/<choice>/` | `npm run generate`, `npm run check` |
| How a part looks | its `.module.css`; a value of its own goes into `tokens.json` beside the part | `npm test` |
| A word | `foundations/words/` | `npm run generate` |
| A sign | `foundations/icons/`; a file with the name of a choice has a sign for each of its answers | `npm run generate` |
| A letter or a weight of the typeface | its whole files, as "The typeface" below says; a weight also has its token in `foundations/typeface/type.json` | `npm test` |
| A new part | `<level>/<group>/<part>/<part>.json`, its `.tsx` and `.module.css` in `web/`, and how it is shown: `web/catalogue/samples/<level>/<group>/<part>.tsx`. What is pressed stands on `primitives/interaction/pressable` and has its states. Words that it says itself stand in its `words`. A `.test.tsx` only for rules of its own | `npm test` |
| The first part of a group, or of a level that has none yet, such as Layouts | the group first, in `groups.json`, with what its members have in common, when to add one there and what belongs to a neighbour instead; its map is made anew by `npm run generate`. Then the part as above, in that group | `npm test` |
| A new screen | a page file `screens/<section>/<page>.json`, reached `from` the page before it, with its modes, its parts and its words; a screen drawn whole also has its scene part below `screens/scenes/<name>/` and its sample below `web/catalogue/samples/screens/` | `npm test` |
| A new answer of a choice | its file in `foundations/themes/<choice>/<answer>.json`, named in `source.json` under that choice; every token of the choice takes a value there, and a sign of the choice takes one too | `npm test` |
| A new choice | its answers and files as above, the choice in `source.json` in the order of `resolutionOrder`, and its showing in `previews.json`; the CSS and the Lua then give its answers in every combination | `npm test` |
| A new language | not supported yet: a text file holds `english` alone, and the schema refuses a second language. It takes a field per language in `schema/texts.schema.json`, a reader that falls back to `english`, and the words themselves | `npm test` |
| A new platform | not supported yet: the source knows no platform, and only two drawings stand: the web's style sheets and the game's one Lua file. It takes a new generator beside them, which reads the same source and writes that platform's form | `npm test` |
| See it | nothing | `npm start` opens the catalogue on this computer alone |

A token's name is the same in the source, in CSS (`--button-height`), in TypeScript and in Lua (`"button-height"`), so one
search finds every use.

A token takes its value from a more general one: a part's token from the ones by what they are for and from its own, never
straight from the palette; a meaning (`text-main`) from the palette (`base-frost`), and the palette from nothing.

## The typeface

Exo 2 lies whole in [`design/source/foundations/typeface/`](../../../design/source/foundations/typeface/OFL.txt):
`Exo2-SemiBold.ttf`, `Exo2-SemiBoldItalic.ttf`, `Exo2-Bold.ttf` and `OFL.txt`, beside `files.json` with the family,
version, origin, licence and the role of each file. The files are taken as they are from the
`exo2` archive that the dependency cache pins; nothing cuts them down, so a player's name in Cyrillic, Polish or German
letters is drawn by this face and not by another. The generator writes one `@font-face` for each file that `files.json`
gives a weight, naming the TTF file. The check reads each file's cmap table
for every letter of the source's own words and of one fixed line of Cyrillic, Polish and German letters; a browser test
loads each face and looks for every letter that the texts need. Whether each file is byte for byte the one of the
`exo2` release, in `dependencies/exo2`, the launch tests refuse (`tests/launch/TypefaceRules.cpp`).

The game does not take these files from here yet, and that change is not approved: `cmake/ScfaUiFonts.cmake` today lists
the same names by hand and `cmake/ScfaUiArchive.cmake` copies them from the dependency cache. When it is approved, those
two files change so that the archive takes the manifest's own files from `design/source/foundations/typeface/` — the list
in `ScfaUiFonts.cmake` becomes the names `files.json` gives, read there, and the copy in `ScfaUiArchive.cmake` takes them
from this folder instead of the cache — and a check compares what was packed with `files.json`. Until then a new face here
passes every design check while the game keeps shipping the cached one.

## What the check refuses

A file goes through four gates. The first that refuses something ends the check, as the next one builds on it. Each finding is
one line: the file, the line, the field, what stands there and what is allowed. Nothing is replaced by a default or passed over.

| Gate | Refuses |
| ---- | ------- |
| Text | what is no JSON, and a key that stands twice |
| Form | a field that the schema does not know, one that is missing, a number as text, a missing or wrong unit |
| Range | a number outside its limits or off its step, a number without a limit, a file that `source.json` does not name |
| Sense | a name that leads nowhere, to another kind or in a circle; a scale that falls; words that are too long; writing that can hardly be read on its ground; two players' colours that look alike |

Beside the gates, a file whose form no check reads is refused, and so is a page with a look of its own.

After the gates come the style sheets: a value that is no token, an answer or a state of a part that its sheet does not draw, a
selector that names none, a token that nothing takes, and a change that repeats without an end and is either more than opacity,
a transform or a shadow, or goes on for a player who asked for less motion (`design/checks/styles/repeating.ts`).
Only when nothing is refused are the generated files made anew and compared. Then come the types, Oxlint and Biome, with every
group of their rules on: `npm run check` is the whole of it. A rule that cannot hold is off in
`design/checks/settings/oxlint.jsonc` or `design/biome.jsonc`, with its reason; no comment switches one off in a file.

`checks/source/gates.test.ts` plants each of these mistakes and expects its refusal. `checks/source/single-changes.test.ts`
changes the source at places picked by chance: a wrong kind of value passes nowhere, and what passes is seen in a generated file.
