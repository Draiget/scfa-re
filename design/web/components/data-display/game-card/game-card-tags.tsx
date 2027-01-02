// GameCardTags: how many sit in the room and what is special about the game, in one row of the tile.
import type { JSX } from 'preact';
import { GameTags } from '#parts/components/status/game-tags/game-tags.tsx';
import styles from './game-card.module.css';

interface Around {
  /** A server of this game runs the room, not the lobby. */
  readonly clientServer: boolean;
  /** The featured game, where it is not the usual one. */
  readonly featured?: string | undefined;
  /** A friend of this player is inside. */
  readonly friend: boolean;
  /** The room asks for a password to come in. */
  readonly locked: boolean;
  /** How many mods the room needs. */
  readonly modCount?: number | undefined;
  /** The name of the one mod, where there is exactly one. */
  readonly modName?: string | undefined;
  /** How many places the room has. */
  readonly places: number;
  /** How many sit in the room. */
  readonly seated: number;
}

const GameCardTags = ({
  clientServer,
  featured,
  friend,
  locked,
  modCount,
  modName,
  places,
  seated,
}: Around): JSX.Element => (
  <span class={styles['tags']}>
    <span class={styles['seats']}>{`${seated}/${places}`}</span>
    <GameTags
      clientServer={clientServer}
      featured={featured}
      friend={friend}
      locked={locked}
      modCount={modCount}
      modName={modName}
    />
  </span>
);

export { GameCardTags };
