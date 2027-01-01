// Part of the map: which part is seen after it came nearer or was moved. All lengths are shares of the square, so they hold for
// A square of any size.

/** Which part of the map its square shows. */
interface View {
  /** How often the map is as wide as its square. */
  readonly scale: number;
  /** Where the left edge of the map lies, from the left edge of the square. */
  readonly x: number;
  /** Where the upper edge of the map lies, from the upper edge of the square. */
  readonly y: number;
}

const WHOLE: View = { scale: 1, x: 0, y: 0 };

/** A point of the square, or a way across it. */
interface Point {
  readonly x: number;
  readonly y: number;
}

/** So near that a deposit stands apart from the next one on the largest maps. */
const NEAREST = 8;
/** Less than a pixel of the largest square. */
const SAME = 0.0002;

const between = (least: number, value: number, most: number): number => Math.min(most, Math.max(least, value));

/** The map has no part beyond its edges. */
const kept = ({ scale, x, y }: View): View => ({
  scale,
  x: between(1 - scale, x, 0),
  y: between(1 - scale, y, 0),
});

/** The map `by` times as large, with what lies at the point where it is. */
const nearer = (view: View, by: number, at: Point): View => {
  const scale = between(WHOLE.scale, view.scale * by, NEAREST);
  const grown = scale / view.scale;
  return kept({ scale, x: at.x - (at.x - view.x) * grown, y: at.y - (at.y - view.y) * grown });
};

const moved = (view: View, way: Point): View => kept({ ...view, x: view.x + way.x, y: view.y + way.y });

/** The view after a share of the way from one to the other. */
const onTheWay = (from: View, to: View, share: number): View => {
  const part = (key: keyof View): number => from[key] + (to[key] - from[key]) * share;
  const next = { scale: part('scale'), x: part('x'), y: part('y') };
  const far = Math.max(Math.abs(to.scale - next.scale), Math.abs(to.x - next.x), Math.abs(to.y - next.y));
  return far < SAME ? to : next;
};

export { WHOLE, moved, nearer, onTheWay };
export type { Point, View };
