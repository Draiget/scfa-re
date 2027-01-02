// Words or a number of a part, which somebody writes.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';

interface WrittenInputProperties {
  readonly isNumber: boolean;
  readonly name: string;
  readonly onWrite: (written: string) => void;
  readonly written: string;
}

const WrittenInput = ({ isNumber, name, onWrite, written }: WrittenInputProperties): JSX.Element => {
  const write = useCallback(
    ({ currentTarget }: { readonly currentTarget: { readonly value: string } }): void => {
      onWrite(currentTarget.value);
    },
    [onWrite],
  );
  return isNumber ? (
    <input aria-label={name} class="preview-field" onInput={write} type="number" value={written} />
  ) : (
    <input aria-label={name} class="preview-field" onInput={write} type="text" value={written} />
  );
};

export { WrittenInput };
