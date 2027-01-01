// The custom games: the tools, the names of the columns, and the games as lines or as tiles.
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import { GameCaptions } from '#parts/components/data-display/game-captions/game-captions.tsx';
import { GamesEmpty } from '#parts/widgets/lists/games-empty/games-empty.tsx';
import { GamesTools } from '#parts/widgets/bars/games-tools/games-tools.tsx';
import { GameLine } from './game-line.tsx';
import styles from './games-list.module.css';
import { OPEN_GAMES } from './open-games.ts';
import type { Column } from './shown-games.ts';
import type { Games } from './use-games.ts';
import { KINDS, SORTS, filterWords, isColumn, isFilter, isKind } from './words-of-games.ts';

interface Around {
  readonly games: Games;
  readonly onFilters: () => void;
  readonly onHost: () => void;
  readonly onJoin: () => void;
  readonly onSort: () => void;
  /** How much room a line has. */
  readonly room: 'narrow' | 'wide';
}

/** What the list hears from its parts, which know a choice only as a word. */
const heardBy = ({
  set,
  sortBy,
  toggle,
}: Games): Readonly<Record<'kind' | 'search' | 'sort' | 'unfilter', (value: string) => void>> => ({
  kind: (value: string): void => {
    if (isKind(value)) {
      set({ kind: value });
    }
  },
  search: (search: string): void => {
    set({ search });
  },
  sort: (value: string): void => {
    if (isColumn(value)) {
      sortBy(value);
    }
  },
  unfilter: (value: string): void => {
    if (isFilter(value)) {
      toggle(value);
    }
  },
});

const sortName = (by: Column): string => SORTS.find(({ value }) => value === by)?.label ?? by;

const GamesList = ({ games, onFilters, onHost, onJoin, onSort, room }: Around): JSX.Element => {
  const { asked, choose, chosen, clear, setView, shown, view } = games;
  const { kind, search, sort, unfilter } = useMemo(() => heardBy(games), [games]);
  const chips = useMemo(
    () => [...asked.filters].map((value) => ({ label: filterWords[value], value })),
    [asked.filters],
  );
  return (
    <div class={styles['frame']}>
      <GamesTools
        chips={chips}
        kind={asked.kind}
        kinds={KINDS}
        onClear={clear}
        onFilters={onFilters}
        onHost={onHost}
        onKind={kind}
        onSearch={search}
        onSort={onSort}
        onUnfilter={unfilter}
        onView={setView}
        search={asked.search}
        shown={shown.length}
        sort={sortName(asked.by)}
        total={OPEN_GAMES.length}
        view={view}
      />
      {view === 'list' && <GameCaptions by={asked.by} down={asked.down} onSort={sort} room={room} />}
      <div class={styles['games']} data-view={view}>
        {shown.length === 0 && <GamesEmpty onAll={clear} />}
        {shown.map((game) => (
          <GameLine
            chosen={game === chosen}
            game={game}
            key={game.title}
            onChoose={choose}
            onJoin={onJoin}
            room={room}
            view={view}
          />
        ))}
      </div>
    </div>
  );
};

export { GamesList };
