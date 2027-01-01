// Which point of a picture lies in the middle of the canvas, and where the picture stands for that. A point is told in parts
// Of the picture, from 0 to 1, so it is the same one at every scale.
import { fits } from '#preview/screen/real-size/reckoned/sizes.ts';
import type { Size } from '#preview/screen/real-size/reckoned/sizes.ts';

/** The picture and the canvas, in page pixels. */
interface Lying {
  readonly room: Size;
  readonly size: Size;
}

const HALF = 0.5;
const CENTRE: Size = { across: HALF, down: HALF };

/** What is smaller than the canvas lies in its middle; the edge of what is larger never comes into it. */
const heldOn = (middle: number, size: number, room: number): number => {
  if (size <= room) {
    return HALF;
  }
  const seen = room / size / 2;
  return Math.min(Math.max(middle, seen), 1 - seen);
};

const held = (middle: Size, { room, size }: Lying): Size => ({
  across: heldOn(middle.across, size.across, room.across),
  down: heldOn(middle.down, size.down, room.down),
});

/** Where the upper left corner of the picture stands in the canvas. */
const startOf = (middle: Size, { room, size }: Lying): Size => ({
  across: room.across / 2 - middle.across * size.across,
  down: room.down / 2 - middle.down * size.down,
});

/** The picture is `grown` times as large as before, and its point `at` stays where it is. */
const zoomed = (middle: Size, at: Size, grown: number): Size => ({
  across: at.across + (middle.across - at.across) / grown,
  down: at.down + (middle.down - at.down) / grown,
});

/** The picture is moved by so many page pixels. */
const moved = (middle: Size, by: Size, size: Size): Size => ({
  across: middle.across - by.across / size.across,
  down: middle.down - by.down / size.down,
});

/** Some of the picture is cut off at the edge of the canvas. */
const isCut = ({ room, size }: Lying): boolean => !fits(size, room);

export { CENTRE, held, isCut, moved, startOf, zoomed };
export type { Lying };
