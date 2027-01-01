// The map in use, large, for its host and for a guest, with and without its deposits shown.
import { MapPicture } from '#parts/widgets/maps/map-picture/map-picture.tsx';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { h } from 'preact';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const picture = h(MapPicture, {
  finds: [
    { kind: 'mass', x: 0.34, y: 0.66 },
    { kind: 'mass', x: 0.81, y: 0.3 },
    { kind: 'hydrocarbon', x: 0.88, y: 0.36 },
  ],
  onChoose: nothing,
  onRetry: nothing,
  onWhole: nothing,
});

const given = {
  about: texts['maps/about-setons-clutch'],
  hydrocarbon: 8,
  kind: texts['maps/official'],
  mass: 108,
  name: texts['samples/game-map'],
  onChange: nothing,
  onClose: nothing,
  onFinds: nothing,
  onWeather: nothing,
  picture,
  places: 8,
  size: 20,
  timeOfDay: texts['maps/each-own'],
  weather: texts['maps/each-own'],
} as const;

const sample: Sample = {
  given,
  layout: 'column',
  scenes: {
    'A guest sees no buttons of the map': { given: { still: true } },
    'Without hydrocarbon, missing at Draiget': { given: { hydrocarbon: 0, missingAt: 'Draiget' } },
  },
};

export { sample };
