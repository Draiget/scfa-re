// What the panel about a screen says about its size: one sentence with the sizes as figures.
import { percentOf, scaleOf } from './scale.ts';
import type { Asked, Showing } from './showing.ts';
import { centimetresOf, fits, scaled } from './sizes.ts';
import type { Size } from './sizes.ts';

/** Smaller things are told to a tenth of a centimetre. */
const SMALL = 30;

const sides = ({ across, down }: Size): string => {
  const digits = Math.min(across, down) < SMALL ? 1 : 0;
  return `${across.toFixed(digits)} x ${down.toFixed(digits)} cm`;
};

const ONES: Readonly<Record<Asked['screen']['device'], string>> = {
  PC: 'monitor',
  Phone: 'phone',
  TV: 'TV',
  Tablet: 'tablet',
};

/** `8-inch phone` begins with a vowel, `55-inch TV` does not. */
const nameOf = ({ diagonal, screen: { device } }: Asked): string => {
  const article = /^(?:8|11(?:\D|$)|18(?:\D|$))/u.test(String(diagonal)) ? 'an' : 'a';
  return `${article} ${String(diagonal)}-inch ${ONES[device]}`;
};

const roomOf = ({ rooms, viewer: { inches = 0, size } }: Asked): string =>
  sides(scaled(rooms.here, centimetresOf(size, inches).across / size.across));

const finely = ({ tooFine }: Showing): string =>
  tooFine === undefined
    ? ''
    : ` Less sharp than there: ${tooFine.needs.toFixed(0)} pixels for an inch, ${tooFine.has.toFixed(0)} here.`;

const whole = (count: number): string => count.toFixed(0);

const capital = (words: string): string => `${words.slice(0, 1).toUpperCase()}${words.slice(1)}`;

/** A whole pixel for each is the one scale that has a sense of its own. */
const pixelsAt = (scale: number): string =>
  scale === 1
    ? 'One pixel of it is one pixel of your screen.'
    : `Its pixels are drawn at ${percentOf(scale)} of those of your screen.`;

/** How much of the picture the window has room for. */
const partly = ({ rooms: { here }, screen }: Asked, { size }: Showing): string => {
  if (fits(size, here)) {
    return '';
  }
  const [across, down] = screen.pixels;
  const seen = scaled(here, across / size.across);
  return ` This window has room for ${whole(Math.min(seen.across, across))} x ${whole(Math.min(seen.down, down))} of its ${whole(across)} x ${whole(down)}.`;
};

const SAYS: Readonly<Record<Showing['kind'], (own: string, asked: Asked, showing: Showing) => string>> = {
  fit: (own) => `${capital(own)}. Shown as large as it fits here.`,
  real: (own, asked, showing) =>
    showing.isCut === true
      ? `Real size, in part: ${own}, and here is room for ${roomOf(asked)}. Drag it, or hold Space over it and drag.${finely(showing)}`
      : `Real size: ${own}.${finely(showing)}`,
  scaled: (own, asked, showing) => `${capital(own)}. ${pixelsAt(scaleOf(asked, showing))}${partly(asked, showing)}`,
  untold: (own) => `${capital(own)}. Type the inches of your own screen to see it in this size.`,
};

/** No browser tells its zoom, and sometimes it cannot be worked out. */
const unsurely = ({ viewer: { isSure } }: Asked, { kind }: Showing): string =>
  isSure || kind !== 'real' ? '' : ' The zoom of the browser is not known: it is true at 100%.';

const wordsOf = (asked: Asked, showing: Showing): string => {
  const own = `${nameOf(asked)} is ${sides(centimetresOf(asked.screen, asked.diagonal))}`;
  return `${SAYS[showing.kind](own, asked, showing)}${unsurely(asked, showing)}`;
};

export { ONES, wordsOf };
