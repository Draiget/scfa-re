// What the maps of the preview are narrowed by. It stands while the choice of maps is open, and is empty when it opens again.
import { useCallback, useMemo, useState } from 'preact/hooks';
import type { ComponentProps } from 'preact';
import type { MapFilters } from '#parts/widgets/dialogs/map-filters/map-filters.tsx';
import { NO_FILTER, activeIn, narrowed } from '#parts/components/selection/map-grid/map-choice.ts';
import type { MapFilter, ShownMap } from '#parts/components/selection/map-grid/map-choice.ts';
import { SHOWN_MAPS } from './shown-maps.ts';

interface MapSearch {
  readonly active: number;
  /** The filters as their panel takes them. */
  readonly filters: Omit<ComponentProps<typeof MapFilters>, 'onChosen' | 'onClose'>;
  readonly maps: readonly ShownMap[];
  readonly onSearch: (text: string) => void;
  /** Takes the search and the filters back. */
  readonly onShowAll: () => void;
  readonly search: string;
}

const KINDS = ['all', 'custom', 'official'] as const;

const useMapFilter = (): MapSearch => {
  const [filter, setFilter] = useState(NO_FILTER);
  const [search, onSearch] = useState('');
  const set = useCallback((change: Readonly<Partial<MapFilter>>): void => {
    setFilter((before) => ({ ...before, ...change }));
  }, []);
  const onShowAll = useCallback((): void => {
    setFilter(NO_FILTER);
    onSearch('');
  }, []);
  const filters = useMemo(
    () => ({
      ...filter,
      onAi: (): void => {
        set({ ai: !filter.ai });
      },
      onClear: (): void => {
        set(NO_FILTER);
      },
      onKind: (value: string): void => {
        set({ kind: KINDS.find((kind) => kind === value) ?? 'all' });
      },
      onOlder: (): void => {
        set({ older: !filter.older });
      },
      onPlaces: (value: string): void => {
        set({ places: Number(value) });
      },
      onSize: (value: string): void => {
        set({ size: Number(value) });
      },
    }),
    [filter, set],
  );
  const maps = useMemo(() => narrowed(SHOWN_MAPS, filter, search), [filter, search]);
  return { active: activeIn(filter), filters, maps, onSearch, onShowAll, search };
};

export { useMapFilter };
