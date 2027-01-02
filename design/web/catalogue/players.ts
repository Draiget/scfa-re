// The places of a room as the samples show them: every kind of line, over and over, up to the sixteen of the largest map.
import type { Row } from '#parts/widgets/lists/player-list/player-list.tsx';
import { texts } from '#parts/foundations/tokens/tokens.ts';

const ONE = 1;
const TWO = 2;

type Kind = Omit<Row, 'place'>;

/** The first eight, as they often are in a room; the next eight are the same in other colours. */
const KINDS: readonly Kind[] = [
  {
    colour: 'blue',
    faction: 'uef',
    holder: 'own',
    host: true,
    kind: 'taken',
    name: texts['samples/player'],
    rating: 1240,
    speed: 'fast',
    team: ONE,
  },
  {
    colour: 'mint',
    holder: 'computer',
    kind: 'taken',
    name: texts['samples/computer'],
    rating: 1300,
    team: TWO,
  },
  {
    colour: 'yellow',
    faction: 'seraphim',
    kind: 'taken',
    link: 'slow',
    name: texts['samples/long-player'],
    ping: 212,
    rating: 1125,
    speed: 'dips',
    team: ONE,
  },
  {
    colour: 'red',
    faction: 'cybran',
    kind: 'taken',
    name: texts['samples/player'],
    ping: 38,
    rating: 1310,
    ready: true,
    speed: 'good',
    team: TWO,
  },
  { kind: 'open' },
  {
    colour: 'green',
    faction: 'aeon',
    kind: 'taken',
    link: 'linking',
    name: texts['samples/player'],
    rating: 980,
    speed: 'unknown',
    team: ONE,
  },
  { kind: 'closed' },
  {
    colour: 'white',
    faction: 'uef',
    kind: 'taken',
    link: 'lost',
    name: texts['samples/player'],
    rating: 2100,
    speed: 'slow',
    team: 0,
  },
];

const MORE_COLOURS = ['purple', 'orange', 'sea', 'pink', undefined, 'navy', undefined, 'grey'] as const;

const AGAIN: readonly Kind[] = KINDS.map((kind, index) =>
  kind.kind === 'taken'
    ? { ...kind, colour: MORE_COLOURS[index], ...(kind.holder === 'own' && { holder: 'other', host: false, ping: 54 }) }
    : kind,
);

/** So many places, numbered from 1. */
const placesOf = (count: number): readonly Row[] =>
  [...KINDS, ...AGAIN].slice(0, count).map((kind, index) => ({ ...kind, place: index + 1 }));

export { placesOf };
