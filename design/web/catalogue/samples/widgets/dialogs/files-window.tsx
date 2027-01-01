// What is missing for a game: the map and a mod, nothing got yet, some got, and all got.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const given = {
  game: texts['samples/game-title'],
  items: [
    { kind: 'map', name: texts['samples/game-map'], size: '14 MB' },
    { kind: 'mod', name: 'M28AI' },
  ],
  onClose: nothing,
  onGet: nothing,
  percent: 40,
} as const;

const sample: Sample = {
  given,
  layout: 'column',
  scenes: {
    'All got': { given: { percent: 100 } },
    'Nothing got yet': { given: { percent: 0 } },
    'Only a mod is missing': { given: { items: [{ kind: 'mod', name: 'M28AI' }] } },
  },
};

export { sample };
