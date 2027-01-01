// GamesShowing: how many games are shown, the chips of the filters in force, and the clearing of them all.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { FilterChip } from './filter-chip.tsx';
import type { Filter } from './filter-chip.tsx';
import styles from './games-tools.module.css';

interface Around {
  /** The filters in force, one chip for each. */
  readonly chips: readonly Filter[];
  /** Something stands to clear: a filter in force, or words in the search. */
  readonly clearing: boolean;
  /** How many games are shown of how many there are, in one sentence. */
  readonly count: string;
  /** Called when the clearing is pressed, so whoever placed the tools clears filters and search. */
  readonly onClear: () => void;
  /** Called with the filter that was taken away, so whoever placed the tools shows its games again. */
  readonly onUnfilter: (value: string) => void;
}

const GamesShowing = ({ chips, clearing, count, onClear, onUnfilter }: Around): JSX.Element => (
  <div class={styles['showing']}>
    <span class={styles['count']} title={count}>
      {count}
    </span>
    <span class={styles['chips']}>
      {chips.map((chip) => (
        <FilterChip chip={chip} key={chip.value} onUnfilter={onUnfilter} />
      ))}
    </span>
    {clearing && <Button kind="quiet" label={texts['menu/clear-all']} onActivate={onClear} size="small" />}
  </div>
);

export { GamesShowing };
