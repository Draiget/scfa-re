// Row: one option, its name and help, and the values it can take.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import { RuleValue } from './rule-value.tsx';
import { isChanged } from './rule-option.ts';
import type { RuleOption } from './rule-option.ts';
import styles from './rules.module.css';

interface Around {
  /** Called with the option and the value chosen, so whoever placed the page sets it. */
  readonly onOption: (key: string, value: number) => void;
  readonly option: RuleOption;
  /** The player is a guest and reads the options only. */
  readonly still: boolean;
}

const Row = ({ onOption, option, still }: Around): JSX.Element => {
  const { help, key, name } = option;
  const choose = useCallback(
    (value: string): void => {
      onOption(key, Number(value));
    },
    [key, onOption],
  );
  return (
    <li class={styles['row']}>
      <div class={styles['words']}>
        <b class={`${styles['name'] ?? ''}${isChanged(option) ? ` ${styles['changed'] ?? ''}` : ''}`}>{name}</b>
        <span class={styles['help']}>{help}</span>
      </div>
      <RuleValue onChoose={choose} option={option} still={still} />
    </li>
  );
};

export { Row };
