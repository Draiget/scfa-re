// Row: one option, its name and help, and the values it can take.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import { RuleValue } from './rule-value.tsx';
import { RuleWords } from './rule-words.tsx';
import type { RuleOption } from './rule-option.ts';
import styles from './rules.module.css';

interface Around {
  /** The screen is low, so the help stands behind the name. */
  readonly isLow: boolean;
  /** The help of this option is told where the screen is low. */
  readonly isTold: boolean;
  /** Called with the option whose name was pressed. */
  readonly onHelp: (key: string) => void;
  /** Called with the option and the value chosen, so whoever placed the page sets it. */
  readonly onOption: (key: string, value: number) => void;
  readonly option: RuleOption;
  /** The player is a guest and reads the options only. */
  readonly still: boolean;
}

const Row = ({ isLow, isTold, onHelp, onOption, option, still }: Around): JSX.Element => {
  const { key } = option;
  const choose = useCallback(
    (value: string): void => {
      onOption(key, Number(value));
    },
    [key, onOption],
  );
  return (
    <li class={styles['row']}>
      <RuleWords isLow={isLow} isTold={isTold} onHelp={onHelp} option={option} />
      <RuleValue onChoose={choose} option={option} still={still} />
    </li>
  );
};

export { Row };
