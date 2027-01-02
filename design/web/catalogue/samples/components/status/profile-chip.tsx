// The player in the top bar, signed in, not signed in, and with the longest name.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const given = { name: texts['samples/player'], onAccount: nothing } as const;

const sample: Sample = {
  given: { ...given, rating: 1240 },
  scenes: {
    'Long name': { given: { name: texts['samples/long-player'], rating: 1240 } },
    'Not signed in': { given: { rating: undefined } },
  },
};

export { sample };
