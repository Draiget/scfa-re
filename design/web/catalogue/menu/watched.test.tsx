// The battle behind the main menu is watched alone, and the menu comes back.
import { describe, expect, it } from 'vitest';
import { page, userEvent } from 'vitest/browser';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { shown } from './shown-menu.ts';

const PC = { high: 960, input: 'pointer', name: 'PC', wide: 1920 } as const;

const WAYS_BACK = {
  'a press': async (): Promise<void> => {
    await userEvent.click(page.getByRole('button', { name: texts['menu/watch-return'] }));
  },
  'the Enter key': async (): Promise<void> => {
    await userEvent.keyboard('{Enter}');
  },
  'the Escape key': async (): Promise<void> => {
    await userEvent.keyboard('{Escape}');
  },
} as const;

/** What of the menu is seen and takes a press. */
const there = (place: HTMLElement): readonly boolean[] =>
  ['header', 'section', 'footer'].map((block) => place.querySelector(`:not([inert]) > ${block}`) !== null);

describe('the battle behind the menu', () => {
  it.each(Object.entries(WAYS_BACK))('is seen alone until %s brings the menu back', async (_, back) => {
    expect.hasAssertions();

    const place = await shown(PC);
    const before = there(place);
    await userEvent.click(page.getByRole('button', { name: texts['menu/watch-battle'] }));

    await expect.element(page.getByRole('button', { name: texts['menu/watch-return'] })).toHaveFocus();

    expect(there(place)).not.toStrictEqual(before);

    await back();

    await expect.poll(() => there(place)).toStrictEqual(before);
  });
});
