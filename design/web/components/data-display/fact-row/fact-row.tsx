// FactRow: one fact, a caption and its value. The caption column is the same for every row.
import type { JSX } from 'preact';
import type { FactRowProperties } from '#generated/components/data-display/fact-row.ts';
import styles from './fact-row.module.css';

const FactRow = ({ caption, value }: FactRowProperties): JSX.Element => (
  <span class={styles['frame']}>
    <span class={styles['caption']} title={caption}>
      {caption}
    </span>
    <span class={styles['value']} title={value}>
      {value}
    </span>
  </span>
);

export { FactRow };
