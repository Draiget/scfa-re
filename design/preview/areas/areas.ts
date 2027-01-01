// The areas of the tool, always the same ones: each has an address of its own, stands in the bar at the top, and holds its
// Pages. No area is a single page, so that a thousand pages need no more room in the bar than one.
import type { Entry } from '#preview/list/entries.ts';
import told from './areas.json' with { type: 'json' };

interface Area extends Entry {
  readonly path: string;
  /** What is found there, in one sentence. */
  readonly says: string;
}

/** Holds every level that has no area of its own. */
const LIBRARY = 'library';

const areasOf = (entries: readonly Entry[]): readonly Area[] => {
  const own = new Set(told.areas.map(({ key }) => key));
  const levels = entries.filter(({ key }) => !own.has(key));
  return told.areas.map((area) => ({
    ...area,
    entries: area.key === LIBRARY ? levels : (entries.find(({ key }) => key === area.key)?.entries ?? []),
  }));
};

const pagesIn = (entries: readonly Entry[]): readonly Entry[] =>
  entries.flatMap((entry) => [...(entry.path === undefined ? [] : [entry]), ...pagesIn(entry.entries)]);

/** The area of a page, and what leads from it down to the page, which stands last. Nothing when there is no such page. */
const trailTo = (entries: readonly Entry[], path: string): readonly Entry[] => {
  for (const entry of entries) {
    const below = entry.path === path ? [] : trailTo(entry.entries, path);
    if (entry.path === path || below.length > 0) {
      return [entry, ...below];
    }
  }
  return [];
};

interface Neighbours {
  readonly after: Entry | undefined;
  readonly before: Entry | undefined;
}

/** The pages before and after the last one of a trail, in the order of its area. A window is passed by: it is no page of its own. */
const neighboursOf = (trail: readonly Entry[]): Neighbours => {
  const pages = pagesIn(trail.slice(0, 1)).filter(({ isWindow }) => isWindow !== true);
  const at = pages.findIndex(({ path }) => path === trail.at(-1)?.path);
  return at === -1 ? { after: undefined, before: undefined } : { after: pages[at + 1], before: pages[at - 1] };
};

export { areasOf, neighboursOf, pagesIn, trailTo };
export type { Area };
