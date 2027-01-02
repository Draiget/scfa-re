// MenuProfile: the player at this computer, by the first letter of the name, the name and its note.
import type { JSX } from 'preact';
import { icons } from '#generated/foundations/icons.ts';
import { texts } from '#generated/foundations/values.ts';
import { Drawing } from '#drawing';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import styles from './menu-bar.module.css';

interface Around {
  /** The name of the player at this computer. */
  readonly name: string;
  /** The note under the name: the rating, or that nobody is signed in yet. Empty: no note stands. */
  readonly note: string;
  /** Called when the profile is pressed, so whoever placed the bar shows the account. */
  readonly onAccount: () => void;
}

const MenuProfile = ({ name, note, onAccount }: Around): JSX.Element => (
  <Pressable
    class={styles['profile']}
    label={note === '' ? name : `${name}, ${note}`}
    onActivate={onAccount}
    tip={texts['menu/account']}
  >
    <span aria-hidden="true" class={styles['face']}>
      {name.slice(0, 1).toUpperCase()}
    </span>
    <span class={styles['profile-words']}>
      <span class={styles['profile-name']} title={name}>
        {name}
      </span>
      <span class={styles['profile-note']} title={note === '' ? undefined : note}>
        {note}
      </span>
    </span>
    <Drawing class={styles['chevron']} drawn={icons.action.down} />
  </Pressable>
);

export { MenuProfile };
