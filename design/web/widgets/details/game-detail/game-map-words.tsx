// GameMapWords: the name of the map and what stands under it, over its picture.
import type { JSX } from 'preact';
import styles from './game-detail.module.css';

interface Around {
  /** What stands under the name of the map. */
  readonly mapInfo?: string | undefined;
  /** The name of the map. */
  readonly mapName?: string | undefined;
}

const GameMapWords = ({ mapInfo, mapName }: Around): JSX.Element => (
  <span class={styles['map-words']}>
    {mapName !== undefined && (
      <span class={styles['map-name']} title={mapName}>
        {mapName}
      </span>
    )}
    {mapInfo !== undefined && (
      <span class={styles['map-info']} title={mapInfo}>
        {mapInfo}
      </span>
    )}
  </span>
);

export { GameMapWords };
