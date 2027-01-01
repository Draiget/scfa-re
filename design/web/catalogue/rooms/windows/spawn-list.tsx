// The list of the ways to begin on the map, beside Spawn under the map: the values of the game option with the same name.
// Choosing one sets the option, so the page of the options says the same, and closes the list.
import type { JSX } from 'preact';
import { useCallback, useMemo } from 'preact/hooks';
import { ChoiceList } from '#parts/components/selection/choice-list/choice-list.tsx';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { SPAWN } from '#catalogue/rooms/said.ts';
import type { Options } from '#catalogue/rooms/over/use-options.ts';

interface Given {
  readonly onClose: () => void;
  readonly options: Options;
}

const SpawnListDemo = ({ onClose, options: { onOption, options } }: Given): JSX.Element => {
  const spawn = options.find(({ key }) => key === SPAWN);
  const choices = useMemo(
    () =>
      (spawn?.values ?? []).map((label, index) => ({ chosen: index === spawn?.value, label, value: String(index) })),
    [spawn],
  );
  const choose = useCallback(
    (value: string): void => {
      onOption(SPAWN, Number(value));
      onClose();
    },
    [onClose, onOption],
  );
  return <ChoiceList choices={choices} label={texts['maps/spawn']} onChoose={choose} width="words" />;
};

export { SpawnListDemo };
