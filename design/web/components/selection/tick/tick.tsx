// Tick: a box that says yes or no, one's own or the one of another player.
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import { first } from '#generated/components/selection/tick.ts';
import type { TickProperties } from '#generated/components/selection/tick.ts';
import { icons } from '#generated/foundations/icons.ts';
import { Drawing } from '#drawing';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import styles from './tick.module.css';

const Tick = ({
  asked = first.asked,
  label,
  look = first.look,
  on = first.on,
  onToggle,
  still = first.still,
}: TickProperties): JSX.Element => {
  const marks = useMemo(
    () => ({
      'aria-checked': String(on),
      'aria-label': label,
      'aria-readonly': still ? 'true' : undefined,
      'data-asked': asked || undefined,
      'data-look': look,
      'data-on': on || undefined,
      role: 'checkbox',
    }),
    [asked, label, look, on, still],
  );
  return (
    <Pressable class={styles['frame']} label={label} marks={marks} onActivate={onToggle} still={still}>
      {on && <Drawing class={styles['hook']} drawn={icons.action.done} />}
    </Pressable>
  );
};

export { Tick };
