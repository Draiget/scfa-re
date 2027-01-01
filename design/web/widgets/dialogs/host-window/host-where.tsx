// HostWhere: where the room runs, and what the chosen place means, in one sentence under it.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { Segments } from '#parts/components/selection/segments/segments.tsx';
import styles from './host-window.module.css';

interface Segment {
  readonly label: string;
  readonly value: string;
}

interface Around {
  /** Called with the place that was chosen, so whoever placed the window sets it. */
  readonly onWhere: (value: string) => void;
  /** What the chosen place means, in one sentence. */
  readonly whereNote: string;
  /** Where the room runs, by its value. */
  readonly whereValue: string;
  /** The places to choose between. */
  readonly whereValues: readonly Segment[];
}

const HostWhere = ({ onWhere, whereNote, whereValue, whereValues }: Around): JSX.Element => (
  <section class={styles['where']}>
    <Segments label={texts['menu-games/where']} onChoose={onWhere} value={whereValue} values={whereValues} />
    <p class={styles['note']} title={whereNote}>
      {whereNote}
    </p>
  </section>
);

export { HostWhere };
