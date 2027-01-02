// Where a panel stands beside what was pressed, in the pixels of the screen. Numbers alone, so that every browser does the same.
// Of a button: below it, else above it, at the pointer. Of a place on the map: to its right, else to its left, else below or above
// It, so that the place stays seen, and the part of the panel that is used most is as high as the place. A panel that grows
// Upwards has its parts turned round for that.

interface Box {
  readonly high: number;
  readonly left: number;
  readonly top: number;
  readonly wide: number;
}

interface Size {
  readonly high: number;
  readonly wide: number;
}

type Side = 'left' | 'middle' | 'right';

/** Which way the panel opened. It is chosen once, so that nothing jumps while the panel is used. */
interface Way {
  readonly side: Side;
  readonly up: boolean;
}

interface Point {
  readonly left: number;
  readonly top: number;
}

/** What is left free between the panel and what was pressed. */
const GAP = 10;
/** What is left free between the panel and the edge of the screen. */
const RIM = 12;
/** How far the panel reaches back from the pointer. */
const BACK = 24;

/** What was pressed, the panel that opens from it, and the screen that both stand on. */
interface Meeting {
  /** Where across the screen the pointer pressed a button. A key has no such point, and the panel begins where the button does. */
  readonly across?: number | undefined;
  readonly at: Box;
  /** How far the middle of the part that is used most stands from the edge of the panel where it stands. */
  readonly near: number;
  /** What was pressed is a place of the map, and no button. */
  readonly onMap: boolean;
  readonly panel: Size;
  readonly screen: Size;
}

const middleOf = (from: number, size: number): number => from + size / 2;

const inside = (from: number, size: number, room: number): number => Math.max(RIM, Math.min(from, room - size - RIM));

const sideOf = ({ at, onMap, panel, screen }: Meeting): Side => {
  if (!onMap) {
    return 'middle';
  }
  if (at.left + at.wide + GAP + panel.wide <= screen.wide - RIM) {
    return 'right';
  }
  return at.left - GAP - panel.wide >= RIM ? 'left' : 'middle';
};

const topsOf = ({ at, near, panel }: Meeting, side: Side): Readonly<Record<'down' | 'up', number>> =>
  side === 'middle'
    ? { down: at.top + at.high + GAP, up: at.top - GAP - panel.high }
    : { down: middleOf(at.top, at.high) - near, up: middleOf(at.top, at.high) + near - panel.high };

const wayOf = (meeting: Meeting): Way => {
  const { at, panel, screen } = meeting;
  const side = sideOf(meeting);
  const tops = topsOf(meeting, side);
  const fits = tops.down + panel.high <= screen.high - RIM;
  return { side, up: !fits && (tops.up >= RIM || middleOf(at.top, at.high) > screen.high / 2) };
};

const leftOf = ({ across, at, onMap, panel }: Meeting, side: Side): number => {
  if (!onMap) {
    return across === undefined ? at.left : across - BACK;
  }
  return {
    left: at.left - GAP - panel.wide,
    middle: middleOf(at.left, at.wide) - panel.wide / 2,
    right: at.left + at.wide + GAP,
  }[side];
};

const pointOf = (meeting: Meeting, { side, up }: Way): Point => {
  const { panel, screen } = meeting;
  const tops = topsOf(meeting, side);
  return {
    left: inside(leftOf(meeting, side), panel.wide, screen.wide),
    top: inside(up ? tops.up : tops.down, panel.high, screen.high),
  };
};

export { pointOf, wayOf };
export type { Box, Meeting, Way };
