// The columns with something in each cell.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import type { Sample } from '#catalogue/sample.ts';

const cells = {
  faction: 'F',
  name: <span>{texts['samples/player']}</span>,
  ping: texts['players/no-link'],
  place: '1',
  rating: '1310',
  ready: 'R',
  remove: 'X',
  speed: texts['players/sim-speed'],
  team: texts['players/no-team'],
} as const;

const sample: Sample = {
  given: { cells },
  layout: 'column',
  scenes: {
    'Most of it empty': { given: { cells: { name: <span>{texts['players/open']}</span>, place: '5' } } },
  },
};

export { sample };
