// The screen before the viewer as one of the devices, and the picked screen, which is this one until he picks another.
import { useContext } from 'preact/hooks';
import type { Options } from '#preview/address/address.ts';
import { RealSizeOfViewer } from '#preview/screen/real-size/viewer/real-size-of-viewer.ts';
import { FILL, SCREEN } from '#preview/screen/screen-option.ts';
import { screenOf, usualOf } from '#preview/screen/screens.ts';
import type { Device, Screen } from '#preview/screen/screens.ts';
import { HELD, useMedia } from '#preview/use-media.ts';
import { kindOf } from './kind-of-screen.ts';
import { nameOfThis, wordsOfThis } from './words.ts';

interface ThisScreen {
  readonly device: Device;
  /** With its inches, for the list of sizes. */
  readonly name: string;
  readonly says: string;
}

const useThisScreen = (sizes: readonly Screen[]): ThisScreen => {
  const { own } = useContext(RealSizeOfViewer);
  const isHeld = useMedia(HELD);
  const isTyped = own.inches !== undefined;
  const inches = own.inches ?? own.reckoned;
  const device = kindOf(sizes, { inches, isHeld, size: own.size });
  const known = isHeld && !isTyped ? undefined : inches;
  return {
    device,
    name: nameOfThis(known),
    says: wordsOfThis({ device, inches: known, isTyped }),
  };
};

/** The one whose values the design has now. */
const usePickedScreen = (sizes: readonly Screen[], options: Options): Screen => {
  const { device } = useThisScreen(sizes);
  const picked = options[SCREEN] ?? FILL;
  return picked === FILL ? usualOf(sizes, device) : screenOf(sizes, picked);
};

export { usePickedScreen, useThisScreen };
export type { ThisScreen };
