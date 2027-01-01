// The ways to play on the first page: each is as large as the others, in every size of screen.
import { describe, expect, it } from 'vitest';
import type { Screen } from '#testing/listed-screens.ts';
import { SCREENS } from '#testing/listed-screens.ts';
import { outside, rectOf, shown } from './shown-menu.ts';
import { WAYS } from './ways.ts';

/** Windows on which the menu was shown to others, beside those of the list. */
const SHOWN: readonly Screen[] = [
  { high: 720, input: 'pointer', name: 'window 1280x720', wide: 1280 },
  { high: 768, input: 'pointer', name: 'window 1366x768', wide: 1366 },
  { high: 960, input: 'pointer', name: 'window 1920x960', wide: 1920 },
  { high: 2020, input: 'pointer', name: 'window 3840x2020', wide: 3840 },
  { high: 844, input: 'touch', name: 'phone 390x844', wide: 390 },
  { high: 390, input: 'touch', name: 'phone 844x390, lying', wide: 844 },
];

/** Width and height, the sign before the words and the one after them, the name and the note. */
const THINGS = 6;
/** The browser places edges on parts of a pixel, and no player sees as little. */
const UNSEEN = 0.1;

/** How large a way is, and each thing in it: its signs, its name and its note. */
const sizeOf = (way: Element): readonly number[] => {
  const { height, width } = way.getBoundingClientRect();
  const signs = [...way.querySelectorAll('svg:not(:has(pattern))')].map((sign) => sign.getBoundingClientRect().width);
  const words = [...way.querySelectorAll('span[title]')].map((word) =>
    Number(getComputedStyle(word).fontSize.replace('px', '')),
  );
  return [width, height, ...signs, ...words];
};

/** By how much the largest is larger than the smallest, in each of their sizes. */
const spreadOf = (ways: readonly Element[]): readonly number[] => {
  const sizes = ways.map((way) => sizeOf(way));
  return (sizes[0] ?? []).map((_, index) => {
    const each = sizes.map((size) => size[index] ?? Number.NaN);
    return Math.max(...each) - Math.min(...each);
  });
};

describe('the ways to play', () => {
  it.each([...SHOWN, ...SCREENS])('are all of one size and stand whole on $name', async (screen) => {
    expect.hasAssertions();

    const place = await shown(screen);
    const ways = [...place.querySelectorAll('section button')];

    expect(ways).toHaveLength(WAYS.length);
    expect(spreadOf(ways)).toHaveLength(THINGS);
    expect(spreadOf(ways).filter((spread) => !(spread < UNSEEN))).toStrictEqual([]);
    expect(outside(ways, rectOf(place, 'section'))).toStrictEqual([]);
  });
});
