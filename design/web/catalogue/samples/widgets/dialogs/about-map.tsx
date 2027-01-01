// The map in use, large, for its host and for a guest, with and without its deposits shown.
import { DEMO_MAP } from '#catalogue/rooms/demo-maps.ts';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const given = {
  about: texts['maps/about-setons-clutch'],
  deposits: DEMO_MAP.finds,
  hydrocarbon: DEMO_MAP.hydrocarbon.length,
  kind: texts['maps/official'],
  mass: DEMO_MAP.mass.length,
  name: DEMO_MAP.name,
  onChange: nothing,
  onClose: nothing,
  onFinds: nothing,
  onLeft: nothing,
  onWeather: nothing,
  picture: DEMO_MAP.smallPicture,
  places: DEMO_MAP.places.length,
  size: DEMO_MAP.size,
  starts: DEMO_MAP.places,
  timeOfDay: texts['maps/each-own'],
  weather: texts['maps/each-own'],
} as const;

const sample: Sample = {
  given,
  layout: 'column',
  scenes: {
    'A guest sees no buttons of the map': { given: { still: true } },
    'Without hydrocarbon, missing at Draiget': { given: { hydrocarbon: 0, missingAt: 'Draiget' } },
    'Without its deposits': { given: { finds: false } },
  },
};

export { sample };
