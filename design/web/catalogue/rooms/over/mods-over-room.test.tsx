// The page of the mods opens from its row under the chat, switches a mod there, and closes by Back and by Escape.
import { describe, expect, it } from 'vitest';
import { userEvent } from 'vitest/browser';
import { roomOn } from '#catalogue/rooms/shown-room.ts';

const SCREEN = { high: 1080, input: 'pointer', name: 'mods screen', wide: 1920 } as const;

/** A button by the words a player hears for it. */
const buttonOf = (label: string): HTMLButtonElement | undefined =>
  [...document.querySelectorAll<HTMLButtonElement>('button')].find(
    (button) => button.getAttribute('aria-label') === label,
  );

/** The mods row of the room, by the count it says. */
const modsRow = (): HTMLButtonElement | undefined =>
  [...document.querySelectorAll<HTMLButtonElement>('button')].find(
    (button) => button.getAttribute('aria-label')?.startsWith('Mods,') ?? false,
  );

const page = (): HTMLElement | null => document.querySelector('section[aria-label="Mods"]');

describe('the page of the mods', () => {
  it('opens from the Mods row, switches a mod, and closes by Back and by Escape', async () => {
    expect.hasAssertions();

    const show = await roomOn(SCREEN);

    show();

    expect(modsRow()?.getAttribute('aria-label')).toBe('Mods, 4 in use');

    modsRow()?.click();

    await expect.poll(() => page()?.textContent).toContain('4 switched on');

    expect(page()?.textContent).toContain('M28AI');

    buttonOf('Longer Days, The sun moves at a quarter of its speed')?.click();

    await expect.poll(() => page()?.textContent).toContain('The sun moves at a quarter of its speed');

    buttonOf('Switch on')?.click();

    await expect.poll(() => page()?.textContent).toContain('5 switched on');

    buttonOf('Back')?.click();

    await expect.poll(() => page()).toBeNull();

    expect(modsRow()?.getAttribute('aria-label')).toBe('Mods, 5 in use');

    modsRow()?.click();

    await expect.poll(() => page()?.textContent).toContain('5 switched on');

    await userEvent.keyboard('{Escape}');

    await expect.poll(() => page()).toBeNull();
  });
});
