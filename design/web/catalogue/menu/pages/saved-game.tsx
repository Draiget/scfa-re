// One saved skirmish: the picture of its map, its name, who plays, when it was saved and how long it was played.
import type { JSX } from 'preact';
import { CardPicture } from '#catalogue/menu/card-picture.tsx';
import type { DemoMap } from '#catalogue/rooms/demo-maps.ts';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import styles from './saved-games.module.css';

interface Around {
  readonly map: DemoMap | undefined;
  readonly onGoOn: () => void;
  readonly saved: Readonly<Record<'name' | 'played' | 'players' | 'when', string>>;
}

const SavedGame = ({ map, onGoOn, saved }: Around): JSX.Element => {
  const { name, played, players, when } = saved;
  return (
    <Pressable class={styles['save']} label={`${name}, ${when}`} onActivate={onGoOn}>
      <span class={styles['picture']}>{map && <CardPicture address={map.smallPicture} />}</span>
      <span class={styles['words']}>
        <b>{name}</b>
        <span class={styles['note']}>{`${map?.name ?? ''}, ${players}`}</span>
        <span class={styles['note']}>{`${when}, played ${played}`}</span>
      </span>
    </Pressable>
  );
};

export { SavedGame };
