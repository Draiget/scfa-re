// Every screen stands once on the map, below the one that opens it.
import { describe, expect, it } from 'vitest';
import type { ShownScreen } from '#preview/design.ts';
import { mapOf, screenCoverage, totalsOf, windowCoverage } from './map-of.ts';
import type { Place } from './map-of.ts';

const screen = (id: string, from?: string, kind = 'screen'): ShownScreen => ({
  from,
  id,
  isDrawn: false,
  kind,
  leadsTo: [],
  modes: [],
  name: id,
  openedBy: '',
  parts: [],
  says: id,
  words: [],
});

const SCREENS = [
  screen('menu'),
  screen('play', 'menu', 'section'),
  screen('account', 'menu', 'window'),
  screen('server', 'account', 'window'),
  screen('profile', 'account'),
  screen('games', 'play'),
  screen('host', 'games', 'window'),
];

const idsOf = ({ leads, screen: { id }, windows }: Place): readonly unknown[] => [
  id,
  windows.map((one) => one.id),
  leads.map((one) => idsOf(one)),
];

describe('the map of the screens', () => {
  it('has each screen below the one that opens it, and the windows with their screen', () => {
    expect(mapOf(SCREENS).map((one) => idsOf(one))).toStrictEqual([
      [
        'menu',
        ['account', 'server'],
        [
          ['play', [], [['games', ['host'], []]]],
          ['profile', [], []],
        ],
      ],
    ]);
  });

  it('is empty without screens', () => {
    expect(mapOf([])).toStrictEqual([]);
  });
});

/** A screen with the words of what is missing, as its file in the source gives them. */
const stated = (id: string, given: Partial<ShownScreen> & { readonly missing?: readonly string[] }): ShownScreen => ({
  ...screen(id),
  ...given,
});

const PARTS = new Set(['leave-window', 'seat-panel']);

const workingWindow = stated('leave', { from: 'room', kind: 'window', parts: ['leave-window'] });
const partlyWindow = stated('colour', {
  from: 'room',
  kind: 'window',
  missing: ['The room does not open it yet'],
  parts: ['seat-panel'],
});
const absentWindow = stated('account', {
  kind: 'window',
  missing: ['No part draws it yet'],
});

describe('how far a window has come', () => {
  it('is done when its part is in the kit and nothing is missing', () => {
    expect(windowCoverage(workingWindow, PARTS)).toMatchObject({ done: 2, label: 'Done', state: 'Done', total: 2 });
  });

  it('is partly done when its part is there but a demo does not open it', () => {
    expect(windowCoverage(partlyWindow, PARTS)).toMatchObject({ done: 1, label: '1 of 2', state: 'Partly', total: 2 });
    expect(windowCoverage(partlyWindow, PARTS).missing).toContain('The room does not open it yet');
  });

  it('is not yet done without a part', () => {
    expect(windowCoverage(absentWindow, PARTS).state).toBe('Not yet');
  });
});

describe('how far a screen has come', () => {
  it('is never done while a window over it is missing', () => {
    const room = stated('room', { isDrawn: true });
    const coverage = screenCoverage(room, [workingWindow, partlyWindow], PARTS);

    expect(coverage.state).not.toBe('Done');
    expect(coverage).toMatchObject({ done: 2, label: '2 of 3', state: 'Partly', total: 3 });
    expect(coverage.missing).toContainEqual(expect.stringContaining('colour'));
  });

  it('is never done while its own file names something missing', () => {
    const room = stated('room', { isDrawn: true, missing: ['More does nothing yet'] });
    const coverage = screenCoverage(room, [workingWindow], PARTS);

    expect(coverage.state).not.toBe('Done');
    expect(coverage).toMatchObject({ done: 2, label: '2 of 3', state: 'Partly', total: 3 });
  });

  it('is done when it is drawn and every window over it works', () => {
    const room = stated('room', { isDrawn: true });

    expect(screenCoverage(room, [workingWindow], PARTS)).toMatchObject({ done: 2, state: 'Done', total: 2 });
  });

  it('is not yet done when it is not drawn and its look is not decided', () => {
    const news = stated('news', { designed: false });

    expect(screenCoverage(news, [], PARTS)).toMatchObject({ done: 0, label: '0 of 1', state: 'Not yet', total: 1 });
  });

  it('counts screens and windows for the totals at the top', () => {
    const room = stated('room', { from: 'menu', isDrawn: true });
    const menu = stated('menu', { isDrawn: true });
    const places = mapOf([menu, room, workingWindow, partlyWindow]);
    const totals = totalsOf(places, PARTS);

    expect(totals.screens).toMatchObject({ Done: 1, 'Not yet': 0, Partly: 1 });
    expect(totals.windows).toMatchObject({ Done: 1, 'Not yet': 0, Partly: 1 });
  });
});
