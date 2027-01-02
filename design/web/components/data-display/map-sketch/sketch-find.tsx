// SketchFind: the sign of one deposit, with its middle on its point. It keeps its size, however large the map is drawn.
import type { JSX } from 'preact';
import { icons } from '#generated/foundations/icons.ts';
import { Drawing } from '#drawing';
import { shareOf } from './share-of.ts';
import styles from './map-sketch.module.css';

/** One deposit, where it lies on the map. */
interface Find {
  readonly kind: 'mass' | 'hydrocarbon';
  /** Across the picture, from its left edge: 0 is the edge, 1 the far edge. */
  readonly x: number;
  /** Down the picture, from its upper edge: 0 is the edge, 1 the far edge. */
  readonly y: number;
}

const SketchFind = ({ kind, x, y }: Find): JSX.Element => (
  <foreignObject class={styles['mark']} height="1" width="1" x={shareOf(x)} y={shareOf(y)}>
    <div class={styles['point']}>
      <Drawing class={kind === 'mass' ? styles['mass'] : styles['hydrocarbon']} drawn={icons.resources[kind]} />
    </div>
  </foreignObject>
);

export { SketchFind };
export type { Find };
