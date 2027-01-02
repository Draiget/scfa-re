// The game options on their page: what narrows them down works together, what differs from its usual value is lit, and on a low
// Screen the help of an option opens by a press on its name.
import { describe, expect, it } from 'vitest';
import { userEvent } from 'vitest/browser';
import { roomOn } from '#catalogue/rooms/shown-room.ts';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import type { Screen } from '#testing/listed-screens.ts';
import { buttonOf, press } from './pressed-in-room.ts';

const PC: Screen = { high: 1080, input: 'pointer', name: 'PC', wide: 1920 };
const PHONE: Screen = { high: 390, input: 'touch', name: 'phone', wide: 844 };
const ONLY = texts['rules/only-changed'];
const TEAMS = texts['rules/group-teams'];
const PAGE = 'section[data-closes]';
/** The names of the options: the words that each line begins with. */
const NAMES = 'li > :first-child > b';

/** The page of the options: under it, the room has a button for the teams too. */
const openedOn = async (screen: Screen): Promise<Element> => {
  const show = await roomOn(screen);
  const room = show({ opens: 'options' });

  await expect.poll(() => room.querySelectorAll(NAMES).length).toBeGreaterThan(0);

  return room.querySelector(PAGE) ?? room;
};

const shownIn = (page: Element): readonly string[] => [...page.querySelectorAll(NAMES)].map((one) => one.textContent);

const search = async (page: Element, words: string): Promise<void> => {
  const field = page.querySelector('input');
  await userEvent.fill(field ?? page, words);
};

const isLit = (page: Element, words: string): string | null => buttonOf(page, words).getAttribute('aria-pressed');

/** The names of the options whose help stands on the screen. */
const toldIn = (page: Element): readonly string[] =>
  [...page.querySelectorAll('li [aria-expanded="true"]')].map((one) => one.getAttribute('aria-label') ?? '');

const colourOf = (element: Element): string => getComputedStyle(element).color;

describe('the game options are narrowed down', () => {
  it('by the search among the changed ones of every group', async () => {
    expect.hasAssertions();

    const page = await openedOn(PC);
    await press(page, ONLY);
    const changed = shownIn(page);
    await search(page, 'share');
    const both = shownIn(page);

    expect(both).not.toHaveLength(0);
    expect(both.length).toBeLessThan(changed.length);
    expect(both.filter((name) => !changed.includes(name))).toStrictEqual([]);
  });

  it('to the changed ones of every group, and back to the group by a second press', async () => {
    expect.hasAssertions();

    const page = await openedOn(PC);
    await press(page, TEAMS);
    const ofTeams = shownIn(page);
    await press(page, ONLY);

    expect([isLit(page, ONLY), isLit(page, TEAMS)]).toStrictEqual(['true', 'false']);

    await press(page, ONLY);

    expect(shownIn(page)).toStrictEqual(ofTeams);
    expect([isLit(page, ONLY), isLit(page, TEAMS)]).toStrictEqual(['false', 'true']);
  });

  it('to a group, which empties the search and shows the unchanged ones again', async () => {
    expect.hasAssertions();

    const page = await openedOn(PC);
    await press(page, TEAMS);
    const ofTeams = shownIn(page);
    await press(page, ONLY);
    await search(page, 'share');
    await press(page, TEAMS);

    expect(shownIn(page)).toStrictEqual(ofTeams);
    expect(page.querySelector<HTMLInputElement>('input')?.value).toBe('');
  });
});

describe('an option', () => {
  it('that differs from its usual value has its name lit', async () => {
    expect.hasAssertions();

    const page = await openedOn(PC);
    const colours = new Set([...page.querySelectorAll(NAMES)].map((name) => colourOf(name)));
    await press(page, ONLY);
    const changed = new Set([...page.querySelectorAll(NAMES)].map((name) => colourOf(name)));

    expect([colours.size, changed.size]).toStrictEqual([2, 1]);
  });

  it('on a low screen tells its help by a press on its name, one at a time', async () => {
    expect.hasAssertions();

    const page = await openedOn(PHONE);
    const [first = '', second = ''] = shownIn(page);

    expect(toldIn(page)).toStrictEqual([]);

    await press(page, first);

    expect(toldIn(page)).toStrictEqual([first]);

    await press(page, second);

    expect(toldIn(page)).toStrictEqual([second]);

    await press(page, second);

    expect(toldIn(page)).toStrictEqual([]);
  });
});
