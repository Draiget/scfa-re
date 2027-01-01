// Hand: what a mouse, fingers and a wheel do with the map: each answer is a part of the map that is seen next.
import type { Glide } from './glide.ts';
import { WHOLE, moved, nearer } from './part-of-map.ts';
import type { Point } from './part-of-map.ts';

/** What of the square is asked for. */
interface Square {
  readonly getBoundingClientRect: () => Readonly<Record<'height' | 'left' | 'top' | 'width', number>>;
  readonly offsetHeight: number;
  readonly offsetWidth: number;
  readonly setPointerCapture: (pointer: number) => void;
}

/** What of a click is asked for. */
interface Click {
  readonly clientX: number;
  readonly clientY: number;
  readonly currentTarget: Square;
  /** How many clicks the browser counts in this press: two where a double click lands. Keys give none. */
  readonly detail: number;
  readonly stopPropagation: () => void;
  readonly target: unknown;
  readonly timeStamp: number;
}

/** What of a finger on the map, or of a mouse, is asked for. */
interface Touch extends Click {
  readonly button: number;
  readonly buttons: number;
  readonly pointerId: number;
}

/** What of a wheel is asked for. */
interface Turn extends Click {
  readonly ctrlKey: boolean;
  readonly deltaMode: number;
  readonly deltaY: number;
  readonly preventDefault: () => void;
}

/** How much nearer one unit of a wheel brings the map, and one of a trackpad on which two fingers move apart. */
const PER_UNIT = 0.0022;
const PER_PINCH = 0.01;
/** A wheel that counts in lines goes this many units with each. */
const LINE = 30;
const TWICE = 2;
/** A hand trembles this far without a drag, in the units of a style sheet. */
const STILL = 4;
/** Two taps on one place within this many thousandths of a second are one double tap. */
const AGAIN_MS = 500;

const pointOf = ({ clientX, clientY }: Click): Point => ({ x: clientX, y: clientY });

const wayOf = (from: Point, to: Point): Point => ({ x: to.x - from.x, y: to.y - from.y });

const lengthOf = ({ x, y }: Point): number => Math.hypot(x, y);

const middleOf = (one: Point, other: Point): Point => ({ x: (one.x + other.x) / TWICE, y: (one.y + other.y) / TWICE });

/** Where a point of the window lies in the square. */
const inSquare = (square: Square, { x, y }: Point): Point => {
  const { height, left, top, width } = square.getBoundingClientRect();
  return { x: (x - left) / width, y: (y - top) / height };
};

/** A way in the window as shares of the square. */
const acrossSquare = (square: Square, { x, y }: Point): Point => ({
  x: x / square.offsetWidth,
  y: y / square.offsetHeight,
});

const isOnButton = ({ target }: Click): boolean => target instanceof Element && target.closest('button') !== null;

interface Hand {
  readonly onClickCapture: (event: Click) => void;
  readonly onDblClick: (event: Click) => void;
  readonly onPointerCancel: (event: Touch) => void;
  readonly onPointerDown: (event: Touch) => void;
  readonly onPointerMove: (event: Touch) => void;
  readonly onPointerUp: (event: Touch) => void;
  readonly onWheel: (event: Turn) => void;
}

const handOf = ({ go, goal }: Glide): Hand => {
  /** Where each finger, or the mouse with its button down, was last. */
  const fingers = new Map<number, Point>();
  let dragged = false;
  /** Where the two fingers began, against which their stillness is judged. Read only once `pinchBegan`. */
  let pinchFrom: { readonly distance: number; readonly middle: Point } = { distance: 0, middle: { x: 0, y: 0 } };
  let pinchBegan = false;
  /** The last click that reached what it landed on, against which a second tap is judged. Read only once `tapped`. */
  let lastTap: { readonly at: number; readonly point: Point; readonly target: unknown } = {
    at: 0,
    point: { x: 0, y: 0 },
    target: {},
  };
  let tapped = false;
  const letGo = ({ pointerId }: Touch): void => {
    fingers.delete(pointerId);
    if (fingers.size < TWICE) {
      pinchBegan = false;
    }
  };
  const pinch = (square: Square, [was, now]: readonly [Point, Point], other: Point): void => {
    const by = lengthOf(wayOf(other, now)) / Math.max(1, lengthOf(wayOf(other, was)));
    const middle = middleOf(was, other);
    const way = acrossSquare(square, wayOf(middle, middleOf(now, other)));
    go((from) => moved(nearer(from, by, inSquare(square, middle)), way));
  };
  /**
   * With the whole map seen, one finger has nothing to move: its sheet lets the page scroll under it, and only a
   * Click is meant here. Magnified, one finger moves the map.
   */
  const isDrag = (way: Point): boolean => dragged || (goal().scale > WHOLE.scale && lengthOf(way) > STILL);
  /** Whether the two fingers together have still not moved past a tremble from where they began. */
  const isStillPinch = (was: Point, now: Point, other: Point): boolean => {
    if (!pinchBegan) {
      pinchFrom = { distance: lengthOf(wayOf(was, other)), middle: middleOf(was, other) };
      pinchBegan = true;
    }
    const by = Math.abs(lengthOf(wayOf(other, now)) - pinchFrom.distance);
    const shifted = lengthOf(wayOf(pinchFrom.middle, middleOf(now, other)));
    return by <= STILL && shifted <= STILL;
  };
  return {
    // A drag ends with a click on what is under the hand, which nobody meant. A second tap on one place within
    // A double tap's span is the same tap again: what it landed on is chosen once, never twice. A click the keys
    // Give has no count, and is always a press of its own.
    onClickCapture: (event): void => {
      if (dragged) {
        event.stopPropagation();
        dragged = false;
        tapped = false;
        return;
      }
      const point = pointOf(event);
      const samePlace =
        tapped &&
        event.detail !== 0 &&
        event.target === lastTap.target &&
        (event.detail >= TWICE ||
          (event.timeStamp - lastTap.at <= AGAIN_MS && lengthOf(wayOf(lastTap.point, point)) <= STILL));
      if (samePlace) {
        event.stopPropagation();
        tapped = false;
        return;
      }
      lastTap = { at: event.timeStamp, point, target: event.target };
      tapped = true;
    },
    // On a button — a place mark is one — a double click never magnifies; its choosing was settled above.
    onDblClick: (event): void => {
      if (!isOnButton(event)) {
        const at = inSquare(event.currentTarget, pointOf(event));
        go((from) => nearer(from, TWICE, at));
      }
    },
    onPointerCancel: letGo,
    onPointerDown: (event): void => {
      if (event.button === 0) {
        dragged &&= fingers.size > 0;
        fingers.set(event.pointerId, pointOf(event));
        if (fingers.size === TWICE) {
          pinchBegan = false;
        }
      }
    },
    onPointerMove: (event): void => {
      const { buttons, currentTarget: square, pointerId } = event;
      const was = fingers.get(pointerId);
      // The button of a mouse can be let go outside the window.
      if (was === undefined || buttons === 0) {
        letGo(event);
        return;
      }
      const now = pointOf(event);
      const other = [...fingers].find(([finger]) => finger !== pointerId)?.[1];
      if (other === undefined && !isDrag(wayOf(was, now))) {
        return;
      }
      // A second finger within a tremble of where the two began is not yet a pinch.
      if (other !== undefined && !dragged && isStillPinch(was, now, other)) {
        fingers.set(pointerId, now);
        return;
      }
      if (!dragged) {
        dragged = true;
        square.setPointerCapture(pointerId);
      }
      if (other === undefined) {
        const way = acrossSquare(square, wayOf(was, now));
        go((from) => moved(from, way));
      } else {
        pinch(square, [was, now], other);
      }
      fingers.set(pointerId, now);
    },
    onPointerUp: letGo,
    onWheel: (event): void => {
      // Turned over the map, a wheel never scrolls the page, and two fingers on a trackpad never magnify it.
      event.preventDefault();
      const units = event.deltaY * (event.deltaMode === WheelEvent.DOM_DELTA_PIXEL ? 1 : LINE);
      const by = Math.exp(-units * (event.ctrlKey ? PER_PINCH : PER_UNIT));
      const at = inSquare(event.currentTarget, pointOf(event));
      go((from) => nearer(from, by, at));
    },
  };
};

export { handOf };
