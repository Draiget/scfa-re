// The tools above the list of games, with a filter in force and the search empty.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const kinds = [
  { label: texts['menu-games/kind-all'], value: 'all' },
  { label: texts['menu-games/kind-faf'], value: 'faf' },
  { label: texts['menu-games/kind-client-server'], value: 'client-server' },
] as const;

const chips = [
  { label: texts['menu-games/filter-open'], value: 'open' },
  { label: texts['menu-games/filter-friends'], value: 'friends' },
] as const;

const given = {
  chips,
  kind: 'all',
  kinds,
  onClear: nothing,
  onFilters: nothing,
  onHost: nothing,
  onKind: nothing,
  onSearch: nothing,
  onSort: nothing,
  onUnfilter: nothing,
  onView: nothing,
  search: '',
  shown: 3,
  sort: texts['menu/sort-players'],
  total: 8,
  view: 'list',
} as const;

const sample: Sample = {
  given,
  layout: 'column',
  scenes: {
    'As tiles': { given: { view: 'tiles' } },
    'Nothing filtered': { given: { chips: [], shown: 8 } },
  },
};

export { sample };
