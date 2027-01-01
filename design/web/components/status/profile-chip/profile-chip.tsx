// ProfileChip: the player at this computer, at the right of the top bar. The whole chip is pressed as one.
import type { JSX } from 'preact';
import type { ProfileChipProperties } from '#generated/components/status/profile-chip.ts';
import { icons } from '#generated/foundations/icons.ts';
import { texts } from '#generated/foundations/values.ts';
import { Drawing } from '#drawing';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import styles from './profile-chip.module.css';

const ProfileChip = ({ name, onAccount, rating }: ProfileChipProperties): JSX.Element => {
  const note = rating === undefined ? texts['menu/not-signed-in'] : filled(texts['menu/rating'], { rating });
  return (
    <Pressable class={styles['frame']} label={`${name}, ${note}`} onActivate={onAccount} tip={texts['menu/account']}>
      <span aria-hidden="true" class={styles['face']}>
        {name.charAt(0).toUpperCase()}
      </span>
      <span class={styles['words']}>
        <span class={styles['name']} title={name}>
          {name}
        </span>
        <span class={styles['note']} title={note}>
          {note}
        </span>
      </span>
      <Drawing class={styles['chevron']} drawn={icons.action.down} />
    </Pressable>
  );
};

export { ProfileChip };
