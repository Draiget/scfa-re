// What the address says about the real size: the scale of the picture, and the diagonal of the shown device. The screen of
// The viewer is no part of it, as somebody else opens the link before another one.
import type { Option, Options } from '#preview/address/address.ts';
import { isScale } from '#preview/screen/canvas/slide.ts';
import { diagonalIn } from '#preview/screen/real-size/reckoned/sizes.ts';
import type { Wish } from '#preview/screen/real-size/reckoned/showing.ts';

/** `fit` and `real` by their names, every other scale in percent. */
const SCALE = 'scale';
const DIAGONAL = 'diagonal';
const FIT = 'fit';
const REAL = 'real';
const HUNDRED = 100;

const scaleIn = (written: string): number | undefined => {
  const scale = Number(written) / HUNDRED;
  return isScale(scale) ? scale : undefined;
};

const REAL_SIZE_OPTIONS: readonly Option[] = [
  { allows: (written) => scaleIn(written) !== undefined, answers: [FIT, REAL], id: SCALE, isOfPage: true },
  { allows: (written) => diagonalIn(written) !== undefined, answers: [''], id: DIAGONAL, isOfPage: true },
];

const wishIn = (options: Options): Wish => {
  const written = options[SCALE] ?? FIT;
  return written === REAL ? REAL : (scaleIn(written) ?? FIT);
};

/** As it stands in the address. */
const wordOf = (wish: Wish): string => (typeof wish === 'number' ? String(Number((wish * HUNDRED).toFixed(2))) : wish);

/** Nothing while the device has its own. */
const typedDiagonalIn = (options: Options): number | undefined => diagonalIn(options[DIAGONAL] ?? '');

/** The options of the design alone. */
const withoutRealSize = ({ [DIAGONAL]: _diagonal, [SCALE]: _scale, ...options }: Options): Options => options;

export { DIAGONAL, REAL_SIZE_OPTIONS, SCALE, typedDiagonalIn, wishIn, withoutRealSize, wordOf };
