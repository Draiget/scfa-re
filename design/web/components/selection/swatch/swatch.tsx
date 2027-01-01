// Swatch: one colour of a player, to choose. Taken by another player, it answers nothing.
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import { first } from '#generated/components/selection/swatch.ts';
import type { SwatchProperties } from '#generated/components/selection/swatch.ts';
import { texts } from '#generated/foundations/values.ts';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import styles from './swatch.module.css';

const Swatch = ({
  chosen = first.chosen,
  colour,
  disabled = first.disabled,
  label,
  onChoose,
  size = first.size,
}: SwatchProperties): JSX.Element => {
  const marks = useMemo(
    () => ({ 'aria-pressed': String(chosen), 'data-player': colour, 'data-size': size }),
    [chosen, colour, size],
  );
  return (
    <Pressable
      class={styles['frame']}
      disabled={disabled}
      label={label}
      lit={chosen}
      marks={marks}
      onActivate={onChoose}
      tip={disabled ? texts['players/taken'] : label}
    />
  );
};

export { Swatch };
