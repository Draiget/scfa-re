// TeamLabel: the team of a player, in words on a plate of metal.
import type { JSX } from 'preact';
import { first } from '#generated/components/status/team-label.ts';
import type { TeamLabelProperties } from '#generated/components/status/team-label.ts';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import styles from './team-label.module.css';

const TeamLabel = ({
  label,
  lit = first.lit,
  onChoose,
  short,
  still = first.still,
}: TeamLabelProperties): JSX.Element => (
  <Pressable class={styles['frame']} label={label} lit={lit} onActivate={onChoose} still={still}>
    <span>{short ?? label}</span>
  </Pressable>
);

export { TeamLabel };
