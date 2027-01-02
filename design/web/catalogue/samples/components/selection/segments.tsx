// The values between which the segments choose.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import type { Sample } from '#catalogue/sample.ts';

const kinds = [
  { label: texts['rules/game-options'], value: 'options' },
  { label: texts['rules/mods'], value: 'mods' },
  { label: texts['rules/unit-restrictions'], value: 'units' },
] as const;

const sample: Sample = {
  control: { name: texts['rules/game-options'], role: 'button' },
  given: { value: 'mods', values: kinds },
  scenes: {
    'None chosen': { given: { value: '' } },
    'Two values': { given: { values: [kinds[1], kinds[2]] } },
  },
};

export { sample };
