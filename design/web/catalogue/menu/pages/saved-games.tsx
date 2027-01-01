// The saved skirmishes: each one goes on in its room.
import type { JSX } from 'preact';
import { openSkirmish } from '#catalogue/go-to.ts';
import { MAPS } from '#catalogue/rooms/demo-maps.ts';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import { CardPicture } from '#catalogue/menu/card-picture.tsx';
import styles from './saved-games.module.css';

const SAVED = [
  { name: 'Before the big push', played: '1:12:05', players: '4v4, against AI', when: 'Today, 21:40' },
  { name: 'Saved by itself', played: '0:57:30', players: '4v4, against AI', when: 'Today, 21:25' },
  { name: 'Seraphim rush, the third try', played: '0:48:11', players: '3v3, with friends', when: 'Yesterday, 23:02' },
] as const;

const ALL_MAPS = [...MAPS.values()];

const SavedGames = (): JSX.Element => (
  <div class={styles['saved']}>
    {SAVED.map(({ name, played, players, when }, index) => {
      const map = ALL_MAPS[index];
      return (
        <Pressable class={styles['save']} key={name} label={`${name}, ${when}`} onActivate={openSkirmish}>
          <span class={styles['picture']}>{map && <CardPicture address={map.smallPicture} />}</span>
          <span class={styles['words']}>
            <b>{name}</b>
            <span class={styles['note']}>{`${map?.name ?? ''}, ${players}`}</span>
            <span class={styles['note']}>{`${when}, played ${played}`}</span>
          </span>
        </Pressable>
      );
    })}
  </div>
);

export { SavedGames };
