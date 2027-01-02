// The small pictures of the screens on the first page stand still, so that no film runs in a card.
import { describe, expect, it } from 'vitest';
import { page } from 'vitest/browser';
import { openPreview } from './open-preview.ts';

const motionsNow = (): readonly (string | null)[] =>
  [...document.querySelectorAll('iframe')].map(({ src }) => new URL(src).searchParams.get('motion'));

describe('the cards of the screens', () => {
  it('ask for no motion in each picture', async () => {
    expect.hasAssertions();

    await openPreview('', { across: 1500, down: 900 });

    await expect.poll(() => motionsNow().length).toBeGreaterThan(0);

    expect(new Set(motionsNow())).toStrictEqual(new Set(['reduced']));
  });

  it('are not loaded again when the page is opened again', async () => {
    expect.hasAssertions();

    await openPreview('', { across: 1500, down: 900 });
    const before = document.querySelector('.preview-start iframe');
    const isShown = (): boolean | undefined => before?.checkVisibility();
    await page.getByRole('link', { exact: true, name: 'Room' }).click();

    await expect.element(page.getByRole('heading', { level: 1, name: 'Room' })).toBeInTheDocument();

    await expect.poll(isShown).toBe(false);

    await page.getByRole('link', { exact: true, name: 'Overview' }).click();

    await expect.poll(isShown).toBe(true);

    expect(document.querySelector('.preview-start iframe')).toBe(before);
  });
});
