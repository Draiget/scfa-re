// The list of sizes: first the screen of the viewer, whose window is filled, on every device the same, then those of the picked device.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import type { ListChange, Pick } from './pick.ts';
import { SCALE } from '#preview/screen/real-size/viewer/real-size-options.ts';
import { FILL, SCREEN } from '#preview/screen/screen-option.ts';
import type { Device, Screen } from '#preview/screen/screens.ts';
import type { ThisScreen } from '#preview/screen/this-screen/use-this-screen.ts';

interface SizeListProperties {
  readonly device: Device;
  readonly onPick: Pick;
  readonly picked: string;
  readonly sizes: readonly Screen[];
  readonly thisScreen: ThisScreen;
}

/** The screens under the heads of the list, in the order in which they stand. */
const groupsOf = (sizes: readonly Screen[], device: Device): readonly (readonly [string, readonly Screen[]])[] => [
  ...Map.groupBy(
    sizes.filter((size) => size.device === device),
    ({ ratio }) => `${device}, ${ratio}`,
  ),
];

const SizeList = ({ device, onPick, picked, sizes, thisScreen }: SizeListProperties): JSX.Element => {
  const change = useCallback(
    ({ currentTarget }: ListChange): void => {
      if (currentTarget.value === FILL) {
        onPick(SCALE, 'fit');
      }
      onPick(SCREEN, currentTarget.value);
    },
    [onPick],
  );
  return (
    <select aria-label="size" onChange={change} title={picked === FILL ? thisScreen.says : undefined} value={picked}>
      <option value={FILL}>{thisScreen.name}</option>
      {groupsOf(sizes, device).map(([head, screens]) => (
        <optgroup key={head} label={head}>
          {screens.map(({ id, name }: Screen) => (
            <option key={id} value={id}>
              {name}
            </option>
          ))}
        </optgroup>
      ))}
    </select>
  );
};

export { SizeList };
