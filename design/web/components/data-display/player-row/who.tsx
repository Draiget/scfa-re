// Who has a place: his name, and after it what belongs to him, so that all names begin in one line.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { first } from '#generated/components/data-display/player-row.ts';
import type { PlayerRowProperties } from '#generated/components/data-display/player-row.ts';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import styles from './player-row.module.css';
import { WhoWords } from './who-words.tsx';

const NO_NOTES: readonly string[] = [];

const notesOf = ({ holder, host, saved }: PlayerRowProperties): readonly string[] => [
  ...(saved === true ? [texts['lines/saved-place']] : []),
  ...(holder === 'own' ? [texts['players/you']] : []),
  ...(host === true ? [texts['players/host']] : []),
];

const Who = (given: PlayerRowProperties): JSX.Element => {
  const { bonus, clan, friend = first.friend, holder = first.holder, land, onAbout, place, room } = given;
  const name = given.name ?? filled(texts['players/place'], { place });
  const notes = notesOf(given);
  const hasRoom = room === 'wide' || room === 'middle';
  const isMan = holder !== 'computer';
  const shownClan = clan === undefined ? undefined : `[${clan}]`;
  return (
    <Pressable
      class={styles['about']}
      label={[shownClan, name, ...notes].filter((word) => word !== undefined).join(', ')}
      onActivate={onAbout}
      still={given.still === true && !isMan}
      tip={isMan ? texts['lines/about'] : texts['lines/another-ai']}
    >
      <span class={styles['who']}>
        <WhoWords
          bonus={bonus}
          clan={shownClan}
          friend={friend}
          holder={holder}
          land={land}
          name={name}
          notes={hasRoom ? notes : NO_NOTES}
        />
      </span>
    </Pressable>
  );
};

export { Who };
