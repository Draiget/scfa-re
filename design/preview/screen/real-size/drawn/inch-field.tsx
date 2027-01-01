// A field for the inches from corner to corner. What is not a diagonal yet stays in the field and goes nowhere.
import type { JSX } from 'preact';
import { useCallback, useState } from 'preact/hooks';
import { LEAST_INCHES, MOST_INCHES, diagonalIn } from '#preview/screen/real-size/reckoned/sizes.ts';

interface InchFieldProperties {
  readonly inches: number | undefined;
  /** What the field shows while it is empty. */
  readonly instead: string;
  readonly name: string;
  readonly onInches: (inches: number | undefined) => void;
  readonly says: string;
}

interface Written {
  readonly currentTarget: { readonly validity: { readonly badInput: boolean }; readonly value: string };
}

const STEP = 0.1;
const UNIT = 'in';

const InchField = ({ inches, instead, name, onInches, says }: InchFieldProperties): JSX.Element => {
  const [draft, setDraft] = useState<string>();
  const write = useCallback(
    ({ currentTarget: { validity, value } }: Written): void => {
      setDraft(value);
      const isEmpty = value === '' && !validity.badInput;
      const typed = diagonalIn(value);
      if (isEmpty || typed !== undefined) {
        onInches(typed);
      }
    },
    [onInches],
  );
  const leave = useCallback((): void => {
    setDraft(undefined);
  }, []);
  return (
    <label class="preview-choice" title={says}>
      <span>{name}</span>
      <input
        class="preview-field preview-inches"
        inputMode="decimal"
        max={MOST_INCHES}
        min={LEAST_INCHES}
        onBlur={leave}
        onInput={write}
        placeholder={instead}
        step={STEP}
        type="number"
        value={draft ?? inches ?? ''}
      />
      <span aria-hidden="true" class="preview-unit">
        {UNIT}
      </span>
    </label>
  );
};

export { InchField };
