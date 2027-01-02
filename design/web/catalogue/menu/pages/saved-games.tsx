// The saved skirmishes: each one goes on in its room.
import type { JSX } from 'preact';
import { openSkirmish } from '#catalogue/go-to.ts';
import { MAPS } from '#catalogue/rooms/demo-maps.ts';
import { SavedGame } from './saved-game.tsx';
import styles from './saved-games.module.css';

const SAVED = [
  { name: 'Before the big push', played: '1:12:05', players: '4v4, against AI', when: 'Today, 21:40' },
  { name: 'Saved by itself', played: '0:57:30', players: '4v4, against AI', when: 'Today, 21:25' },
  { name: 'Seraphim rush, the third try', played: '0:48:11', players: '3v3, with friends', when: 'Yesterday, 23:02' },
] as const;

const ALL_MAPS = [...MAPS.values()];

const SavedGames = (): JSX.Element => (
  <div class={styles['saved']}>
    {SAVED.map((saved, index) => (
      <SavedGame key={saved.name} map={ALL_MAPS[index]} onGoOn={openSkirmish} saved={saved} />
    ))}
  </div>
);

export { SavedGames };
