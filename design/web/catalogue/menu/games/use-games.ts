// What the player has asked of the list of games, and the game that he has chosen in it.
import { useCallback, useMemo, useState } from 'preact/hooks';
import type { FilterId } from '#parts/widgets/bars/filter-panel/filter-choice.ts';
import { OPEN_GAMES } from './open-games.ts';
import type { OpenGame } from './open-games.ts';
import { shownOf } from './shown-games.ts';
import type { Asked, Column } from './shown-games.ts';

type View = 'list' | 'tiles';

interface Games {
  readonly asked: Asked;
  readonly choose: (title: string) => void;
  /** Without one, no game fits what is asked. */
  readonly chosen: OpenGame | undefined;
  readonly clear: () => void;
  readonly set: (change: Partial<Asked>) => void;
  readonly setView: (view: View) => void;
  readonly shown: readonly OpenGame[];
  /** By the same column again: the other way round. */
  readonly sortBy: (by: Column) => void;
  readonly toggle: (filter: FilterId) => void;
  readonly view: View;
}

const USUAL: Asked = { by: 'Players', down: true, filters: new Set(), kind: 'all', search: '' };

const toggled = (filters: ReadonlySet<FilterId>, filter: FilterId): ReadonlySet<FilterId> =>
  filters.has(filter) ? new Set([...filters].filter((one) => one !== filter)) : new Set([...filters, filter]);

const useGames = (): Games => {
  const [asked, setAsked] = useState(USUAL);
  const [title, choose] = useState<string>();
  const [view, setView] = useState<View>('list');
  const shown = useMemo(() => shownOf(OPEN_GAMES, asked), [asked]);
  const set = useCallback((change: Partial<Asked>): void => {
    setAsked((before) => ({ ...before, ...change }));
  }, []);
  const clear = useCallback((): void => {
    set({ filters: USUAL.filters, kind: USUAL.kind, search: '' });
  }, [set]);
  const sortBy = useCallback((by: Column): void => {
    setAsked((before) => ({ ...before, by, down: before.by === by ? !before.down : by !== 'Title' && by !== 'Map' }));
  }, []);
  const toggle = useCallback((filter: FilterId): void => {
    setAsked((before) => ({ ...before, filters: toggled(before.filters, filter) }));
  }, []);
  const chosen = shown.find((game) => game.title === title) ?? shown[0];
  return { asked, choose, chosen, clear, set, setView, shown, sortBy, toggle, view };
};

export { useGames };
export type { Games, View };
