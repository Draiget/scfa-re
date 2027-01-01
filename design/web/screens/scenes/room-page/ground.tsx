// The ground of the page: light from above, the armour of the player's faction, and its sign, large and faint.
import type { JSX } from 'preact';
import { icons } from '#generated/foundations/icons.ts';
import type { RoomPageProperties } from '#generated/screens/scenes/room-page.ts';
import { Drawing } from '#drawing';
import { Tiles } from '#parts/foundations/icons/drawing/tiles.tsx';
import styles from './room-page.module.css';

const Ground = ({ faction }: Pick<RoomPageProperties, 'faction'>): JSX.Element => (
  <div class={styles['ground']}>
    {faction !== undefined && (
      <>
        <Tiles class={styles['motif']} drawn={icons.motif[faction]} />
        <Drawing class={styles['emblem']} drawn={icons.faction[faction]} />
      </>
    )}
  </div>
);

export { Ground };
