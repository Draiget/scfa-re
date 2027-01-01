// What each key does with the map: + and - bring it nearer and back, 0 shows the whole, and the arrows move it.
import { WHOLE, moved, nearer } from './part-of-map.ts';
import type { Point, View } from './part-of-map.ts';

const MIDDLE: Point = { x: 0.5, y: 0.5 };
const NEARER = 1.5;
/** How far an arrow moves the map, as a share of its square. */
const STEP = 0.2;

const move =
  (way: Point) =>
  (from: View): View =>
    moved(from, way);

const closer = (from: View): View => nearer(from, NEARER, MIDDLE);
const further = (from: View): View => nearer(from, 1 / NEARER, MIDDLE);

const KEYS: ReadonlyMap<string, (from: View) => View> = new Map([
  ['+', closer],
  // The key of + without Shift.
  ['=', closer],
  ['-', further],
  ['0', (): View => WHOLE],
]);

const ARROWS: ReadonlyMap<string, (from: View) => View> = new Map([
  ['ArrowDown', move({ x: 0, y: -STEP })],
  ['ArrowLeft', move({ x: STEP, y: 0 })],
  ['ArrowRight', move({ x: -STEP, y: 0 })],
  ['ArrowUp', move({ x: 0, y: STEP })],
]);

/** What is seen after a key. None for a key that is not meant for the map: with the whole of it seen, no arrow moves it. */
const afterKey = (key: string, seen: View): ((from: View) => View) | undefined =>
  KEYS.get(key) ?? (seen.scale > WHOLE.scale ? ARROWS.get(key) : undefined);

export { afterKey };
