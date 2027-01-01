// Which device the screen of the viewer is like, by its shape and its inches. No browser tells the inches; they are reckoned,
// Until he has typed them.
import { acrossCorners, largest } from '#preview/screen/real-size/reckoned/sizes.ts';
import type { Size } from '#preview/screen/real-size/reckoned/sizes.ts';
import { FIRST } from '#preview/screen/screens.ts';
import type { Device, Screen } from '#preview/screen/screens.ts';

/** What the rule asks of a screen of the design. */
type Shape = Pick<Screen, 'across' | 'device' | 'down' | 'startsAt'> & { readonly smallest: readonly number[] };

interface Seen {
  readonly inches: number;
  /** It is held in the hands: nothing but fingers points at it. */
  readonly isHeld: boolean;
  readonly size: Size;
}

/** So many page pixels are meant to be an inch, and the systems of computers scale their screens for it. */
const PIXELS_FOR_AN_INCH = 96;
/** Two screens have the same shape when neither ratio is further from the other than by the rounding of their pixels. */
const ROUNDED = 0.02;

/** At the browser's own zoom, in which a screen has as many page pixels as its system says. */
const inchesOf = (size: Size): number => acrossCorners(size) / PIXELS_FOR_AN_INCH;

const isLike = ({ across, down, startsAt = Infinity }: Shape, { inches, size }: Seen): boolean =>
  inches >= startsAt && Math.abs((size.across * down) / (size.down * across) - 1) <= ROUNDED;

/** The smallest tablet of the design is the border between the two that are held. */
const heldOne = (screens: readonly Shape[], { across, down }: Size): Device => {
  const [, low = 0] = screens.find(({ device }) => device === 'Tablet')?.smallest ?? [];
  return Math.min(across, down) >= Math.floor(low) ? 'Tablet' : 'Phone';
};

const kindOf = (screens: readonly Shape[], seen: Seen): Device =>
  seen.isHeld ? heldOne(screens, seen.size) : (screens.find((screen) => isLike(screen, seen))?.device ?? FIRST);

/** How many page pixels a unit has over the whole screen. */
const scaleOnWhole = ({ growsFrom: [across, down] }: Screen, whole: Size): number =>
  Math.max(1, largest({ across, down }, whole));

export { inchesOf, kindOf, scaleOnWhole };
export type { Seen };
