// GamesTools: the search, the kind, the filters, the sort and the view, and how many games are shown.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import type { GamesToolsProperties } from '#generated/widgets/bars/games-tools.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import type { Filter } from './filter-chip.tsx';
import { GamesKinds } from './games-kinds.tsx';
import type { Kind } from './games-kinds.tsx';
import { GamesSearch } from './games-search.tsx';
import { GamesShowing } from './games-showing.tsx';
import styles from './games-tools.module.css';

type View = 'list' | 'tiles';

type Around = Omit<GamesToolsProperties, 'onKind' | 'onSearch' | 'onUnfilter' | 'onView'> & {
  /** The filters in force, one chip for each. */
  readonly chips: readonly Filter[];
  /** The kind that is shown now, by its value. */
  readonly kind: string;
  /** The kinds of a game that can be shown. */
  readonly kinds: readonly Kind[];
  /** Called with the kind that was chosen, so whoever placed the tools shows only games of it. */
  readonly onKind: (value: string) => void;
  /** Called with the filter that was taken away, so whoever placed the tools shows its games again. */
  readonly onUnfilter: (value: string) => void;
  /** Called with the words of the search on each keystroke, so whoever placed the tools filters at once. */
  readonly onSearch: (text: string) => void;
  /** Called with the view that was chosen, so whoever placed the tools shows the games in it. */
  readonly onView: (view: View) => void;
  /** How the games are shown now. */
  readonly view: View;
};

const GamesTools = (given: Around): JSX.Element => {
  const {
    chips,
    kind,
    kinds,
    onClear,
    onFilters,
    onHost,
    onKind,
    onSearch,
    onSort,
    onUnfilter,
    onView,
    search,
    shown,
    sort,
    total,
    view,
  } = given;
  const count = filled(texts['menu/games-shown'], { shown, total });
  const filters = chips.length === 0 ? texts['menu/filters'] : `${texts['menu/filters']} ${chips.length}`;
  const clearing = chips.length > 0 || (search ?? '') !== '';
  const asList = useCallback((): void => {
    onView('list');
  }, [onView]);
  const asTiles = useCallback((): void => {
    onView('tiles');
  }, [onView]);
  return (
    <div class={styles['frame']}>
      <div class={styles['tools']}>
        <GamesSearch onSearch={onSearch} search={search} />
        <GamesKinds kind={kind} kinds={kinds} onKind={onKind} />
        <Button kind="plain" label={filters} lit={chips.length > 0} onActivate={onFilters} sign="filter" />
        <span class={styles['grow']} />
        <Button kind="quiet" label={filled(texts['menu/sort'], { sort })} onActivate={onSort} />
        <Button kind="quiet" label={texts['menu/as-list']} lit={view === 'list'} onActivate={asList} sign="list" />
        <Button kind="quiet" label={texts['menu/as-tiles']} lit={view === 'tiles'} onActivate={asTiles} sign="tiles" />
        <Button kind="main" label={texts['menu/host-game']} onActivate={onHost} sign="add" />
      </div>
      <GamesShowing chips={chips} clearing={clearing} count={count} onClear={onClear} onUnfilter={onUnfilter} />
    </div>
  );
};

export { GamesTools };
export type { Filter } from './filter-chip.tsx';
export type { Kind } from './games-kinds.tsx';
export type { View };
