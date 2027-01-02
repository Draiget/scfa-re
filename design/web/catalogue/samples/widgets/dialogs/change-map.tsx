// The maps to choose from, over the map of the room, some filtered out, and where none fits.
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';
import { SHOWN_MAPS } from '#catalogue/rooms/over/shown-maps.ts';

const sample: Sample = {
  given: {
    chosen: 'setons-clutch',
    filtersActive: 0,
    maps: SHOWN_MAPS,
    onChoose: nothing,
    onClose: nothing,
    onFilters: nothing,
    onLeft: nothing,
    onRandom: nothing,
    onSearch: nothing,
    onShowAll: nothing,
    search: '',
    total: SHOWN_MAPS.length,
  },
  layout: 'whole',
  scenes: { 'No map fits': { given: { filtersActive: 2, maps: [], search: 'Q' } } },
};

export { sample };
