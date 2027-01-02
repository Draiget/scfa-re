// Every sign and every way of the main menu does something when it is pressed, and the Escape key leads back.
import { describe, expect, it } from 'vitest';
import { page, userEvent } from 'vitest/browser';
import menu from '#parts/screens/scenes/menu-page/menu-page.module.css';
import { heardFrom } from './heard-from.ts';
import { rectOf, shown } from './shown-menu.ts';
import { WAYS } from './ways.ts';

const PC = { high: 960, input: 'pointer', name: 'PC', wide: 1920 } as const;

const shows = (place: HTMLElement): string => {
  const window = place.querySelector('dialog') === null ? '' : ' under a window';
  return `${place.querySelector<HTMLElement>(`.${menu['frame'] ?? ''}`)?.dataset['shows'] ?? ''}${window}`;
};

const buttonsIn = (place: HTMLElement, found: string): readonly HTMLButtonElement[] => [
  ...place.querySelectorAll<HTMLButtonElement>(`${found} button`),
];

/** What the menu shows after the press of a sign, and after the Escape key that follows it. */
const pressed = async (place: HTMLElement, sign: HTMLElement): Promise<string> => {
  await userEvent.click(sign);
  const opened = shows(place);
  await userEvent.keyboard('{Escape}');
  return `${opened}, ${shows(place)}`;
};

/** One after the other, as there is one pointer. */
const pressedEach = async (
  place: HTMLElement,
  [sign, ...others]: readonly HTMLElement[],
): Promise<readonly string[]> =>
  sign === undefined ? [] : [await pressed(place, sign), ...(await pressedEach(place, others))];

describe('the signs of the main menu', () => {
  it('open something, each of the bar and the link of the foot, and Escape leads back', async () => {
    expect.hasAssertions();

    const place = await shown(PC);
    const signs = [...buttonsIn(place, 'header').slice(1), ...buttonsIn(place, 'footer').slice(0, 1)];

    expect(new Set(await pressedEach(place, signs))).toStrictEqual(
      new Set(['list, console', 'panel, console', 'console under a window, console']),
    );
  });

  it('dress the menu in the look of a faction by the choice of the viewer', async () => {
    expect.hasAssertions();

    const heard = heardFrom();
    await shown(PC);
    await userEvent.click(page.getByRole('button', { name: /Cybran/u }));

    await expect
      .poll(() => heard)
      .toContainEqual({ opens: { options: { faction: 'cybran' }, path: 'screens/main-menu' } });
  });

  it('stand still while the pointer goes over the ways to play', async () => {
    expect.hasAssertions();

    const place = await shown(PC);
    const ways = buttonsIn(place, 'section');
    const before = ways.map((way) => way.getBoundingClientRect().toJSON() as unknown);
    await userEvent.hover(page.getByRole('button', { name: /Matchmaking/u }));

    expect(ways).toHaveLength(WAYS.length);
    expect(ways.map((way) => way.getBoundingClientRect().toJSON() as unknown)).toStrictEqual(before);
    expect(rectOf(place, 'section').width).toBeGreaterThan(0);
  });
});
