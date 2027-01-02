// FactionShare: how many units of a faction are banned, as a number and as a part of a bar.
import type { JSX } from 'preact';
import { FACTIONS, FACTION_NAMES } from '#parts/foundations/bans/names.ts';
import type { Faction } from '#parts/foundations/bans/names.ts';
import { FactionSign } from '#parts/primitives/graphics/faction-sign/faction-sign.tsx';
import styles from './ban-tally.module.css';

const WHOLE = 100;

interface Given {
  readonly count: number;
  readonly faction: Faction;
  /** How many units the faction has. */
  readonly units: number;
}

const FactionShare = ({ count, faction, units }: Given): JSX.Element => (
  <span class={styles['share']} data-faction={faction}>
    <span class={styles['faction']}>
      <FactionSign faction={faction} label={FACTION_NAMES[FACTIONS.indexOf(faction)]} />
    </span>
    <b class={styles['number']}>{count}</b>
    <svg aria-hidden="true" class={styles['rail']}>
      <rect class={styles['banned']} height="100%" width={`${String((count / Math.max(1, units)) * WHOLE)}%`} />
    </svg>
  </span>
);

export { FactionShare };
