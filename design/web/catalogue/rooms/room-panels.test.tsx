// A panel of the room opens from its row, stands over the whole screen, and closes by a press beside it and by Escape.
import { describe, expect, it } from 'vitest';
import { userEvent } from 'vitest/browser';
import { roomOn } from './shown-room.ts';

const SCREEN = { high: 1080, input: 'pointer', name: 'panel screen', wide: 1920 } as const;

/** The name button of a player in the list. */
const rowOf = (name: string): HTMLElement | undefined =>
  [...document.querySelectorAll<HTMLElement>('li button')].find((button) => button.textContent.includes(name));

const panel = (): HTMLElement | null => document.querySelector('dialog section');

/** Where something stands. What is not there has no place, and the test ends. */
const boxOf = (element: Element | null | undefined): DOMRect => {
  if (!element) {
    throw new Error('It is not on the page');
  }
  return element.getBoundingClientRect();
};

describe('a panel of the room', () => {
  it('opens right below its row, over the whole screen, and closes beside it and by Escape', async () => {
    expect.hasAssertions();

    const show = await roomOn(SCREEN);

    show();

    rowOf('M3RT1N99')?.click();

    await expect.poll(() => panel()?.textContent).toContain('Rating');

    const beside = boxOf(panel());
    const pressed = boxOf(rowOf('M3RT1N99'));

    expect(Math.abs(beside.left - pressed.left)).toBeLessThan(2);

    expect(beside.top).toBeGreaterThanOrEqual(pressed.bottom);

    const dialog = document.querySelector('dialog');

    expect(dialog).not.toBeNull();

    const box = dialog?.getBoundingClientRect();

    expect(box?.width).toBe(SCREEN.wide);

    expect(box?.height).toBe(SCREEN.high);

    await userEvent.keyboard('{Escape}');

    await expect.poll(() => document.querySelector('dialog')).toBeNull();

    rowOf('M3RT1N99')?.click();

    await expect.poll(() => panel()?.textContent).toContain('Rating');

    document.querySelector<HTMLButtonElement>('dialog button')?.click();

    await expect.poll(() => document.querySelector('dialog')).toBeNull();
  });
});
