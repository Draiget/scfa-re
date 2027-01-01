// SortableCaption: a caption that can be sorted by, with its arrow before its word outside the name column.
import type { JSX } from 'preact';
import { useCallback, useMemo } from 'preact/hooks';
import { Icon } from '#parts/primitives/graphics/icon/icon.tsx';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import styles from './game-captions.module.css';

interface Sortable {
  /** Whether the list stands sorted by this column. */
  readonly active: boolean;
  /** Whether it stands sorted from the largest down. */
  readonly down: boolean;
  /** Whether the arrow stands before the word, as in every column but the name. */
  readonly leading: boolean;
  /** The name of the column. */
  readonly label: string;
  /** Called with the column, so whoever placed the captions sorts the list by it. */
  readonly onSort: (column: string) => void;
  /** What whoever hears the sort is told: the column. */
  readonly sortBy: string;
}

const SortableCaption = ({ active, down, leading, label, onSort, sortBy }: Sortable): JSX.Element => {
  const marks = useMemo(() => ({ 'aria-pressed': String(active) }), [active]);
  const sort = useCallback((): void => {
    onSort(sortBy);
  }, [onSort, sortBy]);
  const arrow = `${styles['arrow'] ?? ''}${active ? ` ${down ? (styles['down'] ?? '') : (styles['up'] ?? '')}` : ''}`;
  const sign = (
    <span class={arrow}>
      <Icon sign="down" size="small" />
    </span>
  );
  const word = (
    <span class={styles['word']} title={label}>
      {label}
    </span>
  );
  return (
    <Pressable class={styles['pressed']} label={label} lit={active} marks={marks} onActivate={sort} tip={label}>
      {leading ? sign : word}
      {leading ? word : sign}
    </Pressable>
  );
};

export { SortableCaption };
