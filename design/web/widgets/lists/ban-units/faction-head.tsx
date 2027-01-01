// FactionHead: a faction, with how much of it is banned. A press bans the whole faction.
import type { JSX } from 'preact';
import { useCallback, useMemo } from 'preact/hooks';
import { texts } from '#generated/foundations/values.ts';
import { FACTION_KEYS } from '#parts/foundations/bans/bans.ts';
import { FACTIONS, FACTION_NAMES } from '#parts/foundations/bans/names.ts';
import type { Faction } from '#parts/foundations/bans/names.ts';
import { filled } from '#parts/foundations/words/words.ts';
import { FactionSign } from '#parts/primitives/graphics/faction-sign/faction-sign.tsx';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import styles from './ban-units.module.css';

interface Given {
  /** How many of its units are banned. */
  readonly banned: number;
  /** The faction is banned as a whole. */
  readonly chosen: boolean;
  readonly faction: Faction;
  readonly onBan: (key: string) => void;
  readonly units: number;
}

const FactionHead = ({ banned, chosen, faction, onBan, units }: Given): JSX.Element => {
  const at = FACTIONS.indexOf(faction);
  const key = FACTION_KEYS[at] ?? '';
  const name = FACTION_NAMES[at] ?? '';
  const says =
    banned === 0
      ? filled(texts['restrictions/faction-units-count'], { units })
      : filled(texts['restrictions/faction-banned-count'], { banned, units });
  const marks = useMemo(
    () => ({ 'aria-pressed': String(chosen), 'data-faction': faction, 'data-preset': key }),
    [chosen, faction, key],
  );
  const choose = useCallback((): void => {
    onBan(key);
  }, [key, onBan]);
  return (
    <Pressable class={styles['head']} label={`${name}, ${says}`} lit={chosen} marks={marks} onActivate={choose}>
      <span class={styles['light']} />
      <span class={styles['sign']}>
        <FactionSign faction={faction} />
      </span>
      <span class={styles['words']}>
        <b class={styles['name']}>{name}</b>
        <small class={styles['says']}>{says}</small>
      </span>
    </Pressable>
  );
};

export { FactionHead };
