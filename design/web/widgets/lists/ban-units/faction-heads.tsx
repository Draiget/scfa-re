// FactionHeads: a faction above each column of units.
import { h } from 'preact';
import type { JSX } from 'preact';
import { FACTION_KEYS } from '#parts/foundations/bans/bans.ts';
import type { Bans, Catalogue } from '#parts/foundations/bans/bans.ts';
import { FACTIONS } from '#parts/foundations/bans/names.ts';
import type { Faction } from '#parts/foundations/bans/names.ts';
import type { Choices } from '#parts/foundations/bans/choices.ts';
import { FactionHead } from './faction-head.tsx';
import styles from './ban-units.module.css';

interface Given {
  readonly bans: Bans;
  readonly catalogue: Pick<Catalogue, 'totals'>;
  readonly choices: Choices;
  readonly factions: readonly Faction[];
  readonly onBan: (key: string) => void;
}

const FactionHeads = ({ bans, catalogue, choices, factions, onBan }: Given): JSX.Element => (
  <div class={`${styles['columns'] ?? ''} ${styles['heads'] ?? ''}`}>
    {factions.map((faction) => {
      const at = FACTIONS.indexOf(faction);
      return h(FactionHead, {
        banned: bans.counts[at] ?? 0,
        chosen: choices.includes(FACTION_KEYS[at] ?? ''),
        faction,
        key: faction,
        onBan,
        units: catalogue.totals[at] ?? 0,
      });
    })}
  </div>
);

export { FactionHeads };
