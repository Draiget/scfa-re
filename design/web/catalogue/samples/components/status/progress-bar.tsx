// Work whose share is known, all of it, none of it, and work of which nobody can tell how much is done.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import type { Sample } from '#catalogue/sample.ts';

const given = { label: texts['menu-games/linking'], percent: 40 } as const;

const sample: Sample = {
  given,
  layout: 'column',
  scenes: {
    'All done': { given: { percent: 100 } },
    'Nobody can tell how much': { given: { percent: undefined } },
    'Nothing done yet': { given: { percent: 0 } },
  },
};

export { sample };
