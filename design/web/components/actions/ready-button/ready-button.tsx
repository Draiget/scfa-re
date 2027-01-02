// ReadyButton: the latch by which the player says that the game can begin. ready-button.module.css says how it looks.
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import { first } from '#generated/components/actions/ready-button.ts';
import type { ReadyButtonProperties } from '#generated/components/actions/ready-button.ts';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import { ReadyFace } from './ready-face.tsx';
import styles from './ready-button.module.css';

const ReadyButton = ({
  disabled = first.disabled,
  label,
  onToggle,
  ready = first.ready,
  size = first.size,
}: ReadyButtonProperties): JSX.Element => {
  const isLit = ready || !disabled;
  const marks = useMemo(
    () => ({ 'aria-pressed': String(ready), 'data-ready': ready || undefined, 'data-size': size }),
    [ready, size],
  );
  return (
    <Pressable class={styles['frame']} disabled={disabled} label={label} marks={marks} onActivate={onToggle}>
      <ReadyFace label={label} look="dark" ready={ready} />
      {isLit && <ReadyFace label={label} look="lit" ready={ready} />}
    </Pressable>
  );
};

export { ReadyButton };
