# The structure of the design

The screens are built in six levels. A thing goes to the first level whose question, answered from the top, says yes.
Everything on the page lives once, in [`groups.json`](../../../design/source/groups.json): the levels, their questions, what
each is built of, and each group with what its members share, when to add one there, and what belongs to a neighbour
instead. The `README.md` in each level folder of `design/source/` is made from that file by `npm run generate`; it lists
the members of the level. Change `groups.json`, never a generated map, and repeat no list here. [How to change the
source](source.md) says how values change; this page says what stands where, and why.

```mermaid
flowchart LR
  F[Foundations] --> P[Primitives]
  P --> C[Components]
  C --> W[Widgets]
  W --> L[Layouts]
  L --> S[Screens]
  C -. also of components .-> C
```

A level is built only of the levels before it, and the check refuses the rest. Components may also be built of
components: a larger element is made of smaller ones that do one job. No other level holds itself: a widget never
holds a widget, and a screen never holds a screen.

## The six levels

| Level | The question that decides | Built only of |
| ----- | ------------------------- | ------------- |
| [Foundations](../../../design/source/foundations/README.md) | Is it a value, drawing nothing? | nothing below it |
| [Primitives](../../../design/source/primitives/README.md) | Draws or answers a press, yet alone tells nothing and does no job? | Foundations |
| [Components](../../../design/source/components/README.md) | Does one job or tell one fact, inside something larger? | Foundations, Primitives, Components |
| [Widgets](../../../design/source/widgets/README.md) | A whole section, of use alone, with own states? | Foundations, Primitives, Components |
| [Layouts](../../../design/source/layouts/README.md) | Sets places for widgets, serves several screens, holds no content? | Foundations, Primitives, Components, Widgets |
| [Screens](../../../design/source/screens/README.md) | Fills the window and sets the sections? | Foundations, Primitives, Components, Widgets, Layouts |

Foundations draw nothing, so everything below may take values from them and nothing takes from above. A primitive
draws a sign, gives a ground, takes a press, or places what it is given; alone it tells the player nothing. The step
from primitives to components is meaning: a component does one job or tells one fact inside something larger. The
step to widgets is wholeness: a section that a screen can place as one piece, with content and states of its own.
Layouts hold no content at all: they only set the places widgets stand in, and serve several screens. A screen fills
the window and sets its sections in a layout.

## Groups

Inside a level, a group gathers members by what they do in the interface, never by the game. Each group in
`groups.json` says three things, and its generated map in the level folder repeats them: what its members have in
common, when a new member belongs there, and what belongs to a neighbour instead. To place a new thing: answer the
level questions from the top until one says yes, then take the group whose "when" says yes and whose "instead"
points away. If no group takes it, the group comes first (below), then the member.

The other folders of `screens/` beside `scenes/` are sections of the screen tree, not groups: a page there owns its address
alone.

Two companion pages carry the rest: [Placing a thing, and adding a part](placing.md), hard cases worked through and the
steps; and [What the check refuses, and rebuilding on another system](rebuild.md).

## The folder tree, and how each level grows

```text
design/source/
  foundations/   tokens/ (palette/, purpose/)  themes/  icons/  typeface/  words/  limits/
  primitives/    graphics/  surfaces/  interaction/  grids/
  components/    actions/  selection/  navigation/  input/  status/  feedback/  data-display/  overlays/
  widgets/       lists/  conversation/  bars/  dialogs/  maps/  details/
  layouts/       (no group yet: the folder holds only its generated README, and waits)
  screens/       scenes/   main-menu/  play/  ranks/  talk/  vault/   (sections, not groups)
  schema/                     the form of each file
  groups.json  source.json  planned.json  previews.json
```

Every level folder already stands, empty ones too, each with its generated `README.md` — the maps linked in the
table above. `planned.json` holds values that wait for their part. To extend a level:

| Level | Add a member by | When it has none yet |
| ----- | --------------- | -------------------- |
| Foundations | A file in its group folder: a token, an answer of a choice, paths, a face, words with their room, a bound | Its groups stand; a value joins the group that takes it |
| Primitives | `<group>/<name>/` with its JSON, its sheet and its sample | — |
| Components | The same, one job or one fact, built only of what the table allows | — |
| Widgets | The same, a whole section with own states | — |
| Layouts | The same, places for widgets and no content | The group first in `groups.json`, then its first layout |
| Screens | A page in its section; a drawn screen also as a scene | — |

## What is no level

- **Themes** are a group inside Foundations, not a level above them. A theme answer changes the values of tokens
  and signs; it draws nothing and is built of nothing. A level is decided by what a thing is and does, and a choice
  that changes a value does not make a new kind of thing.
- **Usage rules** are no level. A rule about one part stands in that part's JSON, beside its anatomy, and a bound
  that every taking keeps stands in Foundations, Limits. A rule draws nothing and holds nothing; it guards the
  members, it is not one of them.
- **The tree of screens** is no level. Screens stand in sections, each page reached `from` the page before it, and
  the preview draws that tree as its screen map. The tree says which screen leads to which; the Screens level says
  what a screen is made of. A scene is a screen as an element, in the Scenes group; its section is its address.

## Why the names are jobs, not chemistry

The levels are named by the job a thing does and the question that decides it, in words a contributor already
knows, and the same word stands in the folder, in the preview list, in the generated files and here. Names borrowed
from chemistry say how large a thing is, not what it is for, and they send every reader to a second table to learn
the mapping. The point was made upstream: Brad Frost is quoted as saying the chemistry labels were never the point
and are not used in the work, only as a mental model, and that purpose-driven names serve a team better than the
metaphor — see [Atomic Design Systems: Why the Labels Don't Matter](https://www.qt.io/blog/atomic-design-systems-why-the-labels-dont-matter).
We keep the lesson, hierarchical building from smaller to larger, and drop its labels.
