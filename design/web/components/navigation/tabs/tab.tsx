// Tab: one page of Tabs. The page that is shown is lit and says so.
import type { JSX } from 'preact';
import { useCallback, useMemo } from 'preact/hooks';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import styles from './tabs.module.css';

interface Around {
  readonly chosen: boolean;
  readonly label: string;
  /** Called with the page that was chosen, so whoever placed Tabs shows that page. */
  readonly onChoose: (value: string) => void;
  readonly value: string;
}

const Tab = ({ chosen, label, onChoose, value }: Around): JSX.Element => {
  const marks = useMemo(() => ({ 'aria-selected': String(chosen), role: 'tab' }), [chosen]);
  const choose = useCallback((): void => {
    onChoose(value);
  }, [onChoose, value]);
  return (
    <Pressable
      class={`${styles['tab'] ?? ''}${chosen ? ` ${styles['chosen'] ?? ''}` : ''}`}
      label={label}
      lit={chosen}
      marks={marks}
      onActivate={choose}
    >
      {label}
    </Pressable>
  );
};

export { Tab };
