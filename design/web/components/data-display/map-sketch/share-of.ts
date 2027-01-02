// Share: how far along an edge of the map a point lies.
const HUNDRED = 100;

/** A share of the square, as the lengths of a drawing are written. */
const shareOf = (share: number): string => `${String(share * HUNDRED)}%`;

export { shareOf };
