// ButtonWords: what a button does, how many there are of it, and under it a note in smaller words, where it has one.
import type { JSX } from 'preact';
import styles from './button.module.css';

interface Words {
  readonly count: number | undefined;
  readonly label?: string | undefined;
  readonly note?: string | undefined;
}

const ButtonWords = ({ count, label, note }: Words): JSX.Element => (
  <span class={styles['words']}>
    <span class={styles['label']}>
      {label}
      {count !== undefined && <span class={styles['count']}>{count}</span>}
    </span>
    {note !== undefined && <span class={styles['note']}>{note}</span>}
  </span>
);

export { ButtonWords };
