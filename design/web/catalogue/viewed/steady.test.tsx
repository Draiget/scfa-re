// What opens beside or over a page has its size from the first picture on: the eye never sees it grow.
import { describe, expect, it } from 'vitest';
import { page, userEvent } from 'vitest/browser';
import { openPreview } from './open-preview.ts';

const WIDE = { across: 1500, down: 900 };
const NARROW = { across: 700, down: 900 };
/** More pictures than any movement of the tool takes. */
const PICTURES = 30;

const sizeOf = (selector: string): string => {
  const { height, width } = document.querySelector(selector)?.getBoundingClientRect() ?? new DOMRect();
  return `${String(width)} x ${String(height)}`;
};

/** The sizes that it has, from the picture in which it comes. */
const sizesFrom = async (selector: string): Promise<readonly string[]> => {
  const { promise, resolve } = Promise.withResolvers<readonly string[]>();
  const seen: string[] = [];
  const look = (): void => {
    if (document.querySelector(selector)?.checkVisibility() === true) {
      seen.push(sizeOf(selector));
    }
    if (seen.length < PICTURES) {
      requestAnimationFrame(look);
    } else {
      resolve(seen);
    }
  };
  look();
  return await promise;
};

describe('what opens beside or over a page', () => {
  it.each([
    { button: 'About', selector: '.preview-about', size: WIDE },
    { button: 'About', selector: '.preview-about', size: NARROW },
    { button: 'Screens', selector: '.preview-side', size: NARROW },
  ])('has one size from the first picture on: $button in $size.across', async ({ button, selector, size }) => {
    expect.hasAssertions();

    await openPreview('screens/room', size);
    const sizes = sizesFrom(selector);
    await userEvent.click(page.getByRole('button', { name: button }));

    expect(new Set(await sizes).size).toBe(1);
  });
});
