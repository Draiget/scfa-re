// SketchStart: the number of one place in its diamond, drawn in thousandths of the map, so that it grows with it.
import type { JSX } from 'preact';
import styles from './map-sketch.module.css';

/** A point of the map, as shares of its square from the upper left corner. */
interface Spot {
  readonly x: number;
  readonly y: number;
}

interface Around extends Spot {
  /** The number of the place, from 1. */
  readonly place: number;
}

const WHOLE = 1000;
/** How far the sign of a place reaches from its point to each side. */
const REACH = 44;

const SketchStart = ({ place, x, y }: Around): JSX.Element => (
  <g transform={`translate(${String(x * WHOLE)} ${String(y * WHOLE)})`}>
    <path class={styles['diamond']} d="M0-44 44 0 0 44-44 0Z" />
    <foreignObject height={REACH + REACH} width={REACH + REACH} x={-REACH} y={-REACH}>
      <div class={styles['number']}>{place}</div>
    </foreignObject>
  </g>
);

export { SketchStart };
export type { Spot };
