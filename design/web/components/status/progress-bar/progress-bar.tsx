// ProgressBar: how much of some work is done, as the browser's own bar, or a piece going to and fro where nobody can tell.
import type { JSX } from 'preact';
import type { ProgressBarProperties } from '#generated/components/status/progress-bar.ts';
import styles from './progress-bar.module.css';

const WHOLE = 100;

const ProgressBar = ({ label, percent }: ProgressBarProperties): JSX.Element => (
  <span class={styles['frame']}>
    <progress aria-label={label} class={styles['bar']} max={WHOLE} value={percent} />
    {percent === undefined && (
      <span class={styles['run']}>
        <span class={styles['piece']} />
      </span>
    )}
  </span>
);

export { ProgressBar };
