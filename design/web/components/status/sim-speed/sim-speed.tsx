// SimSpeed: how fast the computer of a player computes the game, by four bars and a word.
import type { JSX } from 'preact';
import { first } from '#generated/components/status/sim-speed.ts';
import type { SimSpeedProperties } from '#generated/components/status/sim-speed.ts';
import { texts } from '#generated/foundations/values.ts';
import styles from './sim-speed.module.css';

const BARS = ['first', 'second', 'third', 'last'] as const;
const LIT = { carried: 0, dips: 2, fast: BARS.length, good: BARS.length - 1, slow: 1, testing: 0, unknown: 0 } as const;

const SimSpeed = ({ speed = first.speed, words = first.words }: SimSpeedProperties): JSX.Element => {
  const word = texts[`speeds/${speed}`];
  return (
    <span class={styles['frame']} data-speed={speed} data-words={words}>
      <span aria-hidden="true" class={styles['bars']}>
        {BARS.map((bar, index) => (
          <span class={`${styles[bar] ?? ''} ${(index < LIT[speed] ? styles['lit'] : undefined) ?? ''}`} key={bar} />
        ))}
      </span>
      <span class={styles['word']}>{word}</span>
    </span>
  );
};

export { SimSpeed };
