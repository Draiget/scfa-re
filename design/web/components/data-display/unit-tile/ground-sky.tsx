// GroundSky: a bright sky, darker towards the edges of the tile.
import type { JSX } from 'preact';
import { useId } from 'preact/hooks';
import styles from './unit-tile.module.css';

const GroundSky = (): JSX.Element => {
  const id = useId();
  return (
    <>
      <radialGradient cx="0.5" cy="0" gradientTransform="translate(-0.1 0) scale(1.2 0.85)" id={id} r="1">
        <stop class={styles['near']} offset="0" stop-color="currentColor" />
        <stop class={styles['far']} offset="1" stop-color="currentColor" />
      </radialGradient>
      <rect fill={`url(#${id})`} height="100%" width="100%" />
    </>
  );
};

export { GroundSky };
