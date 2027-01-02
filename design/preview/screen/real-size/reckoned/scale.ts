// How large the pixels of a picked resolution are drawn: 1 when one of them is one pixel of the screen before the viewer.
import { scaleOnWhole } from '#preview/screen/this-screen/kind-of-screen.ts';
import type { Asked, Showing } from './showing.ts';
import { largest, scaled } from './sizes.ts';
import type { Size } from './sizes.ts';

const HUNDRED = 100;

const scaleOf = ({ screen, viewer: { ratio } }: Asked, { size }: Showing): number => {
  const [pixels] = screen.pixels;
  return (size.across * ratio) / pixels;
};

/** How many page pixels one unit has in a filled window: as many as on the whole screen of the viewer, and fewer only in a
 * room that is smaller than every screen of the device. */
const filledScaleOf = ({ rooms, screen, viewer: { size } }: Asked): number => {
  const [across, down] = screen.smallest;
  return Math.min(scaleOnWhole(screen, size), largest({ across, down }, rooms.here));
};

/** What the page counts in such a window. Nothing until the room is measured. */
const filledUnitsOf = (asked: Asked): Size => {
  const scale = filledScaleOf(asked);
  return scale === 0 ? asked.rooms.here : scaled(asked.rooms.here, 1 / scale);
};

/** Nothing until the room is measured. */
const percentOf = (scale: number): string => (scale === 0 ? '' : `${String(Math.round(scale * HUNDRED))}%`);

export { filledScaleOf, filledUnitsOf, percentOf, scaleOf };
