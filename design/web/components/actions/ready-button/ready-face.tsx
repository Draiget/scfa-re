// The box of the tick and the word beside it. The button shows it twice, dark and lit, in the very same place.
import type { JSX } from 'preact';
import { Tick } from '#parts/components/selection/tick/tick.tsx';
import styles from './ready-button.module.css';

interface Face {
  readonly label: string;
  readonly look: 'dark' | 'lit';
  readonly ready: boolean;
}

const unanswered = (): void => {
  // The button around the box answers.
};

/** What is not read out, for the button has the same name. */
const ReadyFace = ({ label, look, ready }: Face): JSX.Element => (
  <span
    aria-hidden="true"
    class={look === 'lit' ? `${styles['face'] ?? ''} ${styles['lamp'] ?? ''}` : styles['face']}
    data-light={look === 'lit' || undefined}
  >
    <Tick label={label} look={ready ? 'lit' : look} on={ready} onToggle={unanswered} still />
    <span class={styles['word']}>{label}</span>
  </span>
);

export { ReadyFace };
