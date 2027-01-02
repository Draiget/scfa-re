// BanTally: what is banned now: how much of each faction, then each choice, in the order in which it can be chosen.
import type { JSX } from 'preact';
import type { BanTallyProperties } from '#generated/widgets/lists/ban-tally.ts';
import { texts } from '#generated/foundations/values.ts';
import { icons } from '#generated/foundations/icons.ts';
import { Drawing } from '#drawing';
import type { Bans, Catalogue } from '#parts/foundations/bans/bans.ts';
import type { Choices } from '#parts/foundations/bans/choices.ts';
import { BannedFactions } from './banned-factions.tsx';
import { BannedKinds } from './banned-kinds.tsx';
import { BannedSingles } from './banned-singles.tsx';
import { Shares } from './shares.tsx';
import styles from './ban-tally.module.css';

interface Around extends Omit<BanTallyProperties, 'onBan' | 'onUnit'> {
  readonly bans: Bans;
  readonly catalogue: Catalogue;
  /** The keys that are chosen. */
  readonly choices: Choices;
  readonly onBan: (key: string) => void;
  readonly onUnit: (place: number) => void;
}

const BanTally = ({ bans, catalogue, choices, framed = false, onBan, onUnit }: Around): JSX.Element =>
  choices.length === 0 ? (
    <div class={styles['frame']} data-framed={framed || undefined}>
      <div class={styles['empty']}>
        <Drawing class={styles['sign']} drawn={icons.action.unlock} />
        <p class={styles['sentence']}>{texts['restrictions/nothing-banned']}</p>
      </div>
    </div>
  ) : (
    <div class={styles['frame']} data-framed={framed || undefined}>
      <Shares counts={bans.counts} totals={catalogue.totals} />
      <BannedFactions choices={choices} onBan={onBan} />
      <BannedKinds catalogue={catalogue} choices={choices} onBan={onBan} />
      <BannedSingles bans={bans} catalogue={catalogue} onUnit={onUnit} />
    </div>
  );

export { BanTally };
