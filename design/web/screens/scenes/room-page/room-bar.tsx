// The bar over the whole width of a low, tall or square screen: the ways out, and the foot. A flat or tall one has the parts
// To choose from between them.
import type { JSX, VNode } from 'preact';
import type { RoomPageProperties } from '#generated/screens/scenes/room-page.ts';
import styles from './room-page.module.css';

type Part = NonNullable<RoomPageProperties['part']>;

interface Around {
  readonly children?: VNode | undefined;
  readonly foot: VNode;
  /** A page lies over the room: nothing here takes a press or a key. */
  readonly inert: boolean;
  readonly ways: VNode;
}

const RoomBar = ({ children, foot, inert, ways }: Around): JSX.Element => (
  <div class={styles['bar']} inert={inert}>
    {ways}
    {children}
    <div class={styles['about']}>{foot}</div>
  </div>
);

export { RoomBar };
export type { Part };
