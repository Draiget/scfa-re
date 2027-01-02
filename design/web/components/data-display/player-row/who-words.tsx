// WhoWords: the name, and after it the flag, the sign of a friend and the notes. Only the name gives way to them.
import type { JSX } from 'preact';
import { first } from '#generated/components/data-display/player-row.ts';
import type { PlayerRowProperties } from '#generated/components/data-display/player-row.ts';
import { texts } from '#generated/foundations/values.ts';
import { Flag } from '#parts/primitives/graphics/flag/flag.tsx';
import { Icon } from '#parts/primitives/graphics/icon/icon.tsx';
import { Extras } from './extras.tsx';
import styles from './player-row.module.css';

interface Around extends Pick<PlayerRowProperties, 'bonus' | 'friend' | 'holder' | 'land'> {
  readonly clan: string | undefined;
  readonly name: string;
  readonly notes: readonly string[];
}

const WhoWords = ({ bonus, clan, friend = first.friend, holder, land, name, notes }: Around): JSX.Element => (
  <span class={styles['words']}>
    <span class={styles['name']} title={name}>
      {name}
    </span>
    {holder !== 'computer' && <span class={styles['flagplace']}>{land !== undefined && <Flag land={land} />}</span>}
    {friend && (
      <span class={styles['friend']} title={texts['lines/friend']}>
        <Icon sign="player" size="small" />
      </span>
    )}
    <Extras bonus={bonus} clan={clan} notes={notes} />
  </span>
);

export { WhoWords };
