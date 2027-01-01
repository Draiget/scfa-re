// SetButton: one set of bans, chosen with one press.
import type { JSX } from 'preact';
import { useCallback, useMemo } from 'preact/hooks';
import type { ChoiceSet } from '#parts/foundations/bans/bans.ts';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import styles from './ban-kinds.module.css';

interface Given {
  readonly chosen: boolean;
  readonly onChoose: (set: ChoiceSet) => void;
  readonly set: ChoiceSet;
}

const SetButton = ({ chosen, onChoose, set }: Given): JSX.Element => {
  const marks = useMemo(() => ({ 'aria-pressed': String(chosen) }), [chosen]);
  const choose = useCallback((): void => {
    onChoose(set);
  }, [onChoose, set]);
  return (
    <Pressable class={styles['set']} label={set.name} lit={chosen} marks={marks} onActivate={choose}>
      {set.name}
    </Pressable>
  );
};

export { SetButton };
