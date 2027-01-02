// The list at the left as it is seen: one row for each page, under plain headings. A window is no row, as it is opened within
// The page that it lies over.
import type { Area } from '#preview/areas/areas.ts';
import type { Entry } from './entries.ts';

interface Row extends Entry {
  readonly path: string;
}

interface Block {
  /** Nothing where the pages need no heading. */
  readonly head?: string;
  /** Its heading stands below another one. */
  readonly isWithin: boolean;
  readonly key: string;
  readonly rows: readonly Row[];
}

interface Listed {
  readonly blocks: readonly Block[];
  /** The path of the row that is marked: the open page, or the one that the open window lies over. */
  readonly marked: string | undefined;
}

const isHeading = ({ common }: Entry): boolean => common !== undefined;

const isRow = (entry: Entry): entry is Row => entry.path !== undefined && entry.isWindow !== true;

const rowsOf = (entries: readonly Entry[]): readonly Row[] =>
  entries.flatMap((entry) => [...(isRow(entry) ? [entry] : []), ...rowsOf(entry.entries)]);

/** What stands below a heading; nothing is left of one below which there is no page. */
const below = ({ entries, key, name }: Entry, isWithin: boolean): readonly Block[] => {
  const rows = rowsOf(entries.filter((entry) => !isHeading(entry)));
  const inside = entries.filter((entry) => isHeading(entry)).flatMap((entry) => below(entry, true));
  return rows.length + inside.length === 0 ? [] : [{ head: name, isWithin, key, rows }, ...inside];
};

/** The pages without a heading come first: behind another block they would seem to belong to it. */
const blocksOf = (entries: readonly Entry[]): readonly Block[] => {
  const rows = rowsOf(entries.filter((entry) => !isHeading(entry)));
  return [
    ...(rows.length === 0 ? [] : [{ isWithin: false, key: 'pages', rows }]),
    ...entries.filter((entry) => isHeading(entry)).flatMap((entry) => below(entry, false)),
  ];
};

/** The pages of the open area, and before them the areas where the area has no page or the window no room for them. */
const listFor = (areas: readonly Area[], trail: readonly Entry[], hasAreas: boolean): Listed => {
  const own = blocksOf(trail[0]?.entries ?? []);
  const blocks = hasAreas || own.length === 0 ? [{ isWithin: false, key: 'areas', rows: areas }, ...own] : own;
  const paths = new Set(blocks.flatMap(({ rows }) => rows.map(({ path }) => path)));
  return { blocks, marked: trail.findLast(({ path }) => path !== undefined && paths.has(path))?.path };
};

export { blocksOf, listFor };
export type { Block, Listed, Row };
