// One choice of a list that opens from a button. The chosen one is lit; nothing else stands before its words.
import type { JSX } from 'preact';
import { useCallback, useMemo } from 'preact/hooks';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import styles from './choice-list.module.css';

interface Choice {
  /** Whether this choice is the one in force. */
  readonly chosen?: boolean;
  /** The words that name the choice. */
  readonly label: string;
  /** A second line under the label, where the choice needs explaining. */
  readonly note?: string | undefined;
  /** What whoever placed the list hears when this choice is pressed. */
  readonly value: string;
}

interface Around {
  readonly choice: Choice;
  /** Called with the value of the choice, so whoever placed the list puts it in force. */
  readonly onChoose: (value: string) => void;
}

const ChoiceItem = ({ choice, onChoose }: Around): JSX.Element => {
  const { chosen = false, label, note, value } = choice;
  const marks = useMemo(() => ({ 'aria-checked': String(chosen), role: 'menuitemradio' }), [chosen]);
  const spoken = [label, note].filter((one) => one !== undefined).join(', ');
  const choose = useCallback((): void => {
    onChoose(value);
  }, [onChoose, value]);
  return (
    <Pressable
      class={`${styles['item'] ?? ''}${chosen ? ` ${styles['chosen'] ?? ''}` : ''}`}
      label={spoken}
      lit={chosen}
      marks={marks}
      onActivate={choose}
      tip={label}
    >
      <span class={styles['words']}>
        <span class={styles['label']} title={label}>
          {label}
        </span>
        {note !== undefined && (
          <span class={styles['note']} title={note}>
            {note}
          </span>
        )}
      </span>
    </Pressable>
  );
};

export { ChoiceItem };
export type { Choice };
