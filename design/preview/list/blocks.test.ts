// The list at the left is flat: a row for each page under plain headings, and the row of the page is marked for its windows.
import { describe, expect, it } from 'vitest';
import type { Area } from '#preview/areas/areas.ts';
import type { Entry } from './entries.ts';
import { blocksOf, listFor } from './blocks.ts';

const page = (name: string, entries: readonly Entry[] = []): Entry => ({ entries, key: name, name, path: name });
const window = (name: string, entries: readonly Entry[] = []): Entry => ({ ...page(name, entries), isWindow: true });
const heading = (name: string, entries: readonly Entry[]): Entry => ({ common: '', entries, key: name, name });

const ROOM = page('room', [window('maps', [window('filters')])]);
const ENTRIES = [
  heading('play', [ROOM, heading('ladder', [page('ranks')])]),
  page('menu', [window('quit')]),
  heading('empty', [heading('emptier', [])]),
];

const AREA: Area = { entries: ENTRIES, key: 'screens', name: 'Screens', path: 'screens', says: '' };
const BARE: Area = { entries: [], key: 'map', name: 'Map', path: 'map', says: '' };
const AREAS = [AREA, BARE];

const shapeOf = (blocks: ReturnType<typeof blocksOf>): readonly unknown[] =>
  blocks.map(({ head, isWithin, rows }) => [head, isWithin, rows.map(({ name }) => name)]);

describe('the blocks of the list', () => {
  it('hold every page once and no window, the pages without a heading first, and no empty heading', () => {
    expect(shapeOf(blocksOf(ENTRIES))).toStrictEqual([
      [undefined, false, ['menu']],
      ['play', false, ['room']],
      ['ladder', true, ['ranks']],
    ]);
  });

  it.each([
    { marked: 'room', trail: [AREA, page('room')] },
    { marked: 'room', trail: [AREA, page('room'), window('maps'), window('filters')] },
    { marked: undefined, trail: [AREA] },
  ])('mark $marked', ({ marked, trail }) => {
    expect(listFor(AREAS, trail, false).marked).toBe(marked);
  });

  it.each([
    { first: ['menu'], hasAreas: false, trail: [AREA] },
    { first: ['Screens', 'Map'], hasAreas: true, trail: [AREA] },
    { first: ['Screens', 'Map'], hasAreas: false, trail: [BARE] },
  ])('begin with $first', ({ first, hasAreas, trail }) => {
    expect(listFor(AREAS, trail, hasAreas).blocks[0]?.rows.map(({ name }) => name)).toStrictEqual(first);
  });
});
