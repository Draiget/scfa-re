// WordButton: an action in its words alone, without a frame, in a line that has no room for one.
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import { first } from '#generated/components/actions/word-button.ts';
import type { WordButtonProperties } from '#generated/components/actions/word-button.ts';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import styles from './word-button.module.css';

const WordButton = ({
  disabled = first.disabled,
  kind = first.kind,
  label,
  onActivate,
}: WordButtonProperties): JSX.Element => {
  const marks = useMemo(() => ({ 'data-kind': kind }), [kind]);
  return (
    <Pressable class={styles['frame']} disabled={disabled} label={label} marks={marks} onActivate={onActivate}>
      {label}
    </Pressable>
  );
};

export { WordButton };
