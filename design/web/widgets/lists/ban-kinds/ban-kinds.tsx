// BanKinds: the sets of bans, and below them every kind that can be banned.
import { h } from 'preact';
import type { JSX } from 'preact';
import { first } from '#generated/widgets/lists/ban-kinds.ts';
import type { BanKindsProperties } from '#generated/widgets/lists/ban-kinds.ts';
import type { Bans, Catalogue, ChoiceSet } from '#parts/foundations/bans/bans.ts';
import type { Choices } from '#parts/foundations/bans/choices.ts';
import { BanSets } from './ban-sets.tsx';
import type { SetCalls } from './ban-sets.tsx';
import { KindGroups } from './kind-groups.tsx';
import styles from './ban-kinds.module.css';

interface Around extends Omit<BanKindsProperties, 'onBan' | keyof SetCalls>, SetCalls {
  readonly bans: Bans;
  readonly catalogue: Catalogue;
  /** The keys that are chosen. */
  readonly choices: Choices;
  readonly onBan: (key: string) => void;
  readonly sets: readonly ChoiceSet[];
}

const BanKinds = (given: Around): JSX.Element => {
  const { bans, catalogue, choices, faction, naming = first.naming, onBan, room = first.room, sets } = given;
  const { onDrop, onKeep, onName, onReady, onSet, onUnname } = given;
  const calls = { onDrop, onKeep, onName, onReady, onSet, onUnname };
  return (
    <aside class={styles['frame']} data-room={room}>
      {h(BanSets, { ...calls, choices, naming, ready: catalogue.ready, sets })}
      <div class={styles['list']}>{h(KindGroups, { bans, catalogue, choices, faction, onBan })}</div>
    </aside>
  );
};

export { BanKinds };
