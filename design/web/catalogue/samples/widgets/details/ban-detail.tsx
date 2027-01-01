// A kind that is pointed at, a unit, and nothing yet.
import { BANNED_DEMO } from '#catalogue/rooms/demo-bans.ts';
import type { Sample } from '#catalogue/sample.ts';

const sample: Sample = {
  given: { ...BANNED_DEMO, pointed: { preset: 'T3ARTY' } },
  layout: 'column',
  scenes: {
    'A unit is pointed at': { given: { pointed: { place: 0 } } },
    'Nothing was pointed at yet': { given: { pointed: undefined } },
  },
};

export { sample };
