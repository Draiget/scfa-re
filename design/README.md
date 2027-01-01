# Design

What the game's screens look like, and the program that shows it.

| Folder           | What belongs there                                                                                 |
| ---------------- | -------------------------------------------------------------------------------------------------- |
| `checks/`        | What keeps the design in its form. No other folder uses it                                         |
| `preview/`       | Design Preview: the page that shows a design. It knows none itself                                 |
| `source/`        | Every value, word, sign, part and screen as plain data, for the web and the game                   |
| `generated/`     | What is made from the source. Only the game's Lua file is kept; `npm run generate` writes the rest |
| `web/`           | The parts of the screens for the browser. No state of the game, no navigation, no data             |
| `web/catalogue/` | Joins the kit and Design Preview                                                                   |

## What you need

- Node.js, at least the release of the `node` row in [`cmake/settings/tools.cmake`](../cmake/settings/tools.cmake); it brings npm. CI installs this very release.
- Google Chrome, installed: the browser tests start it, and nothing is fetched for a test. CI's runners have it.

`npm ci --ignore-scripts` installs everything else. Then:

- `npm start` opens the catalogue on this computer alone.
- `npm run build` builds both pages of the catalogue, with everything they need, into `web/catalogue/dist/`.
  Each page has a file of its own there, so any server that only hands out files shows it, in any folder. The stage needs a
  server that lets other origins read, as GitHub Pages does. With `-- --base /folder/` the page for an unknown address,
  `404.html`, finds its way in that folder too.
- `npm run generate` writes what is made from the source.
- `npm run check` and `npm test` check the whole folder.

## Rules

- A value is a token in `source/`. How a part looks is CSS beside the part, and takes tokens alone.
- A file has one topic, and its first sentence says it. Its test lies beside it. A file that is too long has two topics.
- `README.md` of a folder is its map. It is generated; read it before you search.
- What only a tool writes lies in `generated/` or is a lock file. Never change it by hand.

[How to change the source](../docs/development/design-preview/source.md),
[the structure of the levels and groups](../docs/development/design-preview/structure.md),
[why it is made this way](../docs/development/design-preview/decisions.md)
