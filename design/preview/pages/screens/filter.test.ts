// The page of all screens shows each one once, and fewer by a part of the name, by the state, and by both.
import { describe, expect, it } from 'vitest';
import type { Entry } from '#preview/list/entries.ts';
import { groupsOf } from './filter.ts';

const screen = (name: string, state: Entry['state'], entries: readonly Entry[] = []): Entry => ({
  entries,
  key: name,
  name,
  path: `screens/${name}`,
  state,
});

const LIST = [
  screen('Menu', 'Done', [screen('Quit', 'Not done')]),
  screen('Play', undefined, [screen('Games', 'Not done', [screen('Join', 'Not done')]), screen('Room', 'Done')]),
];

const EVERY = [
  ['Menu', 'Menu', 'Quit'],
  ['Play', 'Games', 'Join', 'Room'],
];

describe('the filter of the screens', () => {
  it.each([
    { shown: EVERY, state: undefined, words: '' },
    { shown: EVERY, state: 'all', words: '  ' },
    {
      shown: [
        ['Menu', 'Menu'],
        ['Play', 'Room'],
      ],
      state: 'done',
      words: '',
    },
    {
      shown: [
        ['Menu', 'Quit'],
        ['Play', 'Games', 'Join'],
      ],
      state: 'not-done',
      words: '',
    },
    { shown: [['Menu', 'Quit']], state: 'not-done', words: 'QUI' },
    { shown: [], state: 'done', words: 'quit' },
    { shown: [], state: 'all', words: 'play' },
  ])('shows $shown for "$words" in the state $state', ({ shown, ...wanted }) => {
    const groups = groupsOf(LIST, wanted);

    expect(groups.map(({ entry, screens }) => [entry.name, ...screens.map(({ name }) => name)])).toStrictEqual(shown);
  });
});
