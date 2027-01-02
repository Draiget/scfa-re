// Ticks: what the maps are narrowed by with a yes or a no, under a line of their own.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { Tick } from '#parts/components/selection/tick/tick.tsx';
import styles from './map-filters.module.css';

interface Around {
  /** Only maps with marks for AI are left. */
  readonly ai: boolean;
  /** Older versions of the maps are left too. */
  readonly older: boolean;
  /** Called when maps with marks for AI alone are asked for, or taken back. */
  readonly onAi: () => void;
  /** Called when older versions too are asked for, or taken back. */
  readonly onOlder: () => void;
}

const Ticks = ({ ai, older, onAi, onOlder }: Around): JSX.Element => (
  <span class={styles['ticks']}>
    <span class={styles['cell']}>
      <Tick label={texts['maps/only-ai']} on={ai} onToggle={onAi} />
      <span class={styles['words']} title={texts['maps/only-ai']}>
        {texts['maps/only-ai']}
      </span>
    </span>
    <span class={styles['cell']}>
      <Tick label={texts['maps/older']} on={older} onToggle={onOlder} />
      <span class={styles['words']} title={texts['maps/older']}>
        {texts['maps/older']}
      </span>
    </span>
  </span>
);

export { Ticks };
