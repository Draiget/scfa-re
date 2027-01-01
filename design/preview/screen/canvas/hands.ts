// What two fingers, a touchpad and the wheel with Ctrl or Cmd say about the scale of a picture. It is heard on the canvas and
// In the page of the screen alike, and never zooms the tool.
import type { Size } from '#preview/screen/real-size/reckoned/sizes.ts';
import { endOf } from './ends.ts';
import type { End } from './ends.ts';

/** The picture gets `by` times as large around the point `at`, and goes on by `moved`. */
interface Turn {
  /** In the page that heard it. */
  readonly at: Size;
  readonly by: number;
  /** In pixels of the viewer's screen, which are the same in every page. */
  readonly moved: Size;
}

type Tell = (turn: Turn) => void;

/** What is heard here is kept from the browser, which would zoom the tool. */
interface Heard {
  readonly preventDefault: () => void;
}

interface Turned extends Heard {
  readonly clientX: number;
  readonly clientY: number;
  readonly ctrlKey: boolean;
  readonly deltaMode: number;
  readonly deltaX: number;
  readonly deltaY: number;
  readonly metaKey: boolean;
  readonly target: unknown;
}

interface Finger {
  readonly clientX: number;
  readonly clientY: number;
  readonly screenX: number;
  readonly screenY: number;
}

interface Touched extends Heard {
  readonly touches: { readonly [finger: number]: Finger; readonly length: number };
}

interface Pair {
  readonly apart: number;
  readonly at: Size;
  readonly on: Size;
}

/** Safari alone tells the pinch of a touchpad in this way, with the scale since its beginning. */
interface Pinched extends Heard {
  readonly clientX: number;
  readonly clientY: number;
  readonly scale: number;
  readonly type: string;
}

const STILL: Size = { across: 0, down: 0 };
/** Some browsers tell the wheel in lines. */
const LINE = 16;
/** One notch of a wheel is told as 100 and more, a pinch as a few. */
const NOTCH = 20;
const PART = 0.01;

const turnOfWheel = ({ clientX, clientY, deltaMode, deltaY }: Turned): Turn => {
  const turned = deltaMode === 0 ? deltaY : deltaY * LINE;
  return {
    at: { across: clientX, down: clientY },
    by: Math.exp(-Math.min(Math.max(turned, -NOTCH), NOTCH) * PART),
    moved: STILL,
  };
};

const pairOf = (one: Finger, other: Finger): Pair => ({
  apart: Math.hypot(one.screenX - other.screenX, one.screenY - other.screenY),
  at: { across: (one.clientX + other.clientX) / 2, down: (one.clientY + other.clientY) / 2 },
  on: { across: (one.screenX + other.screenX) / 2, down: (one.screenY + other.screenY) / 2 },
});

const turnOfPair = (before: Pair, { apart, at, on }: Pair): Turn => ({
  at,
  by: before.apart === 0 ? 1 : apart / before.apart,
  moved: { across: on.across - before.on.across, down: on.down - before.on.down },
});

const pairIn = ({ touches: { 0: one, 1: other } }: Touched): Pair | undefined =>
  one === undefined || other === undefined ? undefined : pairOf(one, other);

/** Two events of the same name are told apart by what they carry. */
const isPinched = (event: object): event is Pinched => 'scale' in event;

interface Scrolled {
  readonly at: number;
  readonly by: number;
  readonly how: string;
  readonly more: number;
}

const goes = ({ at, by, how, more }: Scrolled): boolean =>
  by !== 0 && /auto|scroll/u.test(how) && (by > 0 ? at < more - 1 : at > 0);

const isScrolled = (element: Element, { deltaX, deltaY }: Turned): boolean => {
  const { overflowX, overflowY } = getComputedStyle(element);
  return (
    goes({ at: element.scrollTop, by: deltaY, how: overflowY, more: element.scrollHeight - element.clientHeight }) ||
    goes({ at: element.scrollLeft, by: deltaX, how: overflowX, more: element.scrollWidth - element.clientWidth })
  );
};

/** A list under the hand is scrolled before the picture is moved. */
const isForList = (event: Turned, place: HTMLElement): boolean => {
  let under = event.target instanceof Element ? event.target : undefined;
  while (under !== undefined && under !== place) {
    if (isScrolled(under, event)) {
      return true;
    }
    under = under.parentElement ?? undefined;
  }
  return false;
};

const watchWheel = (place: HTMLElement, tell: Tell): End => {
  const over = new AbortController();
  const how = { passive: false, signal: over.signal };
  const turn = (event: Turned): void => {
    if (event.ctrlKey || event.metaKey) {
      event.preventDefault();
      tell(turnOfWheel(event));
    } else if (!isForList(event, place)) {
      const { clientX, clientY, deltaX, deltaY } = event;
      tell({ at: { across: clientX, down: clientY }, by: 1, moved: { across: -deltaX, down: -deltaY } });
    }
  };
  place.addEventListener('wheel', turn, how);
  return (): void => {
    over.abort();
  };
};

const watchFingers = (place: HTMLElement, tell: Tell): End => {
  const over = new AbortController();
  const how = { passive: false, signal: over.signal };
  const none: { readonly pair?: Pair | undefined } = {};
  let last = none;
  const touch = (event: Touched): void => {
    const { pair: before } = last;
    const pair = pairIn(event);
    last = { pair };
    if (pair !== undefined) {
      event.preventDefault();
      if (before !== undefined) {
        tell(turnOfPair(before, pair));
      }
    }
  };
  place.addEventListener('touchstart', touch, how);
  place.addEventListener('touchmove', touch, how);
  place.addEventListener('touchend', touch, how);
  place.addEventListener('touchcancel', touch, how);
  return (): void => {
    over.abort();
  };
};

const watchPinch = (place: HTMLElement, tell: Tell): End => {
  const over = new AbortController();
  const how = { passive: false, signal: over.signal };
  let last = 1;
  let fingers = 0;
  // The browser of a phone tells two fingers in both ways.
  const count = ({ touches }: Touched): void => {
    fingers = touches.length;
  };
  const pinch = (event: object): void => {
    if (!isPinched(event)) {
      return;
    }
    const { clientX, clientY, scale, type } = event;
    event.preventDefault();
    if (type === 'gesturechange' && fingers === 0) {
      tell({ at: { across: clientX, down: clientY }, by: scale / last, moved: STILL });
    }
    last = scale;
  };
  place.addEventListener('touchstart', count, how);
  place.addEventListener('touchend', count, how);
  place.addEventListener('touchcancel', count, how);
  place.addEventListener('gesturestart', pinch, how);
  place.addEventListener('gesturechange', pinch, how);
  return (): void => {
    over.abort();
  };
};

/** Until the returned function is called. */
const watchHands = (place: HTMLElement, tell: Tell): End =>
  endOf([watchWheel(place, tell), watchFingers(place, tell), watchPinch(place, tell)]);

export { watchHands };
export type { Tell, Turn };
