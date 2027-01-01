// HostMapWords: the name of the map and its size and places, under its picture.
import type { JSX } from 'preact';
import styles from './host-window.module.css';

interface Around {
  /** The side of the map and its places, in one sentence. */
  readonly mapLine: string;
  /** The name of the map. */
  readonly mapName: string;
}

const HostMapWords = ({ mapLine, mapName }: Around): JSX.Element => (
  <span class={styles['map-words']}>
    <span class={styles['map-name']} title={mapName}>
      {mapName}
    </span>
    <span class={styles['map-note']} title={mapLine}>
      {mapLine}
    </span>
  </span>
);

export { HostMapWords };
