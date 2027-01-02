// GroundWaves: the sea. It is drawn, so that the waves are as high in a tile of each size.
import type { JSX } from 'preact';
import { useId } from 'preact/hooks';
import styles from './unit-tile.module.css';

/** How high a wave is, and how far the next one lies below it. */
const WAVE = 2;
const WAVES_APART = 5;

const GroundWaves = (): JSX.Element => {
  const id = useId();
  return (
    <svg class={styles['waves']} height="40%" width="100%" y="60%">
      <pattern height={WAVES_APART} id={id} patternUnits="userSpaceOnUse" width={WAVES_APART}>
        <rect class={styles['dark']} height={WAVES_APART} width={WAVES_APART} />
        <rect class={styles['wave']} height={WAVE} width={WAVES_APART} />
      </pattern>
      <rect fill={`url(#${id})`} height="100%" width="100%" />
    </svg>
  );
};

export { GroundWaves };
