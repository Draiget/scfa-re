// The picture of a map, with its deposits and its places, magnified and failed.
import type { Find, Start } from '#parts/widgets/maps/map-picture/map-picture.tsx';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import type { Sample } from '#catalogue/sample.ts';

const FINDS: readonly Find[] = [
  { kind: 'mass', x: 0.2, y: 0.3 },
  { kind: 'mass', x: 0.55, y: 0.6 },
  { kind: 'hydrocarbon', x: 0.8, y: 0.25 },
];

const STARTS: readonly Start[] = [
  {
    colour: 'blue',
    faction: 'uef',
    kind: 'taken',
    name: texts['samples/player'],
    place: 1,
    team: texts['players/no-team'],
    x: 0.3,
    y: 0.35,
  },
  { kind: 'open', place: 2, x: 0.65, y: 0.6 },
  { kind: 'closed', place: 3, x: 0.45, y: 0.8 },
];

const sample: Sample = {
  given: { finds: FINDS, starts: STARTS },
  layout: 'column',
};

export { sample };
