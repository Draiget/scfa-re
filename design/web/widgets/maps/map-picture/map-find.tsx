// MapFind: the sign of one deposit. It keeps its size on a map of any size: only its point is a share of the map.
import type { JSX } from 'preact';
import { icons } from '#generated/foundations/icons.ts';
import { Drawing } from '#drawing';
import styles from './map-picture.module.css';
import type { Find } from '#parts/components/data-display/map-sketch/map-sketch.tsx';
import { shareOf } from '#parts/components/data-display/map-sketch/share-of.ts';

const MapFind = ({ kind, x, y }: Find): JSX.Element => (
  <foreignObject class={styles['mark']} height="1" width="1" x={shareOf(x)} y={shareOf(y)}>
    <div class={styles['point']}>
      <Drawing class={kind === 'mass' ? styles['mass'] : styles['hydrocarbon']} drawn={icons.resources[kind]} />
    </div>
  </foreignObject>
);

export { MapFind };
