// GameCard: a game as a tile. It is pressed everywhere on it, and stays one tile in every state.
import type { JSX, VNode } from 'preact';
import { useMemo } from 'preact/hooks';
import { first } from '#generated/components/data-display/game-card.ts';
import type { GameCardProperties } from '#generated/components/data-display/game-card.ts';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import { GameCardTags } from './game-card-tags.tsx';
import styles from './game-card.module.css';

interface Around extends GameCardProperties {
  /** The picture of the map. Its place stands also before the picture has come. */
  readonly picture?: VNode;
}

const GameCard = ({
  clientServer = first.clientServer,
  featured,
  friend = first.friend,
  full = first.full,
  host,
  lit = first.lit,
  locked = first.locked,
  mapName,
  modCount,
  modName,
  onChoose,
  picture,
  places,
  seated,
  still = first.still,
  title,
}: Around): JSX.Element => {
  const marks = useMemo(() => ({ 'data-full': full || undefined }), [full]);
  const hostLine = `${host}, ${mapName}`;
  return (
    <Pressable
      class={styles['frame']}
      label={`${title}, ${hostLine}`}
      lit={lit}
      marks={marks}
      onActivate={onChoose}
      still={still}
    >
      <span class={styles['picture']}>{picture}</span>
      <span class={styles['words']}>
        <span class={styles['title']} title={title}>
          {title}
        </span>
        <span class={styles['host']} title={hostLine}>
          {hostLine}
        </span>
        <GameCardTags
          clientServer={clientServer}
          featured={featured}
          friend={friend}
          locked={locked}
          modCount={modCount}
          modName={modName}
          places={places}
          seated={seated}
        />
      </span>
    </Pressable>
  );
};

export { GameCard };
