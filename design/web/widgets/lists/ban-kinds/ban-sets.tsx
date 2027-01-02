// BanSets: the sets of bans that are chosen with one press: those of the game, and those that this player kept.
import { h } from 'preact';
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { WordButton } from '#parts/components/actions/word-button/word-button.tsx';
import type { ChoiceSet } from '#parts/foundations/bans/bans.ts';
import { hasAll, isSet } from '#parts/foundations/bans/choices.ts';
import type { Choices } from '#parts/foundations/bans/choices.ts';
import { KeptSet } from './kept-set.tsx';
import { SetButton } from './set-button.tsx';
import { SetName } from './set-name.tsx';
import styles from './ban-kinds.module.css';

interface SetCalls {
  readonly onDrop: (set: ChoiceSet) => void;
  /** Keeps what is chosen under a name, in the place of the set that has this name already. */
  readonly onKeep: (name: string) => void;
  readonly onName: () => void;
  readonly onReady: (set: ChoiceSet) => void;
  readonly onSet: (set: ChoiceSet) => void;
  readonly onUnname: () => void;
}

interface Given extends SetCalls {
  readonly choices: Choices;
  readonly naming: boolean;
  readonly ready: readonly ChoiceSet[];
  /** The sets that this player kept. */
  readonly sets: readonly ChoiceSet[];
}

const BanSets = (given: Given): JSX.Element => {
  const { choices, naming, ready, sets } = given;
  const { onDrop, onKeep, onName, onReady, onSet, onUnname } = given;
  return (
    <div class={styles['sets']}>
      <h3 class={styles['cap']}>{texts['ban-sets/ready-sets']}</h3>
      <div class={styles['choices']}>
        {ready.map((set) => h(SetButton, { chosen: hasAll(choices, set.keys), key: set.name, onChoose: onReady, set }))}
      </div>
      <h3 class={styles['cap']}>
        {texts['ban-sets/your-sets']}
        <span class={styles['grow']} />
        <WordButton disabled={choices.length === 0} label={texts['ban-sets/save-bans']} onActivate={onName} />
      </h3>
      <div class={styles['choices']}>
        {sets.map((set) => h(KeptSet, { chosen: isSet(choices, set.keys), key: set.name, onDrop, onSet, set }))}
        {sets.length === 0 && <span class={styles['none']}>{texts['ban-sets/no-sets-yet']}</span>}
      </div>
      {naming && <SetName onEnd={onUnname} onKeep={onKeep} sets={sets} />}
    </div>
  );
};

export { BanSets };
export type { SetCalls };
