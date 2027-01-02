// Cell: one of several short values of a place, in a square that keeps its size whether it is chosen or not.
import type { JSX, VNode } from 'preact';
import { useCallback, useMemo } from 'preact/hooks';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import styles from './seat-panel.module.css';

interface Around<Value> {
  readonly children: VNode | string;
  readonly chosen?: boolean;
  readonly disabled?: boolean;
  /** The whole words of the value: said, and shown over the cell. */
  readonly label: string;
  readonly onChoose: (value: Value) => void;
  readonly value: Value;
}

const Cell = <Value,>({
  children,
  chosen = false,
  disabled = false,
  label,
  onChoose,
  value,
}: Around<Value>): JSX.Element => {
  const marks = useMemo(() => ({ 'aria-pressed': String(chosen) }), [chosen]);
  const choose = useCallback((): void => {
    onChoose(value);
  }, [onChoose, value]);
  return (
    <Pressable
      class={`${styles['cell'] ?? ''}${chosen ? ` ${styles['chosen'] ?? ''}` : ''}`}
      disabled={disabled}
      label={label}
      lit={chosen}
      marks={marks}
      onActivate={choose}
      tip={label}
    >
      {children}
    </Pressable>
  );
};

export { Cell };
