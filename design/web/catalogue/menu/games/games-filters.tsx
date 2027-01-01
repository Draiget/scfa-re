// The filters of the list of games, over it.
import type { JSX } from 'preact';
import { useCallback, useMemo } from 'preact/hooks';
import { FilterPanel } from '#parts/widgets/bars/filter-panel/filter-panel.tsx';
import { OPEN_GAMES } from './open-games.ts';
import type { Games } from './use-games.ts';
import { FILTERS, KINDS } from './words-of-games.ts';

interface Around {
  readonly games: Games;
  readonly onClose: () => void;
}

const GamesFilters = ({ games, onClose }: Around): JSX.Element => {
  const { asked, clear, set, shown, toggle } = games;
  const filters = useMemo(() => FILTERS.map((id) => ({ id, on: asked.filters.has(id) })), [asked.filters]);
  const ofKind = useCallback(
    (kind: typeof asked.kind): void => {
      set({ kind });
    },
    [set],
  );
  return (
    <FilterPanel
      filters={filters}
      kind={asked.kind}
      kinds={KINDS}
      onClear={clear}
      onClose={onClose}
      onKind={ofKind}
      onToggle={toggle}
      showKinds
      shown={shown.length}
      total={OPEN_GAMES.length}
    />
  );
};

export { GamesFilters };
