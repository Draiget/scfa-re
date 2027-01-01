// What lies over the list of games: the filters, the sort, a room of one's own, and the steps of joining.
import { Fragment, h } from 'preact';
import type { JSX } from 'preact';
import { OverScreen } from '#catalogue/over/over-screen.tsx';
import { GamesFilters } from './games-filters.tsx';
import { GamesSorts } from './games-sorts.tsx';
import { Hosting } from './hosting.tsx';
import { Joining } from './joining/joining.tsx';
import type { OpenGame } from './open-games.ts';
import type { Games } from './use-games.ts';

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

const OVER: Readonly<Record<Shown, (around: Around) => JSX.Element | undefined>> = {
  filters: ({ games, onClose }) => h(GamesFilters, { games, onClose }),
  host: ({ form, onClose }) => h(Hosting, { onClose, room: form === 'wide' ? 'wide' : 'narrow' }),
  join: ({ game, onClose }) => game && h(Joining, { game, observing: false, onClose }),
  observe: ({ game, onClose }) => game && h(Joining, { game, observing: true, onClose }),
  sort: ({ games, onClose }) => h(GamesSorts, { games, onClose }),
};

const GamesWindows = (given: Around): JSX.Element => {
  const { onClose, shows } = given;
  const shown = shows && OVER[shows](given);
  return h(Fragment, {}, shown && h(OverScreen, { children: shown, onClose }));
};

export { GamesWindows };
export type { Shown };
