// The nearest box on one side of another, as a person looking in that direction takes it: what lies straight ahead comes before
// What is nearer but lies aside.

/** Where the sides of something stand on the screen. */
interface Box {
  readonly bottom: number;
  readonly left: number;
  readonly right: number;
  readonly top: number;
}

type Side = 'down' | 'left' | 'right' | 'up';

/** By so much, in pixels, two boxes may lie over each other and still lie side by side. */
const OVERLAP = 3;
/** What lies aside counts as if it were so many times as far away. */
const ASIDE = 3;

/** How far the box lies ahead on each side. */
const AHEAD: Readonly<Record<Side, (from: Box, to: Box) => number>> = {
  down: (from, to) => to.top - from.bottom,
  left: (from, to) => from.left - to.right,
  right: (from, to) => to.left - from.right,
  up: (from, to) => from.top - to.bottom,
};

/** How far the middle of the one lies outside of the other, across the direction. */
const asideOf = (from: Box, to: Box, side: Side): number => {
  if (side === 'left' || side === 'right') {
    const middle = (from.top + from.bottom) / 2;
    return Math.max(0, to.top - middle, middle - to.bottom);
  }
  const middle = (from.left + from.right) / 2;
  return Math.max(0, to.left - middle, middle - to.right);
};

/** The place of the nearest box in the list. None where nothing lies on that side. */
const nearestOnSide = (from: Box, boxes: readonly Box[], side: Side): number | undefined => {
  const costs = boxes.map((to) => {
    const ahead = AHEAD[side](from, to);
    return ahead < -OVERLAP ? Infinity : Math.max(0, ahead) + asideOf(from, to, side) * ASIDE;
  });
  const least = Math.min(...costs);
  return least === Infinity ? undefined : costs.indexOf(least);
};

export { nearestOnSide };
export type { Box, Side };
