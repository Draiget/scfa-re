// The page of the unit restrictions opens from its row among the rules, is as large as the screen, and closes by Back and by
// Escape. Only Apply lets the room keep what was chosen.
import { describe, expect, it } from 'vitest';
import { userEvent, page as view } from 'vitest/browser';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import type { Screen } from '#testing/listed-screens.ts';
import { roomOn } from './shown-room.ts';

const TITLE = texts['rules/unit-restrictions'];
const SCREEN: Screen = { high: 1080, input: 'pointer', name: 'large', wide: 1920 };

/** One screen for each form that the page has, and the part of the room that has the rules there. */
const FORMS = [
  { part: 'players', screen: SCREEN },
  { part: 'players', screen: { high: 900, input: 'pointer', name: 'middle', wide: 1512 } },
  { part: 'players', screen: { high: 768, input: 'pointer', name: 'small', wide: 1366 } },
  { part: 'rules', screen: { high: 390, input: 'touch', name: 'flat', wide: 844 } },
  { part: 'rules', screen: { high: 844, input: 'touch', name: 'tall', wide: 390 } },
] as const;

const PAGE = `section[aria-label="${TITLE}"]`;
const page = (): HTMLElement | null => document.querySelector(PAGE);
const row = (): string => document.querySelector(`button[aria-label^="${TITLE}"]`)?.textContent ?? '';

const press = (words: string, within = ''): void => {
  const found = [...document.querySelectorAll<HTMLElement>(`${within} button`)].find(
    (button) => button.ariaLabel?.startsWith(words) === true || button.textContent.includes(words),
  );
  found?.click();
};

/** Where each part of the page is. */
const places = (): readonly DOMRect[] =>
  [...document.querySelectorAll(`${PAGE} :is(header, aside, main, footer)`)].map((part) =>
    part.getBoundingClientRect(),
  );

const countIn = (words: string): number => Number(/(?<count>\d+) /u.exec(words)?.groups?.['count'] ?? 0);
const banned = (): number => countIn(page()?.querySelector('header')?.textContent ?? '');

const open = async (): Promise<void> => {
  press(TITLE);

  await expect.poll(page).not.toBeNull();
};

/** Bans the first ready set of the page. */
const banSome = async (): Promise<void> => {
  press('No nukes', PAGE);

  await expect.poll(banned).toBeGreaterThan(0);
};

describe('the page of the unit restrictions', () => {
  it.each(FORMS)('covers the $screen.name screen, and no part reaches past its edge', async ({ part, screen }) => {
    expect.hasAssertions();

    const show = await roomOn(screen);
    show({ part });
    await open();
    const { high: height, wide: width } = screen;

    expect(page()?.getBoundingClientRect()).toMatchObject({ height, width, x: 0, y: 0 });
    expect(Math.min(...places().map(({ left }) => left))).toBeGreaterThanOrEqual(0);
    expect(Math.max(...places().map(({ right }) => right))).toBeLessThanOrEqual(width);
    expect(Math.max(...places().map(({ bottom }) => bottom))).toBeLessThanOrEqual(height);
  });

  it.each([
    {
      leave: async (): Promise<void> => {
        await userEvent.keyboard('{Escape}');
      },
      way: 'Escape',
    },
    {
      leave: async (): Promise<void> => {
        await view.getByRole('button', { exact: true, name: texts['actions/back'] }).click();
      },
      way: 'Back',
    },
  ])('leaves the room as it was by $way', async ({ leave }) => {
    expect.hasAssertions();

    const show = await roomOn(SCREEN);
    show();
    const before = row();
    await open();
    await banSome();
    await leave();

    await expect.poll(page).toBeNull();

    expect(before).not.toBe('');
    expect(row()).toBe(before);
  });

  it('has the row say how many units are banned after Apply', async () => {
    expect.hasAssertions();

    const show = await roomOn(SCREEN);
    show();
    await open();
    await banSome();
    const count = banned();
    press(texts['actions/apply'], PAGE);

    await expect.poll(page).toBeNull();

    expect(row()).toContain(`${String(count)} banned`);
  });

  it('keeps every column in its place while units are banned', async () => {
    expect.hasAssertions();

    const show = await roomOn(SCREEN);
    show();
    await open();
    const before = places();
    await banSome();

    expect(places()).toStrictEqual(before);
  });
});
