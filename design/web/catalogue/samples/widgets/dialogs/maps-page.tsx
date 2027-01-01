// Every map, the one in use marked; the maps narrowed by what stands above them; and nothing left of them.
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';
import { SHOWN_MAPS } from '#catalogue/rooms/over/shown-maps.ts';

const given = {
  chosen: 'setons-clutch',
  kind: 'all',
  maps: SHOWN_MAPS,
  onAi: nothing,
  onChoose: nothing,
  onChosen: nothing,
  onClose: nothing,
  onKind: nothing,
  onLeft: nothing,
  onOlder: nothing,
  onPlaces: nothing,
  onRandom: nothing,
  onSearch: nothing,
  onShowAll: nothing,
  onSize: nothing,
  places: 0,
  search: '',
  size: 0,
  total: SHOWN_MAPS.length,
} as const;

const sample: Sample = {
  given,
  layout: 'whole',
  scenes: {
    'No map fits': { given: { maps: [], search: 'Moon' } },
    'Only official maps': { given: { kind: 'official', maps: SHOWN_MAPS.filter(({ kind }) => kind === 'official') } },
  },
};

export { sample };
