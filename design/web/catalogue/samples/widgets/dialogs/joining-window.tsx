// Linking with the host and the others, and the room that is full.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const given = {
  game: texts['samples/game-title'],
  onBack: nothing,
  onObserve: nothing,
  onStop: nothing,
} as const;

const sample: Sample = {
  given,
  layout: 'column',
  scenes: {
    'The room is full': { given: { full: true } },
  },
};

export { sample };
