// The game starts in three, in two, in one: only the number in the title changes.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const given = {
  map: texts['samples/map'],
  onClose: nothing,
  players: 8,
  seconds: 3,
} as const;

const sample: Sample = {
  given,
  layout: 'column',
  scenes: {
    'One second left': { given: { seconds: 1 } },
    'Two seconds left': { given: { seconds: 2 } },
  },
};

export { sample };
