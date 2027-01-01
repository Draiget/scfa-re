// GameRow: one custom game in the list. Whoever places it gives it the picture of the map and the tags of the game;
// The line itself answers to a press anywhere on it.
import type { JSX, VNode } from 'preact';
import { useMemo } from 'preact/hooks';
import { first } from '#generated/components/data-display/game-row.ts';
import type { GameRowProperties } from '#generated/components/data-display/game-row.ts';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import { GameTags } from '#parts/components/status/game-tags/game-tags.tsx';
import { GameColumns } from '#parts/components/data-display/game-captions/game-columns.tsx';
import type { Cells } from '#parts/components/data-display/game-captions/game-columns.tsx';
import styles from './game-row.module.css';

interface Around extends GameRowProperties {
  /** The picture of the map. Its place stands where a game has none to show yet. */
  readonly picture?: VNode;
}

const cellsOf = ({
  age,
  clientServer = first.clientServer,
  featured,
  friend = first.friend,
  host,
  locked = first.locked,
  map,
  maximum,
  mean,
  modCount,
  modName,
  picture,
  rating,
  seated,
  title,
}: Around): Cells => ({
  age: (
    <span class={`${styles['cell']} ${styles['age']}`} title={age}>
      {age}
    </span>
  ),
  mean: (
    <span class={`${styles['cell']} ${styles['mean']}`} title={mean}>
      {mean}
    </span>
  ),
  name: (
    <span class={`${styles['cell']} ${styles['name']}`}>
      <span class={styles['title']} title={title}>
        {title}
      </span>
      <span class={styles['note']} title={`${host}, ${map}`}>
        {`${host}, ${map}`}
      </span>
    </span>
  ),
  picture: <span class={`${styles['cell']} ${styles['picture']}`}>{picture}</span>,
  players: (
    <span class={`${styles['cell']} ${styles['players']}`} title={`${String(seated)}/${String(maximum)}`}>
      <b>{seated}</b>
      {`/${maximum}`}
    </span>
  ),
  rating: (
    <span class={`${styles['cell']} ${styles['rating']}`} title={rating}>
      {rating}
    </span>
  ),
  tags: (
    <span class={`${styles['cell']} ${styles['tags']}`}>
      <GameTags
        clientServer={clientServer}
        featured={featured}
        friend={friend}
        locked={locked}
        modCount={modCount}
        modName={modName}
      />
    </span>
  ),
});

const GameRow = (given: Around): JSX.Element => {
  const { chosen = first.chosen, full = first.full, onChoose, outside = first.outside, room } = given;
  const marks = useMemo(
    () => ({
      'aria-pressed': String(chosen),
      'data-chosen': chosen || undefined,
      'data-full': full || undefined,
      'data-outside': outside || undefined,
    }),
    [chosen, full, outside],
  );
  const cells: Cells = useMemo(() => cellsOf(given), [given]);
  return (
    <Pressable
      class={styles['frame']}
      label={`${given.title}, ${given.host}, ${given.map}`}
      lit={chosen}
      marks={marks}
      onActivate={onChoose}
    >
      <GameColumns cells={cells} room={room} />
    </Pressable>
  );
};

export { GameRow };
