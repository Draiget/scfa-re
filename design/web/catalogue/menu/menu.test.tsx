// The whole main menu on every screen of the list: the console takes the same share of each, nothing is cut or leaves the
// Screen, and what is opened stands in one place.
import { describe, expect, it } from 'vitest';
import { page, userEvent } from 'vitest/browser';
import { COMPUTERS, SCREENS } from '#testing/listed-screens.ts';
import styles from '#parts/screens/scenes/menu-page/menu-page.module.css';
import { formOfMenu } from './form-of-menu.ts';
import { PIXEL, rectOf, shown } from './shown-menu.ts';
import { WAYS } from './ways.ts';

/** A third of the screen, less the edge beside it. */
const SHARE = 0.33;
/** The narrowest screen gives the words of the console a little more than a third. */
const SPREAD = 0.06;
/** The width of the plate on a screen so small that a third is less than its words need. */
const PLATE = 470;
/** What the console, the gap beside it and what it opens take at most together. They stand in the middle of a wider screen. */
const MOST = 1776;
const WIDE = SCREENS.filter(({ high, wide }) => formOfMenu(wide, high).form === 'wide');

const labelled = (place: HTMLElement): readonly HTMLElement[] =>
  [...place.querySelectorAll<HTMLElement>('header *, section *')].filter(
    (element) => element.children.length === 0 && element.textContent !== '' && element.offsetWidth > 0,
  );

const isCut = (element: HTMLElement): boolean => element.scrollWidth > element.clientWidth + PIXEL;

const isOutside = (element: HTMLElement): boolean => {
  const { bottom, left, right, top } = element.getBoundingClientRect();
  return left < -PIXEL || top < -PIXEL || right > innerWidth + PIXEL || bottom > innerHeight + PIXEL;
};

const wordsOf = (elements: readonly HTMLElement[]): readonly string[] => elements.map(({ textContent }) => textContent);

/** Words that the player chose, or a note, may end with three dots; the name of a way or a section may not. */
const namesOf = (place: HTMLElement): readonly HTMLElement[] =>
  labelled(place).filter((element) => element.matches('[class*="tab-label"], [class*="_name_"], h1, h2'));

const partOf = (place: HTMLElement, name: 'aside' | 'body' | 'console' | 'main'): DOMRect =>
  rectOf(place, `.${styles[name] ?? ''}`);

/** What stands around the opened things together. */
const openedBox = (place: HTMLElement): readonly number[] => {
  const main = partOf(place, 'main');
  const aside = place.querySelector(`.${styles['aside'] ?? ''}`)?.getBoundingClientRect() ?? main;
  return [main.left, main.top, aside.right, aside.bottom].map((edge) => Math.round(edge));
};

describe('the main menu', () => {
  it.each(WIDE)('shows the console as one narrow plate on $name, as high as its ways to play', async (screen) => {
    expect.hasAssertions();

    const place = await shown(screen);
    const console = rectOf(place, 'section');
    const bar = rectOf(place, 'header');
    const foot = rectOf(place, 'footer');
    const gap = console.top - bar.bottom;
    const last = Math.max(
      ...[...place.querySelectorAll('section button')].map((way) => way.getBoundingClientRect().bottom),
    );

    expect(console.width).toBeLessThanOrEqual(Math.max(screen.wide * (SHARE + SPREAD), PLATE));
    expect(Math.abs(console.left - Math.max(gap, (screen.wide - MOST) / 2))).toBeLessThanOrEqual(PIXEL);
    expect(console.bottom).toBeLessThanOrEqual(foot.top - gap + PIXEL);
    expect(console.bottom - last).toBeLessThanOrEqual(gap + PIXEL);
  });

  it.each(SCREENS)('shows every way and every section whole on $name', async (screen) => {
    expect.hasAssertions();

    const place = await shown(screen);

    expect(place.querySelectorAll('section button')).toHaveLength(WAYS.length);
    expect(wordsOf(namesOf(place).filter((element) => isCut(element)))).toStrictEqual([]);
    expect(
      wordsOf([...place.querySelectorAll<HTMLElement>('button')].filter((element) => isOutside(element))),
    ).toStrictEqual([]);
  });

  it.each(SCREENS)('keeps one place for what is opened on $name', async (screen) => {
    expect.hasAssertions();

    const games = openedBox(await shown(screen, 'games'));
    const match = openedBox(await shown(screen, 'match'));

    expect(match).toStrictEqual(games);
  });

  it.each(COMPUTERS)('brings the console back at the sign of the game on $name', async (screen) => {
    expect.hasAssertions();

    const place = await shown(screen, 'games');
    await userEvent.click(page.getByRole('button', { name: 'Main menu' }));

    expect(place.querySelectorAll('section button')).toHaveLength(WAYS.length);
  });
});
