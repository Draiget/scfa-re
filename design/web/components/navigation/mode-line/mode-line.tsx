// ModeLine: one way to play, its sign before its name and the note of what waits there.
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import { first } from '#generated/components/navigation/mode-line.ts';
import type { ModeLineProperties } from '#generated/components/navigation/mode-line.ts';
import { icons } from '#generated/foundations/icons.ts';
import { Drawing } from '#drawing';
import { Tiles } from '#parts/foundations/icons/drawing/tiles.tsx';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import styles from './mode-line.module.css';

const ModeLine = ({
  label,
  main = first.main,
  note,
  onActivate,
  order = first.order,
  sign,
}: ModeLineProperties): JSX.Element => {
  const marks = useMemo(
    () => ({ 'data-main': main || undefined, 'data-order': order === first.order ? undefined : order }),
    [main, order],
  );
  return (
    <Pressable
      class={styles['frame']}
      label={note === undefined ? label : `${label}, ${note}`}
      marks={marks}
      onActivate={onActivate}
    >
      {main && <Tiles class={styles['hatch']} drawn={icons.motif.slant} />}
      <Drawing class={styles['sign']} drawn={icons.action[sign]} />
      <span class={styles['words']}>
        <span class={styles['name']} title={label}>
          {label}
        </span>
        <span class={styles['note']} title={note}>
          {note}
        </span>
      </span>
      <Drawing class={styles['next']} drawn={icons.action.next} />
    </Pressable>
  );
};

export { ModeLine };
