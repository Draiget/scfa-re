// KeptSet: a set that this player kept, and what throws it away.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import { icons } from '#generated/foundations/icons.ts';
import { texts } from '#generated/foundations/values.ts';
import { Drawing } from '#drawing';
import type { ChoiceSet } from '#parts/foundations/bans/bans.ts';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import { SetButton } from './set-button.tsx';
import styles from './ban-kinds.module.css';

interface Given {
  readonly chosen: boolean;
  readonly onDrop: (set: ChoiceSet) => void;
  readonly onSet: (set: ChoiceSet) => void;
  readonly set: ChoiceSet;
}

const KeptSet = ({ chosen, onDrop, onSet, set }: Given): JSX.Element => {
  const drop = useCallback((): void => {
    onDrop(set);
  }, [onDrop, set]);
  const says = texts['ban-sets/delete-set'];
  return (
    <span class={styles['own']}>
      <SetButton chosen={chosen} onChoose={onSet} set={set} />
      <Pressable class={styles['trash']} label={`${says}: ${set.name}`} onActivate={drop} tip={says}>
        <Drawing class={styles['sign']} drawn={icons.action.delete} />
      </Pressable>
    </span>
  );
};

export { KeptSet };
