// MapInfo: what is known of the map, as one control, and beside it what the host changes of it.
import { h } from 'preact';
import type { JSX } from 'preact';
import { first } from '#generated/components/data-display/map-info.ts';
import type { MapInfoProperties } from '#generated/components/data-display/map-info.ts';
import { MapFacts } from './map-facts.tsx';
import styles from './map-info.module.css';
import { MapTools } from './map-tools.tsx';

const MapInfo = (given: MapInfoProperties): JSX.Element => {
  const { room = first.room, still = first.still } = given;
  return (
    <div class={styles['frame']} data-room={room} data-still={still || undefined}>
      {h(MapFacts, given)}
      {!still && h(MapTools, given)}
    </div>
  );
};

export { MapInfo };
