// Count: the number of deposits of one kind on a map, with their sign and their name.
import type { JSX } from 'preact';
import { first } from '#generated/components/status/count.ts';
import type { CountProperties } from '#generated/components/status/count.ts';
import { icons } from '#generated/foundations/icons.ts';
import { texts } from '#generated/foundations/values.ts';
import { Drawing } from '#drawing';
import styles from './count.module.css';

const Count = ({ count, kind = first.kind }: CountProperties): JSX.Element => (
  <span class={styles['frame']} data-kind={kind} title={texts[`players/${kind}-deposits`]}>
    <Drawing class={styles['sign']} drawn={icons.resources[kind]} />
    <span class={styles['number']}>{count}</span>
    <span class={styles['word']}>{texts[`players/${kind}`]}</span>
  </span>
);

export { Count };
