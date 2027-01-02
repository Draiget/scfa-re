// The page of the kept games opens from Saved games in the head of the room, and closes by Back and by Escape.
import { describe, expect, it } from 'vitest';
import { userEvent } from 'vitest/browser';
import { roomOn } from '#catalogue/rooms/shown-room.ts';

const SCREEN = { high: 1080, input: 'pointer', name: 'load screen', wide: 1920 } as const;

const PAGE = 'section[aria-label="Load a game"]';

/** The button of the head that opens the kept games. */
const savedGames = (): HTMLElement | undefined =>
  [...document.querySelectorAll<HTMLElement>('button')].find((button) => button.textContent.includes('Saved games'));

const page = (): HTMLElement | null => document.querySelector(PAGE);

describe('the page of loading a game', () => {
  it('opens from its button, newest first, and closes by Back and by Escape', async () => {
    expect.hasAssertions();

    const show = await roomOn(SCREEN);

    show();

    savedGames()?.click();

    await expect.poll(() => page()?.textContent).toContain('Before the big push');

    expect(page()?.textContent).toContain('5 saved games');

    expect(Number(page()?.textContent.indexOf('Before the big push'))).toBeLessThan(
      Number(page()?.textContent.indexOf('Saved by itself')),
    );

    page()?.querySelector<HTMLButtonElement>('button[aria-label="Back"]')?.click();

    await expect.poll(() => page()).toBeNull();

    savedGames()?.click();

    await expect.poll(() => page()?.textContent).toContain('Before the big push');

    await userEvent.keyboard('{Escape}');

    await expect.poll(() => page()).toBeNull();
  });
});
