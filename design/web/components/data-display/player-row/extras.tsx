// The small words after a name. Those that have no room beside it are not shown.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { filled } from '#parts/foundations/words/words.ts';
import styles from './player-row.module.css';

interface ExtrasProperties {
  readonly bonus: number | undefined;
  readonly clan: string | undefined;
  readonly notes: readonly string[];
}

const Extras = ({ bonus, clan, notes }: ExtrasProperties): JSX.Element => (
  <>
    {clan !== undefined && <span class={styles['clan']}>{clan}</span>}
    {bonus !== undefined && (
      <span class={styles['bonus']} title={texts['lines/bonus-tip']}>
        {filled(texts['lines/bonus'], { bonus })}
      </span>
    )}
    {notes.length > 0 && <span class={styles['note']}>{notes.join(', ')}</span>}
  </>
);

export { Extras };
