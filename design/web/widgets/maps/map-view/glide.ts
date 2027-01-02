// Glide: the view that is seen on its way to the view that is asked for: each frame goes the same share of what is left for the
// Same time, so the map follows a hand and a wheel without a jump, as fast on a screen of any rate.
import { WHOLE, onTheWay } from './part-of-map.ts';
import type { View } from './part-of-map.ts';

const A_SECOND = 1000;
/** What is left shrinks to an e-th in half of the time of the glide, so after the whole of it seven eighths of the way are done. */
const HALF = 0.5;
const SECONDS = /^(?<seconds>[\d.]+)s/u;

interface Glide {
  /** Goes to what follows from the view that was asked for last. */
  readonly go: (after: (from: View) => View) => void;
  /** Where the glide ends. */
  readonly goal: () => View;
  /** The whole map, at once. */
  readonly reset: () => void;
}

/** The time of a glide as the sheet says it: none with less motion. */
const timeOf = (frame: Element): number =>
  Number(SECONDS.exec(getComputedStyle(frame).transitionDuration)?.groups?.['seconds'] ?? 0) * A_SECOND * HALF;

const shareAfter = (passed: number, time: number): number => (time > 0 ? 1 - Math.exp(-passed / time) : 1);

/** `frame` is the square when it is there; `show` is given each view that is seen on the way. */
const glideOf = (frame: () => Element | null, show: (view: View) => void): Glide => {
  let goal = WHOLE;
  let seen = WHOLE;
  /** What the browser calls the frame that is asked for: 0 is none. */
  let running = 0;
  let before = 0;
  let time = 0;
  const step = (now: number): void => {
    seen = onTheWay(seen, goal, shareAfter(Math.max(0, now - before), time));
    before = now;
    running = seen === goal ? 0 : requestAnimationFrame(step);
    show(seen);
  };
  return {
    go: (after): void => {
      goal = after(goal);
      const square = frame();
      if (running === 0 && square !== null) {
        before = performance.now();
        time = timeOf(square);
        running = requestAnimationFrame(step);
      }
    },
    goal: () => goal,
    reset: (): void => {
      if (running !== 0) {
        cancelAnimationFrame(running);
        running = 0;
      }
      goal = WHOLE;
      seen = WHOLE;
      show(WHOLE);
    },
  };
};

export { glideOf };
export type { Glide };
