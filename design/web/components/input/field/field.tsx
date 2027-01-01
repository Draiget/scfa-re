// Field: one line of text with a hint, a sign at its start, and a border that says when it is wrong.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import { first } from '#generated/components/input/field.ts';
import type { FieldProperties } from '#generated/components/input/field.ts';
import { icons } from '#generated/foundations/icons.ts';
import { Drawing } from '#drawing';
import styles from './field.module.css';

/** What of a writing is asked for. */
interface Written {
  readonly currentTarget: { readonly value: string };
}

interface Around extends FieldProperties {
  /** Called with the new words on each keystroke, so whoever placed it can filter or keep them at once. */
  readonly onChange?: ((text: string) => void) | undefined;
}

const Field = ({ hint, label, onChange, sign, value, wrong = first.wrong }: Around): JSX.Element => {
  const entry = `${styles['entry'] ?? ''}${sign === undefined ? '' : ` ${styles['padded'] ?? ''}`}`;
  const write = useCallback(
    ({ currentTarget }: Written): void => {
      onChange?.(currentTarget.value);
    },
    [onChange],
  );
  return (
    <span class={styles['frame']}>
      {sign !== undefined && <Drawing class={styles['sign']} drawn={icons.action[sign]} />}
      <input
        aria-invalid={wrong || undefined}
        aria-label={label}
        autoComplete="off"
        class={entry}
        data-wrong={wrong || undefined}
        onInput={write}
        placeholder={hint}
        type="text"
        value={value}
      />
    </span>
  );
};

export { Field };
