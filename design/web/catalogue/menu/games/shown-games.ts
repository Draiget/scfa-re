// Which games are shown, and in what order.
import type { FilterId } from '#parts/widgets/bars/filter-panel/filter-choice.ts';
import { isFit, isFull, mapOfGame, meanOf } from './known-of-game.ts';
import type { OpenGame } from './open-games.ts';

type Column = 'Age' | 'Map' | 'Players' | 'Rating' | 'Title';
type Kind = 'all' | OpenGame['kind'];

interface Asked {
  readonly by: Column;
  /** From the largest down. */
  readonly down: boolean;
  readonly filters: ReadonlySet<FilterId>;
  readonly kind: Kind;
  readonly search: string;
}

const LETS: Readonly<Record<FilterId, (game: OpenGame) => boolean>> = {
  fits: isFit,
  friends: ({ friend }) => friend === true,
  have: ({ mapMissing }) => mapMissing !== true,
  open: (game) => !isFull(game),
  plain: ({ mods }) => mods.length === 0,
  unlocked: ({ password }) => password === undefined,
};

const ORDERS: Readonly<Record<Column, (one: OpenGame, other: OpenGame) => number>> = {
  Age: (one, other) => one.age - other.age,
  Map: (one, other) => mapOfGame(one).name.localeCompare(mapOfGame(other).name, 'en'),
  Players: (one, other) => one.seated.length - other.seated.length,
  Rating: (one, other) => meanOf(one) - meanOf(other),
  Title: (one, other) => one.title.localeCompare(other.title, 'en'),
};

const isNamed = (game: OpenGame, search: string): boolean => {
  const words = [game.title, game.host, mapOfGame(game).name, ...game.seated.map(({ name }) => name)];
  return words.some((word) => word.toLowerCase().includes(search.trim().toLowerCase()));
};

const shownOf = (games: readonly OpenGame[], { by, down, filters, kind, search }: Asked): readonly OpenGame[] =>
  games
    .filter(
      (game) =>
        (kind === 'all' || game.kind === kind) &&
        [...filters].every((filter) => LETS[filter](game)) &&
        isNamed(game, search),
    )
    .toSorted((one, other) => (down ? ORDERS[by](other, one) : ORDERS[by](one, other)));

export { shownOf };
export type { Asked, Column, Kind };
