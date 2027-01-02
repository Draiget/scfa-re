// Chip: a filter in force. Pressed anywhere, it takes the filter out of force again.
import type { JSX } from 'preact';
import { icons } from '#generated/foundations/icons.ts';
import type { ChipProperties } from '#generated/components/status/chip.ts';
import { Drawing } from '#drawing';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import styles from './chip.module.css';

const Chip = ({ label, onRemove }: ChipProperties): JSX.Element => (
  <Pressable class={styles['frame']} label={label} onActivate={onRemove} tip={label}>
    <span class={styles['label']} title={label}>
      {label}
    </span>
    <Drawing class={styles['sign']} drawn={icons.action.remove} />
  </Pressable>
);

export { Chip };
