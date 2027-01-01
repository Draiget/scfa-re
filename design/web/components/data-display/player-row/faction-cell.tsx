// FactionCell: the faction of a place by its sign. Who may change it presses it.
import type { JSX } from 'preact';
import { first } from '#generated/components/data-display/player-row.ts';
import type { PlayerRowProperties } from '#generated/components/data-display/player-row.ts';
import { texts } from '#generated/foundations/values.ts';
import { FactionSign } from '#parts/primitives/graphics/faction-sign/faction-sign.tsx';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import styles from './player-row.module.css';

type Around = Pick<PlayerRowProperties, 'faction' | 'onFaction' | 'still'>;

const FactionCell = ({ faction, onFaction, still = first.still }: Around): JSX.Element => {
  const name = texts[`factions/${faction ?? 'random'}`];
  return (
    <Pressable
      class={styles['sign']}
      label={name}
      onActivate={onFaction}
      still={still}
      tip={filled(texts['lines/faction'], { faction: name })}
    >
      <FactionSign faction={faction} label={still ? name : undefined} />
    </Pressable>
  );
};

export { FactionCell };
