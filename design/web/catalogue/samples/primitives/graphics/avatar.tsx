// The picture of a player, and the quiet stand-in where there is none.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import type { Sample } from '#catalogue/sample.ts';

const sample: Sample = {
  given: { picture: undefined },
  scenes: { 'With a picture': { given: { picture: texts['samples/avatar-picture'] } } },
};

export { sample };
