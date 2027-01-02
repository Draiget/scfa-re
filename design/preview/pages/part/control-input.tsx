// What a setting of the live part is set with: a switch, its answers, or a field for words and numbers.
import type { JSX } from 'preact';
import { useCallback, useMemo } from 'preact/hooks';
import type { Property } from '#preview/design.ts';
import { ChoiceInput } from './choice-input.tsx';
import { SwitchInput } from './switch-input.tsx';
import { WrittenInput } from './written-input.tsx';

interface ControlInputProperties {
  readonly onSet: (name: string, value: unknown) => void;
  readonly property: Property;
  /** What the part is given now. */
  readonly value: unknown;
}

const wordsOf = (value: unknown): string =>
  typeof value === 'string' || typeof value === 'number' ? String(value) : '';

/** What somebody wrote, as the part takes it; nothing written leaves out what may be left out, and a number always. */
const valueOf = ({ isOptional, kind }: Property, written: string): number | string | undefined => {
  if (written === '' && (isOptional || kind === 'number')) {
    return undefined;
  }
  return kind === 'number' ? Number(written) : written;
};

const ControlInput = ({ onSet, property, value }: ControlInputProperties): JSX.Element => {
  const { answers, isOptional, kind, name } = property;
  const write = useCallback(
    (written: string): void => {
      onSet(name, valueOf(property, written));
    },
    [name, onSet, property],
  );
  const all = useMemo(() => (isOptional ? ['', ...answers] : answers), [answers, isOptional]);
  if (kind === 'flag') {
    return <SwitchInput isOn={value === true} name={name} onSet={onSet} />;
  }
  return kind === 'choice' ? (
    <ChoiceInput answers={all} name={name} onWrite={write} written={wordsOf(value)} />
  ) : (
    <WrittenInput isNumber={kind === 'number'} name={name} onWrite={write} written={wordsOf(value)} />
  );
};

export { ControlInput };
export type { ControlInputProperties };
