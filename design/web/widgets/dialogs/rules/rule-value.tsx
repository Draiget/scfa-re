// RuleValue: the values of one option. A few short ones stand beside each other, more of them open from a button, and where nothing
// Can be chosen the value stands alone.
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import { ChoiceButton } from '#parts/components/selection/choice-button/choice-button.tsx';
import { Segments } from '#parts/components/selection/segments/segments.tsx';
import type { RuleOption } from './rule-option.ts';
import styles from './rules.module.css';

/** Fewer values than this, short ones, stand beside each other. */
const FEW_VALUES = 4;
/** The values together have fewer letters than this where they stand beside each other. */
const FEW_LETTERS = 26;

interface Around {
  readonly onChoose: (value: string) => void;
  readonly option: RuleOption;
  readonly still: boolean;
}

const RuleValue = ({ onChoose, option, still }: Around): JSX.Element => {
  const { name, value, values } = option;
  const choices = useMemo(
    () => values.map((label, index) => ({ chosen: index === value, label, value: String(index) })),
    [value, values],
  );
  if (still || values.length < 2) {
    return <b class={styles['only']}>{values[value]}</b>;
  }
  return values.length < FEW_VALUES && values.join('').length < FEW_LETTERS ? (
    <div class={styles['few']}>
      <Segments label={name} onChoose={onChoose} value={String(value)} values={choices} />
    </div>
  ) : (
    <ChoiceButton choices={choices} label={name} onChoose={onChoose} />
  );
};

export { RuleValue };
