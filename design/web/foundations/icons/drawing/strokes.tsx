// The paths of a drawing alone, for a place inside another drawing.
import type { JSX } from 'preact';
import type { Drawn } from './drawing.tsx';
import styles from './drawing.module.css';

interface StrokesProperties {
  readonly drawn: Drawn;
}

const Strokes = ({ drawn: { areas, lines } }: StrokesProperties): JSX.Element => (
  <>
    {areas.map((path) => (
      <path class={styles['area']} d={path} key={path} />
    ))}
    {lines.map((path) => (
      <path class={styles['line']} d={path} key={path} />
    ))}
  </>
);

export { Strokes };
