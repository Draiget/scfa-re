// Option: one of the short values of Segments. The chosen one is lit, and says so.
import type { ComponentProps, JSX } from 'preact';
import { useCallback, useMemo } from 'preact/hooks';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import { FactionSign } from '#parts/primitives/graphics/faction-sign/faction-sign.tsx';
import styles from './segments.module.css';

interface Around {
  readonly chosen: boolean;
  readonly faction?: ComponentProps<typeof FactionSign>['faction'];
  readonly label: string;
  /** Called with the value that was chosen, so whoever placed Segments sets that value. */
  readonly onChoose: (value: string) => void;
  readonly value: string;
}

const Option = ({ chosen, faction, label, onChoose, value }: Around): JSX.Element => {
  const marks = useMemo(() => ({ 'aria-pressed': String(chosen) }), [chosen]);
  const choose = useCallback((): void => {
    onChoose(value);
  }, [onChoose, value]);
  return (
    <Pressable
      class={`${styles['option'] ?? ''}${chosen ? ` ${styles['chosen'] ?? ''}` : ''}`}
      label={label}
      lit={chosen}
      marks={marks}
      onActivate={choose}
    >
      {faction === undefined ? (
        label
      ) : (
        <span class={styles['sign']}>
          <FactionSign faction={faction} />
        </span>
      )}
    </Pressable>
  );
};

export { Option };
