// The ways to play on the home console, the first one lit.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const given = {
  label: texts['menu/custom-games'],
  note: texts['menu/open-games'],
  onActivate: nothing,
  sign: 'globe',
} as const;

const sample: Sample = {
  given,
  layout: 'column',
  scenes: {
    'First way': { given: { main: true } },
    'Without a note': { given: { note: undefined } },
  },
};

export { sample };
