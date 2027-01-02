// FilterChoiceRow: one filter of the list of games, its tick and its words in one row.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import { Tick } from '#parts/components/selection/tick/tick.tsx';
import type { FilterChoice, FilterId } from './filter-choice.ts';
import styles from './filter-panel.module.css';

interface Around {
  /** The filter, and whether it is in force. */
  readonly filter: FilterChoice;
  /** Called with the filter changed, so whoever placed it sets that filter. */
  readonly onToggle: (id: FilterId) => void;
  /** The words of the filter. */
  readonly words: string;
}

const FilterChoiceRow = ({ filter, onToggle, words }: Around): JSX.Element => {
  const toggle = useCallback((): void => {
    onToggle(filter.id);
  }, [onToggle, filter.id]);
  return (
    <div class={styles['choice']}>
      <Tick label={words} on={filter.on} onToggle={toggle} />
      <span class={styles['words']} title={words}>
        {words}
      </span>
    </div>
  );
};

export { FilterChoiceRow };
