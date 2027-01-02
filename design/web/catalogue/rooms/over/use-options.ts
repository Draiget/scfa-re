// The game options of the room of the preview, as its host sets them on their page.
import { useCallback, useState } from 'preact/hooks';
import type { RuleOption } from '#parts/widgets/dialogs/rules/rules.tsx';
import { OPTIONS } from '#catalogue/rooms/windows/rules-data.ts';

interface Options {
  readonly onDefaults: () => void;
  readonly onOption: (key: string, value: number) => void;
  readonly options: readonly RuleOption[];
}

const useOptions = (onTouch: () => void): Options => {
  const [options, setOptions] = useState(OPTIONS);
  const onOption = useCallback(
    (key: string, value: number): void => {
      setOptions((before) => before.map((option) => (option.key === key ? { ...option, value } : option)));
      onTouch();
    },
    [onTouch],
  );
  const onDefaults = useCallback((): void => {
    setOptions((before) => before.map((option) => ({ ...option, value: option.standard })));
    onTouch();
  }, [onTouch]);
  return { onDefaults, onOption, options };
};

export { useOptions };
export type { Options };
