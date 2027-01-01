// Value: what is set now, in the words of RuleRow. Where it differs from the usual, it stands in the warning colour.
import type { JSX } from 'preact';
import styles from './rule-row.module.css';

interface Around {
  /** What stands after the short state, on the same line. */
  readonly more?: string | undefined;
  /** How much is set now, in a few words. */
  readonly text: string;
}

const Value = ({ more, text }: Around): JSX.Element => (
  <span class={styles['value']}>
    <span class={styles['state']}>{text}</span>
    {more !== undefined && (
      <span class={styles['rest']}>
        <span class={styles['more']}>{more}</span>
      </span>
    )}
  </span>
);

export { Value };
