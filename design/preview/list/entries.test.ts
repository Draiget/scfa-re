// The list holds every screen once: below the first one, or in the section of the game that leads to it. The levels, their groups
// And the files of the foundations stand in the order of the source.
import { describe, expect, it } from 'vitest';
import type { Design, Level, ShownPart, ShownScreen } from '#preview/design.ts';
import { entriesOf } from './entries.ts';
import type { Entry } from './entries.ts';

const screen = (id: string, kind: string, from?: string): ShownScreen => ({
  designed: kind === 'section' ? undefined : id !== 'gathered',
  from,
  id,
  isDrawn: id === 'first',
  kind,
  leadsTo: [],
  modes: [],
  name: id,
  openedBy: '',
  parts: [],
  says: `says ${id}`,
  words: [],
});

const level = (id: string, groups: readonly string[] = []): Level => ({
  builtOf: [],
  groups: groups.map((group) => ({ addWhen: '', id: group, instead: '', name: group, says: `says ${group}` })),
  id,
  name: id,
  question: '',
  says: `says ${id}`,
});

const part = (id: string, group: string): ShownPart => ({
  events: [],
  group,
  id,
  layout: 'row',
  level: 'widgets',
  madeOf: [],
  name: id,
  properties: [],
  rules: [],
  says: '',
  where: '',
});

const file = (id: string, subgroup?: string): Design['foundations'][number]['members'][number] => ({
  id,
  name: id,
  says: '',
  shown: undefined,
  subgroup,
  values: [],
});

const design: Parameters<typeof entriesOf>[0] = {
  foundations: [{ id: 'tokens', members: [file('base', 'palette'), file('plain')], name: 'tokens', says: '' }],
  levels: [level('foundations', ['tokens']), level('widgets', ['bars', 'lists']), level('screens')],
  parts: [part('seats', 'lists'), part('foot', 'bars')],
  screens: [
    screen('alone', 'screen', 'first'),
    screen('deep', 'window', 'over'),
    screen('first', 'screen'),
    screen('gathered', 'screen', 'section'),
    screen('greeting', 'window', 'first'),
    screen('over', 'window', 'gathered'),
    screen('section', 'section', 'first'),
  ],
};

type Shape = readonly [name: string, state: string, inside: readonly Shape[]];

const shapeOf = ({ entries, name, state }: Entry): Shape => [name, String(state), entries.map((one) => shapeOf(one))];

const keysIn = (entries: readonly Entry[]): readonly string[] =>
  entries.flatMap(({ entries: inside, key }) => [key, ...keysIn(inside)]);

describe('the list of the screens', () => {
  it('has the first screen with what it opens, then each section with its own, and says how far each one is', () => {
    const screens = entriesOf(design).at(-1);

    expect(screens?.entries.map((entry) => shapeOf(entry))).toStrictEqual([
      [
        'first',
        'Done',
        [
          ['alone', 'Not done', []],
          ['greeting', 'Not done', []],
        ],
      ],
      ['section', 'undefined', [['gathered', 'Not done', [['over', 'Not done', [['deep', 'Not done', []]]]]]]],
    ]);
  });

  it('has the levels, their groups and what lies in them, each with its address', () => {
    expect(keysIn(entriesOf(design).slice(0, -1))).toStrictEqual([
      'foundations',
      'foundations/tokens',
      'foundations/tokens:palette',
      'foundations/tokens/base',
      'foundations/tokens/plain',
      'widgets',
      'widgets/bars',
      'widgets/foot',
      'widgets/lists',
      'widgets/seats',
    ]);
  });
});
