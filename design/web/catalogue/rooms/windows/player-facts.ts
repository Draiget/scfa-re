// What the room knows of each player it shows.
// How far his rating may be off, how many games it stands on, and its score stand here. The people are those of the demo room, as the drawn example keeps them.
import type { Seat } from '#catalogue/rooms/roster-seats.ts';

interface Known {
  readonly cpu: number;
  readonly deviation: number;
  readonly games: number;
  readonly slowest: number;
  readonly speed: NonNullable<Seat['speed']>;
  readonly usual: number;
}

/** How far the rating of a player the room knows nothing of may be off. */
const DEFAULT_DEVIATION = 60;

const KNOWN: Readonly<Record<string, Known>> = {
  Draiget: { cpu: 96, deviation: 61, games: 1120, slowest: 5, speed: 'fast', usual: 8 },
  M3RT1N99: { cpu: 214, deviation: 160, games: 48, slowest: -1, speed: 'slow', usual: 3 },
  SergiusDu: { cpu: 118, deviation: 84, games: 214, slowest: 3, speed: 'fast', usual: 6 },
  WinoGarcia: { cpu: 152, deviation: 77, games: 387, slowest: 1, speed: 'dips', usual: 5 },
};

/** How far the rating of a place may be off: the room's own where it has one, else what it knows of the player. */
const deviationOf = (seat: Seat): number => seat.deviation ?? KNOWN[seat.name ?? '']?.deviation ?? DEFAULT_DEVIATION;

export { DEFAULT_DEVIATION, KNOWN, deviationOf };
