// RuleRow: one of the three rows that open what is set for the whole game.
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import { first } from '#generated/components/data-display/rule-row.ts';
import type { RuleRowProperties } from '#generated/components/data-display/rule-row.ts';
import { icons } from '#generated/foundations/icons.ts';
import { Drawing } from '#drawing';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import { EdgeAndEmblem } from './edge-and-emblem.tsx';
import { Value } from './value.tsx';
import styles from './rule-row.module.css';

const RuleRow = ({
  changed = first.changed,
  faction,
  more,
  onOpen,
  sign,
  still = first.still,
  title,
  value,
}: RuleRowProperties): JSX.Element => {
  const marks = useMemo(() => ({ 'data-changed': changed || undefined }), [changed]);
  const label = more === undefined ? `${title}, ${value}` : `${title}, ${value}, ${more}`;
  return (
    <Pressable class={styles['frame']} label={label} marks={marks} onActivate={onOpen} still={still}>
      <EdgeAndEmblem faction={faction} />
      <Drawing class={styles['sign']} drawn={icons.action[sign]} />
      <span class={styles['words']}>
        <span class={styles['title']}>{title}</span>
        <Value more={more} text={value} />
      </span>
    </Pressable>
  );
};

export { RuleRow };
