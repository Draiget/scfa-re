// Shares: how many units of each faction are banned.
import { h } from 'preact';
import type { JSX } from 'preact';
import { FACTIONS } from '#parts/foundations/bans/names.ts';
import { FactionShare } from './faction-share.tsx';
import styles from './ban-tally.module.css';

interface Given {
  readonly counts: readonly number[];
  readonly totals: readonly number[];
}

const Shares = ({ counts, totals }: Given): JSX.Element => (
  <div class={styles['shares']}>
    {FACTIONS.map((faction, at) =>
      h(FactionShare, { count: counts[at] ?? 0, faction, key: faction, units: totals[at] ?? 1 }),
    )}
  </div>
);

export { Shares };
