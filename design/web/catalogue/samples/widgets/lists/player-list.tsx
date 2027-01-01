// The list for few and for many places, with each room that a line can have.
import { placesOf } from '#catalogue/players.ts';
import type { Sample, Scene } from '#catalogue/sample.ts';

const ROOMS = ['wide', 'middle', 'narrow'] as const;

const TWO = 2;
const ONE_COLUMN = 8;
const HALVES = 12;
const FULL = 16;

const scenes = ROOMS.flatMap((room) =>
  [TWO, ONE_COLUMN, HALVES, FULL].map((count): readonly [string, Scene] => [
    `${String(count)} places, ${room}`,
    { given: { room, rows: placesOf(count) } },
  ]),
);

const sample: Sample = {
  given: { observers: 2, rows: placesOf(ONE_COLUMN) },
  layout: 'column',
  scenes: Object.fromEntries(scenes),
};

export { sample };
