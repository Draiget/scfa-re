// ChoiceButton: shows the value in force, and opens the others over its neighbours. Its list belongs to it alone: it closes
// When a value is chosen, by Escape and when the keys go elsewhere.
import type { JSX } from 'preact';
import { useCallback, useMemo } from 'preact/hooks';
import type { ChoiceButtonProperties } from '#generated/components/selection/choice-button.ts';
import { ChoiceList } from '#parts/components/selection/choice-list/choice-list.tsx';
import type { Choice } from '#parts/components/selection/choice-list/choice-item.tsx';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import styles from './choice-button.module.css';
import { useOpenList } from './use-open-list.ts';

interface Around extends Omit<ChoiceButtonProperties, 'onChoose'> {
  /** The values, in the order in which they stand. One of them is in force. */
  readonly choices: readonly Choice[];
  /** Called with the value of the choice, so whoever placed the button puts it in force. */
  readonly onChoose: (value: string) => void;
}

const ChoiceButton = ({ choices, label, onChoose }: Around): JSX.Element => {
  const { close, frame, isAbove, isOpen, toggle } = useOpenList();
  const shown = choices.find(({ chosen }) => chosen === true)?.label ?? '';
  const marks = useMemo(() => ({ 'aria-expanded': String(isOpen), 'aria-haspopup': 'listbox' }), [isOpen]);
  const choose = useCallback(
    (value: string): void => {
      onChoose(value);
      close();
    },
    [close, onChoose],
  );
  return (
    <span ref={frame} class={styles['frame']}>
      <Pressable class={styles['button']} label={`${label}, ${shown}`} marks={marks} onActivate={toggle} tip={shown}>
        <span class={styles['value']}>{shown}</span>
      </Pressable>
      {isOpen && (
        <span class={`${styles['list'] ?? ''}${isAbove ? ` ${styles['above'] ?? ''}` : ''}`}>
          <ChoiceList choices={choices} label={label} onChoose={choose} width="words" />
        </span>
      )}
    </span>
  );
};

export { ChoiceButton };
