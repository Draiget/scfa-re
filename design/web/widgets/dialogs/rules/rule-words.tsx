// RuleWords: the name of one option and what it does. On a low screen the name alone, and a press on it tells what the option does.
import type { JSX } from 'preact';
import { useCallback, useMemo } from 'preact/hooks';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import { isChanged } from './rule-option.ts';
import type { RuleOption } from './rule-option.ts';
import styles from './rules.module.css';

interface Around {
  readonly isLow: boolean;
  readonly isTold: boolean;
  /** Called with the option whose name was pressed. */
  readonly onHelp: (key: string) => void;
  readonly option: RuleOption;
}

const RuleWords = ({ isLow, isTold, onHelp, option }: Around): JSX.Element => {
  const { help, key, name } = option;
  const marks = useMemo(() => ({ 'aria-expanded': String(isTold) }), [isTold]);
  const tell = useCallback((): void => {
    onHelp(key);
  }, [key, onHelp]);
  const words = `${styles['words'] ?? ''}${isChanged(option) ? ` ${styles['changed'] ?? ''}` : ''}`;
  if (isLow) {
    return (
      <Pressable class={`${words} ${styles['telling'] ?? ''}`} label={name} marks={marks} onActivate={tell}>
        <b class={styles['name']}>{name}</b>
        {isTold && <span class={styles['help']}>{help}</span>}
      </Pressable>
    );
  }
  return (
    <div class={words}>
      <b class={styles['name']}>{name}</b>
      <span class={styles['help']}>{help}</span>
    </div>
  );
};

export { RuleWords };
