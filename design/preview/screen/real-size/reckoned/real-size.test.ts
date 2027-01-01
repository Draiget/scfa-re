// The real size is worked out from two diagonals: each case of fitting, of zoom and of what somebody types.
import { describe, expect, it } from 'vitest';
import type { Screen } from '#preview/screen/screens.ts';
import cases from './cases.json';
import { percentOf, scaleOf } from './scale.ts';
import { showingOf } from './showing.ts';
import type { Asked, Rooms, Showing } from './showing.ts';
import { cardWidthOn, diagonalByCard, diagonalIn } from './sizes.ts';
import { wordsOf } from './words.ts';
import { zoomOf } from './zoom.ts';

const [across = 0, down = 0] = cases.phone.pixels;
const PHONE: Screen = {
  ...cases.phone,
  device: 'Phone',
  growsFrom: [cases.phone.across, cases.phone.down],
  pixels: [across, down],
  smallest: [cases.phone.across, cases.phone.down],
};

const { square: SQUARE, television: TV } = cases;
const TIGHT = cases['one-pixel-less'];
const WIDE = { across: 3840, down: 2160 };
const MORE = { across: SQUARE.across + 1, down: SQUARE.down + 1 };
const ON_50 = { inches: 50, isSure: true, ratio: 1, size: WIDE };
/** Decimals to which an answer that was worked out by hand is right. */
const ROUGHLY = 1;
const EXACTLY = 6;

const roomsOf = (room: Rooms['here']): Rooms => ({ here: room, whole: room });

const asked = (change: Partial<Asked>): Asked => ({
  diagonal: PHONE.diagonal,
  rooms: roomsOf(WIDE),
  screen: PHONE,
  viewer: ON_50,
  wish: 'real',
  ...change,
});

/** A screen as wide as high, before one whose page pixels are easy to reckon with. */
const square = (here: Rooms['here'], rooms: Partial<Rooms> = {}): Asked =>
  asked({
    diagonal: SQUARE['inches-across'] * Math.SQRT2,
    rooms: { ...roomsOf(here), ...rooms },
    screen: { ...PHONE, across: SQUARE.across, down: SQUARE.down, pixels: [SQUARE.across, SQUARE.down] },
    viewer: { ...ON_50, inches: Math.hypot(WIDE.across, WIDE.down) / SQUARE['pixels-for-an-inch'] },
  });

const shownOf = (one: Asked): Showing => showingOf(one);
const saidOf = (one: Asked): string => wordsOf(one, showingOf(one));

describe('the real size', () => {
  const onPhone = cases['phone-on-50-inches'];

  it('of a phone with 6.3 inches is 507 pixels across on a screen with 50 inches and 3840 x 2160', () => {
    const { kind, size } = shownOf(asked({}));

    expect(kind).toBe('real');
    expect(size.across).toBeCloseTo(onPhone.across, ROUGHLY);
    expect(size.down).toBeCloseTo(onPhone.down, ROUGHLY);
  });

  it('fits when it is as large as the room, and is cut when one pixel is missing', () => {
    expect(shownOf(square(SQUARE))).toMatchObject({ isCut: false, kind: 'real' });
    expect(shownOf(square(TIGHT))).toMatchObject({
      fitsWhole: false,
      isCut: true,
      kind: 'real',
      size: { across: SQUARE.across },
    });
  });

  it('says that the whole screen of the viewer would give it the room', () => {
    expect(shownOf(square(TIGHT, { whole: MORE }))).toMatchObject({ fitsWhole: true });
  });

  it('is never guessed', () => {
    expect(shownOf(asked({ viewer: { ...ON_50, inches: undefined } })).kind).toBe('untold');
    expect(shownOf(asked({ wish: 'fit' })).kind).toBe('fit');
  });

  it('tells when the shown screen is finer than the one before it', () => {
    expect(shownOf(asked({})).tooFine?.needs).toBeCloseTo(onPhone['pixels-for-an-inch'], ROUGHLY);
    expect(shownOf(square(WIDE)).tooFine).toBeUndefined();
  });
});

describe('the line above a screen', () => {
  const tv = asked({
    diagonal: TV.inches,
    rooms: roomsOf(TV.room),
    screen: { ...PHONE, across: TV.across, device: 'TV', down: TV.down },
    viewer: TV.viewer,
  });

  it('says the sizes and the room', () => {
    expect(saidOf(tv)).toBe(TV.says);
  });

  it('says so when the zoom of the browser is not known, but not where no real size is shown', () => {
    const viewer = { ...ON_50, isSure: false };

    expect(saidOf(asked({ viewer }))).toContain('true at 100%');
    expect(saidOf(asked({ viewer, wish: 'fit' }))).not.toContain('100%');
  });

  it.each(cases.names)('reads well for $inches inches', ({ begins, inches }) => {
    expect(saidOf(asked({ diagonal: inches, wish: 'fit' })).slice(0, begins.length)).toBe(begins);
  });

  it('says how many pixels of it have room here, and nothing of that when all have', () => {
    const { down: low } = TIGHT;

    expect(saidOf({ ...square(TIGHT), wish: 1 })).toContain(
      `room for ${TIGHT.across} x ${low} of its ${SQUARE.across} x ${SQUARE.down}.`,
    );
    expect(saidOf({ ...square(SQUARE), wish: 1 })).toMatch(/One pixel of it is one pixel of your screen\.$/u);
  });
});

describe('a diagonal', () => {
  it.each(['', ' ', '0', '-5', '2.9', '200.1', '1e9', 'Infinity', 'large', '27"'])('is not "%s"', (written) => {
    expect(diagonalIn(written)).toBeUndefined();
  });

  it.each(cases.diagonals)('is "$written"', ({ inches, written }) => {
    expect(diagonalIn(written)).toBe(inches);
  });

  it('found with a bank card is the one on which that card is so wide', () => {
    const wide = cardWidthOn(WIDE, ON_50.inches);

    expect(diagonalByCard(WIDE, wide)).toBeCloseTo(ON_50.inches, EXACTLY);
    expect(wide).toBeCloseTo(cases['card-on-50-inches'], ROUGHLY);
  });
});

describe('the zoom of the browser', () => {
  const HUNDRED = 100;

  it.each(cases.zooms)('is found: $when', ({ percent, widths }) => {
    expect(zoomOf(widths)).toStrictEqual({ factor: percent / HUNDRED, isSure: true });
  });

  it.each(cases.unsure)('is not sure $when', ({ widths }) => {
    expect(zoomOf(widths)).toStrictEqual({ factor: 1, isSure: false });
  });
});

describe('the scale', () => {
  it.each(cases.scales)('of $page-pixels page pixels with $ratio pixels each is "$told"', ({ ratio, told, ...has }) => {
    const drawn = has['page-pixels'];
    const room = roomsOf({ across: drawn, down: WIDE.down });
    const one = asked({ rooms: room, viewer: { ...ON_50, ratio }, wish: 'fit' });
    const scale = scaleOf(one, shownOf(one));

    expect(percentOf(scale)).toBe(told);
  });

  it.each(cases.picked)(
    'of $scale is $scale where one page pixel has $ratio pixels, whatever the room',
    ({ ratio, scale }) => {
      const one = { ...square(TIGHT), viewer: { ...ON_50, ratio }, wish: scale };
      const showing = shownOf(one);

      expect(showing).toMatchObject({ kind: 'scaled', size: { across: (SQUARE.across * scale) / ratio } });
      expect(scaleOf(one, showing)).toBeCloseTo(scale, EXACTLY);
    },
  );
});
