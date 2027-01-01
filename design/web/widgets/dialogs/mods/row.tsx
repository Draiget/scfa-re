// ModRow: one mod: a sign with its first letter, its name and what it does, and the tick that switches it.
import type { JSX } from 'preact';
import { useCallback, useMemo } from 'preact/hooks';
import { Tick } from '#parts/components/selection/tick/tick.tsx';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import styles from './mods.module.css';

/** A mod that can be switched on for the room. */
interface ModLine {
  /** The name of the mod. */
  readonly name: string;
  /** What kind of mod it is, in words. */
  readonly kind: string;
  /** What the mod does, in one sentence. */
  readonly about: string;
  /** Whether it is switched on. */
  readonly on: boolean;
  /** How large it is, in words. */
  readonly size: string;
  /** Known to cause faults with this version: it stays off. */
  readonly bad?: boolean;
}

interface Around {
  readonly chosen: boolean;
  readonly mod: ModLine;
  readonly onChoose: (name: string) => void;
  readonly onToggle: (name: string) => void;
}

const ModRow = ({ chosen, mod, onChoose, onToggle }: Around): JSX.Element => {
  const marks = useMemo(() => ({ 'aria-pressed': String(chosen) }), [chosen]);
  const choose = useCallback((): void => {
    onChoose(mod.name);
  }, [onChoose, mod.name]);
  const toggle = useCallback((): void => {
    onToggle(mod.name);
  }, [onToggle, mod.name]);
  const letter = mod.name.charAt(0);
  return (
    <div class={styles['row']} data-lit={chosen || undefined}>
      <span aria-hidden="true" class={styles['thumb']}>
        {letter}
      </span>
      <Pressable class={styles['words']} label={`${mod.name}, ${mod.about}`} marks={marks} onActivate={choose}>
        <span class={styles['name']} title={mod.name}>
          {mod.name}
        </span>
        <span class={styles['note']} title={mod.about}>
          {mod.about}
        </span>
      </Pressable>
      <Tick label={mod.name} on={mod.on} onToggle={toggle} still={mod.bad === true} />
    </div>
  );
};

export { ModRow };
export type { ModLine };
