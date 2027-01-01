// Seen part: which part of the map its square shows.
interface SeenPart {
  /** How often the map is as wide as its square. */
  readonly scale: number;
  /** Where the left edge of the map lies, as a share of the square from its left edge. */
  readonly x: number;
  /** Where the upper edge of the map lies, as a share of the square from its upper edge. */
  readonly y: number;
}

const WHOLE: SeenPart = { scale: 1, x: 0, y: 0 };

export { WHOLE };
export type { SeenPart };
