// What is opened from the main menu, on every screen of the list: each game can be read, chosen and joined, and the keys
// Stay with what is shown.
import { describe, expect, it } from 'vitest';
import { page, userEvent } from 'vitest/browser';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import row from '#parts/components/data-display/game-row/game-row.module.css';
import menu from '#parts/screens/scenes/menu-page/menu-page.module.css';
import home from '#parts/screens/scenes/home-console/home-console.module.css';
import { COMPUTERS, SCREENS } from '#testing/listed-screens.ts';
import { CONSOLE, FLAT } from './form-of-menu.ts';
import { PIXEL, outside, rectOf, shown } from './shown-menu.ts';

/** The least of a game's name that tells it from others: about twelve letters. */
const NAME = 96;

const window = (): DOMRect => new DOMRect(0, 0, innerWidth, innerHeight);

const widthOf = (element: HTMLElement): number => element.getBoundingClientRect().width;

const all = (place: HTMLElement, name: string | undefined): readonly HTMLElement[] => [
  ...place.querySelectorAll<HTMLElement>(`.${name ?? ''}`),
];

/** The pictures that their cell cuts. */
const cropped = (place: HTMLElement): readonly HTMLElement[] =>
  all(place, row['picture']).filter((picture) => widthOf(picture) > (picture.parentElement?.clientWidth ?? 0) + PIXEL);

const joining = (): readonly Element[] => page.getByRole('button', { name: texts['games/join'] }).elements();

const namesOf = (place: HTMLElement): readonly number[] => all(place, row['title']).map((title) => widthOf(title));

/** What is known of the chosen game. */
const told = (place: HTMLElement): string => all(place, menu['aside'])[0]?.textContent ?? '';

const waysOutside = (place: HTMLElement): readonly string[] =>
  outside([...place.querySelectorAll('section button')], rectOf(place, `.${home['frame'] ?? ''}`));

const hasKeys = (place: HTMLElement): boolean => all(place, menu['main'])[0]?.contains(document.activeElement) ?? false;

/** Widths of each form of the menu above that of a phone. */
const WIDTHS = { bar: 1400, computer: 1920, tablet: 1000, window: CONSOLE };
/** The lowest screens whose console is not that of a phone. */
const LOWEST = Object.values(WIDTHS).map((wide) => ({
  high: FLAT + 1,
  input: 'pointer' as const,
  name: `${String(wide)}x${String(FLAT + 1)}, the lowest`,
  wide,
}));

/** What the ways leave free of the height they could take: nothing, or each is as high as it may be. */
const leftByWays = (place: HTMLElement): number => {
  const ways = [...place.querySelectorAll('section button')].map((way) => way.getBoundingClientRect());
  const most = Number(getComputedStyle(place).getPropertyValue('--home-console-line-most').replace('px', ''));
  const grown = (ways.at(-1)?.height ?? 0) >= most - PIXEL;
  const left = rectOf(place, `.${home['modes'] ?? ''}`).height - ((ways.at(-1)?.bottom ?? 0) - (ways[0]?.top ?? 0));
  return grown ? 0 : left;
};

/** The game in the last line, where the list stands in the order that it opens with. */
const titleOf = (line: HTMLElement | undefined): string => line?.textContent ?? '';

describe('what is opened from the main menu', () => {
  it.each([...SCREENS, ...LOWEST])('lets each game be read and joined on $name', async (screen) => {
    expect.hasAssertions();

    const place = await shown(screen, 'games');

    expect(Math.min(...namesOf(place))).toBeGreaterThanOrEqual(NAME);
    expect(cropped(place)).toStrictEqual([]);
    expect(joining()).toHaveLength(1);
    expect(outside(joining(), window())).toStrictEqual([]);
  });

  it.each(COMPUTERS)('tells of the game that is chosen on $name', async (screen) => {
    expect.hasAssertions();

    const place = await shown(screen, 'games');
    const last = all(place, row['title']).at(-1);
    last?.focus();
    last?.closest('button')?.focus();

    await expect.poll(() => told(place)).toContain(titleOf(last));
  });

  it.each([...SCREENS, ...LOWEST])('keeps every way to play inside the console on $name', async (screen) => {
    expect.hasAssertions();

    const place = await shown(screen);

    expect(waysOutside(place)).toStrictEqual([]);
    expect(leftByWays(place)).toBeLessThanOrEqual(PIXEL);
  });

  it.each(SCREENS)('keeps the keys with what is shown on $name', async (screen) => {
    expect.hasAssertions();

    const place = await shown(screen);
    place.querySelector<HTMLElement>('section button')?.focus();
    await userEvent.keyboard('{Enter}');

    await expect.poll(() => hasKeys(place)).toBeTruthy();
  });
});
