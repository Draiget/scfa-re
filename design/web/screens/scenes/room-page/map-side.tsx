// MapSide: the column of the map with what stands below it, and the page that lies over both while one is open.
import type { JSX, VNode } from 'preact';
import styles from './room-page.module.css';

interface Around {
  readonly about: VNode;
  /** A page over this column. Nothing under it takes a press or a key. */
  readonly beside: VNode | undefined;
  /** What stands below the line of the map on a square screen. */
  readonly children?: VNode | false;
  /** A page lies over the whole room. */
  readonly inert: boolean;
  readonly picture: VNode;
  /** The ways out of the room, where no bar has them. */
  readonly ways: VNode | undefined;
}

const MapSide = ({ about, beside, children, inert, picture, ways }: Around): JSX.Element => {
  const isCovered = beside !== undefined;
  return (
    <div class={styles['side']} inert={inert}>
      <div class={styles['picture']} inert={isCovered}>
        <div class={styles['fitted']}>{picture}</div>
      </div>
      <div class={styles['below']} inert={isCovered}>
        {ways}
        <div class={styles['about']}>{about}</div>
      </div>
      {children}
      {beside}
    </div>
  );
};

export { MapSide };
