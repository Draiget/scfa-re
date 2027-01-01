// The scales that somebody may pick, and their places on the slider. Each step of it makes the picture larger by the same
// Part, so that it is as fine with small scales as with large ones; 100% is a place of its own.
const LEAST = 0.05;
const MOST = 8;
const GROWTH = 1.025;
const STEP = Math.log(GROWTH);
/** A scale stands in the address in hundredths of a percent. */
const FINE = 10_000;

const isScale = (scale: number): boolean => scale >= LEAST && scale <= MOST;

/** As it can be written down, and within what may be picked. */
const allowedScale = (scale: number): number => Math.round(Math.min(Math.max(scale, LEAST), MOST) * FINE) / FINE;

const placeOf = (scale: number): number => Math.round(Math.log(scale) / STEP);

const scaleAt = (place: number): number => allowedScale(Math.exp(place * STEP));

const ENDS = { first: placeOf(LEAST), last: placeOf(MOST) } as const;

/** Nothing is drawn yet, and then the slider stands at its beginning. */
const shownPlaceOf = (scale: number): number => (scale === 0 ? ENDS.first : placeOf(scale));

export { ENDS, allowedScale, isScale, scaleAt, shownPlaceOf };
