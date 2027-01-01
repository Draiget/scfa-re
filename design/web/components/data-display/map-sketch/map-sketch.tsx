// MapSketch: the picture of a map, its deposits and the numbers of its places.
import type { JSX } from 'preact';
import { first } from '#generated/components/data-display/map-sketch.ts';
import type { MapSketchProperties } from '#generated/components/data-display/map-sketch.ts';
import { SketchFind } from './sketch-find.tsx';
import type { Find } from './sketch-find.tsx';
import { SketchStart } from './sketch-start.tsx';
import type { Spot } from './sketch-start.tsx';
import styles from './map-sketch.module.css';

interface Around extends MapSketchProperties {
  readonly finds: readonly Find[];
  /** The address of the picture. */
  readonly picture: string;
  /** Where the player of each place begins, in the order of the places. */
  readonly starts: readonly Spot[];
}

const MapSketch = ({ finds, picture, size = first.size, starts }: Around): JSX.Element => (
  <span aria-hidden="true" class={styles['frame']} data-size={size}>
    <img alt="" class={styles['picture']} decoding="async" draggable={false} src={picture} />
    <svg class={styles['marks']}>
      {finds.map(({ kind, x, y }) => (
        <SketchFind key={`${kind}-${String(x)}-${String(y)}`} kind={kind} x={x} y={y} />
      ))}
    </svg>
    <svg class={styles['marks']} viewBox="0 0 1000 1000">
      {starts.map(({ x, y }, index) => (
        <SketchStart key={`${String(x)}-${String(y)}`} place={index + 1} x={x} y={y} />
      ))}
    </svg>
  </span>
);

export { MapSketch };
export type { Find } from './sketch-find.tsx';
export type { Spot } from './sketch-start.tsx';
