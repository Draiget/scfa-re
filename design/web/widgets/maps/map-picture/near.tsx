// Near: what lies on the map, when the map is magnified and moved inside its square. Only one layer grows; what stands on
// A share of it moves with it and keeps its size. The layer is moved by a foreignObject: Safari leaves out the place of an
// Svg inside an svg for all HTML in it that is softened or positioned, and the picture parted from its signs.
import type { ComponentChild, JSX } from 'preact';
import styles from './map-picture.module.css';
import type { SeenPart } from './seen-part.ts';
import { shareOf } from '#parts/components/data-display/map-sketch/share-of.ts';

interface Around {
  readonly children: ComponentChild;
  readonly view: SeenPart;
}

const Near = ({ children, view: { scale, x, y } }: Around): JSX.Element => (
  <foreignObject class={styles['near']} height={shareOf(scale)} width={shareOf(scale)} x={shareOf(x)} y={shareOf(y)}>
    <svg class={styles['land']}>{children}</svg>
  </foreignObject>
);

export { Near };
