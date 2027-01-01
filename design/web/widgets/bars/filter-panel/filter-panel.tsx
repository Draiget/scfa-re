// FilterPanel: the box and words of each filter of the list of games, the kinds where they have no room beside the
// Search, and at the foot how many games the filters let through.
import type { JSX } from 'preact';
import { useCallback, useMemo } from 'preact/hooks';
import { first } from '#generated/widgets/bars/filter-panel.ts';
import type { FilterPanelProperties } from '#generated/widgets/bars/filter-panel.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { Segments } from '#parts/components/selection/segments/segments.tsx';
import { Window } from '#parts/components/overlays/window/window.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import type { FilterChoice, FilterId, KindChoice, KindId } from './filter-choice.ts';
import { FilterChoiceRow } from './filter-choice-row.tsx';
import styles from './filter-panel.module.css';

interface Around extends Omit<FilterPanelProperties, 'onKind' | 'onToggle'> {
  /** The filters, in their order. */
  readonly filters: readonly FilterChoice[];
  /** The kinds, where they stand in this window. */
  readonly kinds?: readonly KindChoice[] | undefined;
  /** The kind in force, where the kinds stand here. */
  readonly kind?: KindId | undefined;
  /** Called with the kind chosen, so whoever placed it sets that kind. */
  readonly onKind: (value: KindId) => void;
  /** Called with the filter changed, so whoever placed it sets that filter. */
  readonly onToggle: (id: FilterId) => void;
}

/** The words of one filter, by the name it has in the list of games. */
const WORDS: Readonly<Record<FilterId, string>> = {
  fits: texts['menu-games/filter-fits'],
  friends: texts['menu-games/filter-friends'],
  have: texts['menu-games/filter-have'],
  open: texts['menu-games/filter-open'],
  plain: texts['menu-games/filter-plain'],
  unlocked: texts['menu-games/filter-unlocked'],
};

/** The words of one kind of games, by the name it has in the list of games. */
const KIND_WORDS: Readonly<Record<KindId, string>> = {
  all: texts['menu-games/kind-all'],
  'client-server': texts['menu-games/kind-client-server'],
  faf: texts['menu-games/kind-faf'],
};

const FilterPanel = ({
  filters,
  kind,
  kinds,
  onClear,
  onClose,
  onKind,
  onToggle,
  showKinds = first.showKinds,
  shown,
  total,
}: Around): JSX.Element => {
  const chooseKind = useCallback(
    (value: string): void => {
      if (value === 'all' || value === 'faf' || value === 'client-server') {
        onKind(value);
      }
    },
    [onKind],
  );
  const kindValues = useMemo(
    () => (kinds ?? []).map((one) => ({ label: KIND_WORDS[one.value], value: one.value })),
    [kinds],
  );
  const foot = useMemo(() => <Button label={texts['menu/clear-all']} onActivate={onClear} size="small" />, [onClear]);
  return (
    <Window
      foot={foot}
      note={filled(texts['menu/games-shown'], { shown, total })}
      onClose={onClose}
      title={texts['menu/filters']}
    >
      {showKinds && kinds !== undefined && (
        <div class={styles['kinds']}>
          <Segments label={texts['menu/games-kind']} onChoose={chooseKind} value={kind ?? 'all'} values={kindValues} />
        </div>
      )}
      <div class={styles['choices']}>
        {filters.map((filter) => (
          <FilterChoiceRow filter={filter} key={filter.id} onToggle={onToggle} words={WORDS[filter.id]} />
        ))}
      </div>
    </Window>
  );
};

export { FilterPanel };
export type { FilterChoice, FilterId, KindChoice, KindId } from './filter-choice.ts';
