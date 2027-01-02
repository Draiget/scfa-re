// Flag: the country of a player, in three stripes. Left out where the player has no country.
import type { JSX } from 'preact';
import type { FlagProperties } from '#generated/primitives/graphics/flag.ts';
import styles from './flag.module.css';

const Flag = ({ land }: FlagProperties): JSX.Element | false =>
  land !== undefined && (
    <span class={styles['frame']} data-land={land} title={land.toUpperCase()}>
      <span class={styles['first']} />
      <span class={styles['middle']} />
      <span class={styles['last']} />
    </span>
  );

export { Flag };
