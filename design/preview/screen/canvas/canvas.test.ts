// Where a picture stands on its canvas, which scales the slider has, and what is believed of a page in the frame.
import { describe, expect, it } from 'vitest';
import type { Size } from '#preview/screen/real-size/reckoned/sizes.ts';
import { scaled } from '#preview/screen/real-size/reckoned/sizes.ts';
import cases from './canvas.json' with { type: 'json' };
import { held, isCut, moved, startOf, zoomed } from './middle.ts';
import { ENDS, allowedScale, isScale, scaleAt, shownPlaceOf } from './slide.ts';
import { toldIn } from './told.ts';

const sizeOf = ([across = 0, down = 0]: readonly number[]): Size => ({ across, down });
const ROOM = sizeOf(cases.room);
const LARGE = sizeOf(cases.large);
const MIDDLE = sizeOf(cases.middle);

/** Where a point of the picture, told in parts of it, stands on the canvas. */
const placeOf = (point: Size, middle: Size, size: Size): Size => {
  const start = startOf(middle, { room: ROOM, size });
  return { across: start.across + point.across * size.across, down: start.down + point.down * size.down };
};

describe('a picture on the canvas', () => {
  it.each(cases.held)('$when', ({ middle, room, size, start }) => {
    const lying = { room: sizeOf(room), size: sizeOf(size) };
    const is = held(sizeOf(middle), lying);

    expect(startOf(is, lying)).toStrictEqual(sizeOf(start));
  });

  it.each(cases.turned)('keeps the point $at in its place when it grows by $grown', ({ at, grown }) => {
    const point = sizeOf(at);
    const before = placeOf(point, MIDDLE, LARGE);
    const after = placeOf(point, zoomed(MIDDLE, point, grown), scaled(LARGE, grown));

    expect(after.across).toBeCloseTo(before.across);
    expect(after.down).toBeCloseTo(before.down);
  });

  it('goes on as far as the hand', () => {
    const by = sizeOf(cases.hand);
    const before = placeOf(MIDDLE, MIDDLE, LARGE);
    const after = placeOf(MIDDLE, moved(MIDDLE, by, LARGE), LARGE);

    expect(after.across - before.across).toBeCloseTo(by.across);
    expect(after.down - before.down).toBeCloseTo(by.down);
  });

  it('is cut when it is larger in one direction', () => {
    const cut = cases.sizes.map((size) => isCut({ room: ROOM, size: sizeOf(size) }));

    expect(cut).toStrictEqual([false, true, true]);
  });
});

describe('the slider', () => {
  it('has 100% as a place, and no step that stands still or goes back', () => {
    const scales = Array.from({ length: ENDS.last - ENDS.first + 1 }, (_, step) => scaleAt(ENDS.first + step));

    expect(scales).toContain(1);
    expect(new Set(scales).size).toBe(scales.length);
    expect(scales).toStrictEqual(scales.toSorted((one, other) => one - other));
    expect(scales.map((scale) => shownPlaceOf(scale))).toStrictEqual(scales.map((_, step) => ENDS.first + step));
  });

  it.each(cases.slides)('makes $told of $scale', ({ scale, told }) => {
    expect(allowedScale(scale)).toBe(told);
    expect([isScale(told)]).toStrictEqual([true]);
  });

  it.each(cases.noScales)('has no %s', (scale) => {
    expect([isScale(Number(scale))]).toStrictEqual([false]);
  });
});

describe('what the page in the frame tells', () => {
  it.each(cases.told)('is heard: %j', (told) => {
    expect(toldIn(told)).toStrictEqual(told);
  });

  it.each(cases.untold)('is not heard: %j', (told) => {
    expect(toldIn(told)).toBeUndefined();
  });
});
