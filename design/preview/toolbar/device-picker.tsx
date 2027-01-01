// A button for each device. That of the device which the viewer's screen is like fills his window; every other one picks the usual size of its device.
import type { JSX } from 'preact';
import type { Pick } from './pick.ts';
import { FILL } from '#preview/screen/screen-option.ts';
import { devicesOf, usualOf } from '#preview/screen/screens.ts';
import type { Device, Screen } from '#preview/screen/screens.ts';
import { SignButton } from './sign-button.tsx';
import type { Sign } from './sign.tsx';

interface DevicePickerProperties {
  /** The device that the screen of the viewer is like. */
  readonly fills: Device;
  /** Nothing but a fitted picture is asked for, so a screen can fill the window. */
  readonly isFilling: boolean;
  readonly onPick: Pick;
  readonly picked: Screen;
  readonly sizes: readonly Screen[];
}

const drawn = (path: string): Sign => ({ areas: [], box: 24, lines: [path] });

const SIGNS: Readonly<Record<Device, Sign>> = {
  PC: drawn('M3 4h18v12H3zM9 20h6M12 16v4'),
  Phone: drawn('M2 7h20v10H2zM5 11v2'),
  TV: drawn('M2 5h20v13H2zM6 21h12'),
  Tablet: drawn('M3 5h18v14H3zM6 11v2'),
};

const DevicePicker = ({ fills, isFilling, onPick, picked, sizes }: DevicePickerProperties): JSX.Element => (
  <fieldset aria-label="device" class="preview-segments">
    {devicesOf(sizes).map((device) => (
      <SignButton
        answer={device === fills && isFilling ? FILL : usualOf(sizes, device).id}
        choice="screen"
        isPicked={picked.device === device}
        key={device}
        name={device}
        onPick={onPick}
        sign={SIGNS[device]}
      />
    ))}
  </fieldset>
);

export { DevicePicker };
