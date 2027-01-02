// MapCorner: the metal at one corner of a map, with its light. Each is the upper left one, mirrored.
import type { JSX } from 'preact';
import { icons } from '#generated/foundations/icons.ts';
import { Strokes } from '#parts/foundations/icons/drawing/strokes.tsx';
import styles from './map-picture.module.css';

interface CornerProperties {
  /** How the upper left corner is mirrored. */
  readonly turn: string;
  readonly x: string;
  readonly y: string;
}

const MapCorner = ({ turn, x, y }: CornerProperties): JSX.Element => (
  <svg class={styles['corner']} x={x} y={y}>
    <g transform={turn}>
      <Strokes drawn={icons.motif.bracket} />
    </g>
    <g class={styles['lamp']} transform={turn}>
      <Strokes drawn={icons.motif['bracket-lamp']} />
    </g>
  </svg>
);

export { MapCorner };
