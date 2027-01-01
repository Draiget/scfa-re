// A filter in force, with a long name cut to its room.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const sample: Sample = {
  given: { label: texts['samples/room-line'], onRemove: nothing },
};

export { sample };
