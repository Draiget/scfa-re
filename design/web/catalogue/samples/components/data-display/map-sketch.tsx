// A map that nobody plays on yet, as in its tile and large.
import type { Sample } from '#catalogue/sample.ts';
import { DEMO_MAP } from '#catalogue/rooms/demo-maps.ts';

const sample: Sample = {
  given: { finds: DEMO_MAP.finds, picture: DEMO_MAP.smallPicture, starts: DEMO_MAP.places },
  layout: 'column',
};

export { sample };
