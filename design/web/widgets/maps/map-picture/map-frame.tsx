// The frame around a map: a corner of metal at each of its four, and marks of length at its upper and left edge.
import type { JSX } from 'preact';
import { MapCorner } from './map-corner.tsx';
import styles from './map-picture.module.css';

const FAR = '100%';
/** Each corner is the upper left one, mirrored. */
const CORNERS = [
  { turn: 'scale(1 1)', x: '0%', y: '0%' },
  { turn: 'scale(-1 1)', x: FAR, y: '0%' },
  { turn: 'scale(1 -1)', x: '0%', y: FAR },
  { turn: 'scale(-1 -1)', x: FAR, y: FAR },
] as const;

const PARTS = 20;
const HUNDRED = 100;
/** Where the marks stand, as shares of an edge: none on a corner. */
const MARKS = Array.from({ length: PARTS - 1 }, (_none, index) => `${String(((index + 1) * HUNDRED) / PARTS)}%`);
/** How long a mark is, in the pixels of the screen. */
const LENGTH = 6;

const MapFrame = (): JSX.Element => (
  <svg aria-hidden="true" class={styles['edge']}>
    {MARKS.map((at) => (
      <g class={styles['scale']} key={at}>
        <line x1={at} x2={at} y1="0" y2={LENGTH} />
        <line x1="0" x2={LENGTH} y1={at} y2={at} />
      </g>
    ))}
    {CORNERS.map(({ turn, x, y }) => (
      <MapCorner key={turn} turn={turn} x={x} y={y} />
    ))}
  </svg>
);

export { MapFrame };
