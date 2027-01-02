// What is said about the screen before the viewer: its inches, and like which device a page is shown on it.
import { ONES } from '#preview/screen/real-size/reckoned/words.ts';
import type { Device } from '#preview/screen/screens.ts';

interface Found {
  readonly device: Device;
  /** Nothing where no rule reckons them. */
  readonly inches: number | undefined;
  readonly isTyped: boolean;
}

const THIS = 'This screen';

const inWords = (inches: number): string => String(Math.round(inches));

const nameOfThis = (inches: number | undefined): string =>
  inches === undefined ? THIS : `${THIS}, ${inWords(inches)} inches`;

const wordsOfThis = ({ device, inches, isTyped }: Found): string => {
  const like = `shown as on a ${ONES[device]}`;
  if (inches === undefined) {
    return `${THIS} is held in the hands: ${like}.`;
  }
  return isTyped
    ? `Your screen has ${inWords(inches)} inches: ${like}.`
    : `Your screen has about ${inWords(inches)} inches: ${like}. No browser knows them for sure. Type them where they are others.`;
};

export { nameOfThis, wordsOfThis };
