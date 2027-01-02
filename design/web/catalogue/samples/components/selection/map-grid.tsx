// The maps to choose from, one of them in use, and where none fits.
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';
import { SHOWN_MAPS } from '#catalogue/rooms/over/shown-maps.ts';

const sample: Sample = {
  given: { chosen: 'setons-clutch', maps: SHOWN_MAPS, onChoose: nothing, onShowAll: nothing },
  layout: 'whole',
  scenes: { 'No map fits': { given: { maps: [] } } },
};

export { sample };
