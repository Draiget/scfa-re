// The filters of the maps: nothing chosen, and places, size and kind narrowed with both ticks.
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const given = {
  kind: 'all',
  onAi: nothing,
  onChosen: nothing,
  onClear: nothing,
  onClose: nothing,
  onKind: nothing,
  onOlder: nothing,
  onPlaces: nothing,
  onSize: nothing,
  places: 0,
  size: 0,
} as const;

const sample: Sample = {
  given,
  layout: 'column',
  scenes: {
    'Eight places, twenty kilometres, official': {
      given: { ai: true, kind: 'official', older: true, places: 8, size: 20 },
    },
  },
};

export { sample };
