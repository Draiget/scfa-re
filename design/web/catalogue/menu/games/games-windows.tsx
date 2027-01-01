// What lies over the list of games: the filters, the sort, a room of one's own, and the steps of joining.
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import { OverScreen } from '#catalogue/over/over-screen.tsx';
import { ChoiceList } from '#parts/components/selection/choice-list/choice-list.tsx';
import { Window } from '#parts/components/overlays/window/window.tsx';
import { FilterPanel } from '#parts/widgets/bars/filter-panel/filter-panel.tsx';
import { Hosting } from './hosting.tsx';
import { Joining } from './joining.tsx';
import { OPEN_GAMES } from './open-games.ts';
import type { OpenGame } from './open-games.ts';
import type { Games } from './use-games.ts';
import { FILTERS, KINDS, SORTS, isColumn } from './words-of-games.ts';

type Shown = 'filters' | 'host' | 'join' | 'observe' | 'sort';

interface Around {
  readonly form: 'flat' | 'narrow' | 'wide';
  /** The game that somebody joins or looks on at. */
  readonly game: OpenGame | undefined;
  readonly games: Games;
  readonly onClose: () => void;
  /** Without it, nothing lies over the list. */
  readonly shows: Shown | undefined;
}

const SORTED = 'Sort by';

const Filters = ({ games, onClose }: Pick<Around, 'games' | 'onClose'>): JSX.Element => {
  const { asked, clear, set, shown, toggle } = games;
  const kind = useMemo(
    () =>
      (value: typeof asked.kind): void => {
        set({ kind: value });
      },
    [set],
  );
  return (
    <FilterPanel
      filters={FILTERS.map((id) => ({ id, on: asked.filters.has(id) }))}
      kind={asked.kind}
      kinds={KINDS}
      onClear={clear}
      onClose={onClose}
      onKind={kind}
      onToggle={toggle}
      showKinds
      shown={shown.length}
      total={OPEN_GAMES.length}
    />
  );
};

const Sorts = ({ games, onClose }: Pick<Around, 'games' | 'onClose'>): JSX.Element => {
  const { asked, sortBy } = games;
  const choose = useMemo(
    () =>
      (value: string): void => {
        if (isColumn(value)) {
          sortBy(value);
        }
        onClose();
      },
    [onClose, sortBy],
  );
  return (
    <Window onClose={onClose} title={SORTED}>
      <ChoiceList
        choices={SORTS.map((sort) => ({ ...sort, chosen: sort.value === asked.by }))}
        label={SORTED}
        onChoose={choose}
      />
    </Window>
  );
};

const windowOf = ({ form, game, games, onClose, shows }: Around): JSX.Element | undefined => {
  switch (shows) {
    case 'filters': {
      return <Filters games={games} onClose={onClose} />;
    }
    case 'host': {
      return <Hosting onClose={onClose} room={form === 'wide' ? 'wide' : 'narrow'} />;
    }
    case 'sort': {
      return <Sorts games={games} onClose={onClose} />;
    }
    case 'join':
    case 'observe': {
      return game && <Joining game={game} observing={shows === 'observe'} onClose={onClose} />;
    }
    default: {
      return undefined;
    }
  }
};

const GamesWindows = (given: Around): JSX.Element | null => {
  const shown = windowOf(given);
  return shown === undefined ? null : <OverScreen onClose={given.onClose}>{shown}</OverScreen>;
};

export { GamesWindows };
export type { Shown };
