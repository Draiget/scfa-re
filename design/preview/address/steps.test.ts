// What is opened on a page is a step that Back undoes, and closing goes the same way back.
import { describe, expect, it } from 'vitest';
import { arrivedAt } from './address.ts';
import { FIRST, stepIn, wayTo } from './steps.ts';

const REST = 'nothing';

const KNOWN = [
  { answers: ['uef', 'aeon'], id: 'faction' },
  { answers: [REST], id: 'opened', isStep: true },
];

const pushed = (...beneath: readonly string[]): unknown => ({ how: 'pushState', step: { beneath } });
const written = (...beneath: readonly string[]): unknown => ({ how: 'replaceState', step: { beneath } });

const TURNS = [
  { beneath: [], next: 'maps', now: REST, says: 'opens a page', way: pushed(REST) },
  { beneath: [REST], next: 'maps.filters', now: 'maps', says: 'opens a window on it', way: pushed(REST, 'maps') },
  { beneath: [REST], next: 'mods', now: 'maps', says: 'opens another page', way: pushed(REST, 'maps') },
  {
    beneath: [REST],
    next: 'map',
    now: 'maps',
    says: 'opens a page whose name begins alike',
    way: pushed(REST, 'maps'),
  },
  { beneath: [REST, 'maps'], next: 'maps', now: 'maps.filters', says: 'closes the window', way: { back: 1 } },
  { beneath: [REST, 'maps'], next: REST, now: 'maps.filters', says: 'closes both at once', way: { back: 2 } },
  { beneath: [REST, 'maps', REST], next: REST, now: 'mods', says: 'closes a page opened later', way: { back: 1 } },
  { beneath: [], next: REST, now: 'maps', says: 'closes what a link led to', way: written() },
  { beneath: [], next: 'maps', now: 'maps.filters', says: 'closes the window a link led to', way: written() },
  { beneath: [REST], next: 'maps', now: 'maps', says: 'opens what is open', way: written(REST) },
] as const;

describe('what is open on a page', () => {
  it.each(TURNS)('$says: $now to $next', ({ beneath, next, now, way }) => {
    expect(wayTo({ next, now, rest: REST }, { beneath })).toStrictEqual(way);
  });

  it('is read from an entry of the history that the preview wrote, and from no other', () => {
    expect(stepIn({ beneath: [REST, 'maps'] })).toStrictEqual({ beneath: [REST, 'maps'] });
    expect(stepIn(FIRST)).toStrictEqual(FIRST);

    for (const foreign of [undefined, 'maps', {}, { beneath: 'maps' }, { beneath: [1] }]) {
      expect(stepIn(foreign)).toBeUndefined();
    }
  });

  it('is all that Back changes on one page; another page comes as it was', () => {
    const before = { options: { faction: 'aeon', opened: 'maps' }, path: 'screens/room' };
    const arrived = { options: { faction: 'uef', opened: REST }, path: 'screens/room' };
    const menu = { ...arrived, path: 'screens/main-menu' };

    expect(arrivedAt(arrived, before, KNOWN)).toStrictEqual({
      options: { faction: 'aeon', opened: REST },
      path: 'screens/room',
    });
    expect(arrivedAt(menu, before, KNOWN)).toStrictEqual(menu);
  });
});
