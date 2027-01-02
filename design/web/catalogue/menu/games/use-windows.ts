// Which window lies over the list of games. The steps of joining name their game: `games.join.3` leads into the third one.
import { useMemo } from 'preact/hooks';
import { nameOfAll, partsOf } from '#catalogue/opened.ts';
import type { Opening } from '#catalogue/opened.ts';
import type { Shown } from './games-windows.tsx';
import { OPEN_GAMES } from './open-games.ts';
import type { OpenGame } from './open-games.ts';

interface Windows {
  readonly close: () => void;
  /** The game that the window is about, where it is about one. */
  readonly game: OpenGame | undefined;
  readonly open: Readonly<Record<Shown, () => void>>;
  readonly shows: Shown | undefined;
}

const GAMES = 'games';
const WINDOWS = ['filters', 'host', 'join', 'observe', 'sort'] as const;

const useWindows = ({ onOpened, opened }: Opening, chosen: OpenGame | undefined): Windows => {
  const [page, window, number] = partsOf(opened);
  const heard = useMemo(() => {
    const show =
      (...names: readonly string[]) =>
      (): void => {
        onOpened(nameOfAll([GAMES, ...names]));
      };
    const numbered = chosen === undefined ? [] : [String(OPEN_GAMES.indexOf(chosen) + 1)];
    return {
      close: show(),
      open: {
        filters: show('filters'),
        host: show('host'),
        join: show('join', ...numbered),
        observe: show('observe', ...numbered),
        sort: show('sort'),
      },
    };
  }, [chosen, onOpened]);
  return {
    ...heard,
    game: OPEN_GAMES[Number(number) - 1],
    shows: page === GAMES ? WINDOWS.find((one) => one === window) : undefined,
  };
};

export { useWindows };
