// Segments: one of several short values side by side, the chosen one lit.
import type { JSX } from 'preact';
import type { SegmentsProperties } from '#generated/components/selection/segments.ts';
import type { choices } from '#generated/foundations/values.ts';
import { Option } from './option.tsx';
import styles from './segments.module.css';

type Faction = (typeof choices.faction)[number];

interface Segment {
  /** The value is a faction, and its sign stands in the place of the words. */
  readonly faction?: Faction;
  readonly label: string;
  readonly value: string;
}

type Around = Omit<SegmentsProperties, 'onChoose'> & {
  /** Called with the value that was chosen, so whoever placed it sets that value. */
  readonly onChoose: (value: string) => void;
  readonly value: string;
  readonly values: readonly Segment[];
};

const Segments = ({ label, onChoose, value, values }: Around): JSX.Element => (
  <fieldset aria-label={label} class={styles['frame']}>
    {values.map((segment) => (
      <Option
        faction={segment.faction}
        chosen={segment.value === value}
        key={segment.value}
        label={segment.label}
        onChoose={onChoose}
        value={segment.value}
      />
    ))}
  </fieldset>
);

export { Segments };
