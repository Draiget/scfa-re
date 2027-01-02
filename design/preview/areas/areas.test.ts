// The areas are the same five for every design; they hold every page of the list, and each page knows the way to it.
import { describe, expect, it } from 'vitest';
import { areasOf, neighboursOf, pagesIn, trailTo } from './areas.ts';
import type { Entry } from '#preview/list/entries.ts';

const page = (path: string, entries: readonly Entry[] = []): Entry => ({ entries, key: path, name: path, path });

const LIST: readonly Entry[] = [
  {
    entries: [page('screens/menu', [{ ...page('screens/quit'), isWindow: true }]), page('screens/room')],
    key: 'screens',
    name: 'Screens',
  },
  page('primitives', [page('primitives/graphics', [page('primitives/sign')]), page('primitives/row')]),
  page('widgets', [page('widgets/bars', [page('widgets/foot')])]),
];

const AREAS = ['', 'screens', 'screen-map', 'library', 'foundations'];

const areas = areasOf(LIST);

const keysIn = (entries: readonly Entry[] = []): readonly string[] => entries.map(({ key }) => key);

describe('the areas', () => {
  it.each([{ list: LIST }, { list: [] }])('are the same whatever the design holds', ({ list }) => {
    expect(areasOf(list).map(({ path }) => path)).toStrictEqual(AREAS);
  });

  it('hold the screens in one and every level of the parts in another in the order of the source', () => {
    const library = areas.find(({ path }) => path === 'library');
    const screens = areas.find(({ path }) => path === 'screens');

    expect(keysIn(library?.entries)).toStrictEqual(['primitives', 'widgets']);
    expect(keysIn(screens?.entries)).toStrictEqual(['screens/menu', 'screens/room']);
  });

  it('hold every page of the list', () => {
    const before = pagesIn(LIST).map(({ path }) => path);

    expect(pagesIn(areas).map(({ path }) => path)).toStrictEqual(expect.arrayContaining(before));
  });

  it.each(pagesIn(areas).map(({ path = '' }) => path))('lead to "%s"', (path) => {
    const trail = trailTo(areas, path);

    expect(trail.at(-1)?.path).toBe(path);
    expect(keysIn(areas)).toContain(trail[0]?.key);
  });

  it('lead to no page that there is not', () => {
    expect(trailTo(areas, 'widgets/none')).toStrictEqual([]);
  });

  it('put each page between the one before and the one after it', () => {
    const { after, before } = neighboursOf(trailTo(areas, 'primitives/row'));

    expect([before?.path, after?.path]).toStrictEqual(['primitives/sign', 'widgets']);
  });

  it('pass the windows of a page by, as they are walked within it', () => {
    const { after } = neighboursOf(trailTo(areas, 'screens/menu'));

    expect(after?.path).toBe('screens/room');
  });
});
