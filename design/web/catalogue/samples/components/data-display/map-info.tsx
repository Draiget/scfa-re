// The map under its picture, for the host and for a guest, with and without hydrocarbon.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import type { Sample } from '#catalogue/sample.ts';

const sample: Sample = {
  given: { room: 'narrow' },
  layout: 'column',
  scenes: {
    'The longest name, for a guest': { given: { name: texts['samples/long-map'], still: true } },
    'Wide, without hydrocarbon': { given: { hydrocarbon: undefined, room: 'wide' } },
  },
};

export { sample };
