// A flag of a part, which is on or off.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';

interface SwitchInputProperties {
  readonly isOn: boolean;
  readonly name: string;
  readonly onSet: (name: string, value: unknown) => void;
}

const SwitchInput = ({ isOn, name, onSet }: SwitchInputProperties): JSX.Element => {
  const turn = useCallback((): void => {
    onSet(name, !isOn);
  }, [isOn, name, onSet]);
  return <input aria-label={name} checked={isOn} class="preview-switch" onChange={turn} type="checkbox" />;
};

export { SwitchInput };
