// Each page over the room on each kind of screen: every word can be read, and a phone held sideways has its head in one line.
import { describe, expect, it } from 'vitest';
import { needed } from '#catalogue/rooms/shown-map.ts';
import { roomOn } from '#catalogue/rooms/shown-room.ts';
import type { Screen } from '#testing/listed-screens.ts';
import { brokenOn, cutOn, unreadOn } from '#testing/words-of-page.ts';

const FLAT: Screen = { high: 390, input: 'touch', name: 'phone held sideways', wide: 844 };
const SMALLEST: Screen = { high: 360, input: 'touch', name: 'smallest phone held sideways', wide: 640 };
const SCREENS: readonly Screen[] = [
  FLAT,
  SMALLEST,
  { high: 844, input: 'touch', name: 'phone held upright', wide: 390 },
  { high: 768, input: 'pointer', name: 'laptop', wide: 1366 },
  { high: 1080, input: 'pointer', name: 'PC', wide: 1920 },
  { high: 2160, input: 'pointer', name: 'television', wide: 3840 },
];
const PAGES = ['load', 'mods', 'options', 'units'] as const;
const EACH = SCREENS.flatMap((screen) => PAGES.map((page) => ({ name: screen.name, page, screen })));
const ON_PHONE = [FLAT, SMALLEST].flatMap((screen) => PAGES.map((page) => ({ name: screen.name, page, screen })));

const pageOn = async (screen: Screen, opens: string): Promise<Element> => {
  const show = await roomOn(screen);
  return needed(show({ opens }).querySelector('section[data-closes]'), `page ${opens}`);
};

const middleOf = (element: Element): number => {
  const { bottom, top } = element.getBoundingClientRect();
  return (top + bottom) / 2;
};

describe('a page over the room', () => {
  it.each(EACH)('lets every word be read on a $name: $page', async ({ page, screen }) => {
    expect.hasAssertions();

    const shown = await pageOn(screen, page);

    expect(unreadOn(shown)).toStrictEqual([]);
    expect(cutOn(shown)).toStrictEqual([]);
    expect(brokenOn(shown)).toStrictEqual([]);
  });

  it.each(ON_PHONE)('has its name and its tools in one line on a $name: $page', async ({ page, screen }) => {
    expect.hasAssertions();

    const shown = await pageOn(screen, page);
    const head = needed(shown.querySelector('header'), 'head of the page');
    const beside = needed(head.nextElementSibling, 'tools of the page');
    const line = needed(
      [beside, shown.querySelector('footer')].findLast((one) => one !== null),
      'tools or foot',
    );

    expect(Math.abs(middleOf(line) - middleOf(head))).toBeLessThan(2);
  });
});
