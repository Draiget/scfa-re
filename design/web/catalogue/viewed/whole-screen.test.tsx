// A screen over the whole screen of the viewer has all but its own bar, and goes on so from page to page until somebody ends it.
import { describe, expect, it } from 'vitest';
import { page, userEvent } from 'vitest/browser';
import told from './navigation.json' with { type: 'json' };
import { openPreview } from './open-preview.ts';

const { windows } = told;

const take = page.getByRole('button', { name: 'Full screen' });
const leave = page.getByRole('button', { name: 'Leave full screen' });
const next = page.getByRole('link', { name: /^Next: /u });

const topOf = (selector: string): number | undefined => document.querySelector(selector)?.getBoundingClientRect().top;
const isSeen = (selector: string): boolean => document.querySelector(selector)?.checkVisibility() === true;

describe('a screen over the whole screen', () => {
  it('loses the bar of the tool and no more, keeps it over a page without tools, and gives it back', async () => {
    expect.hasAssertions();

    await openPreview('screens/room?about=open', windows.wide);
    await userEvent.click(take);

    await expect.element(leave).toBeVisible();

    expect(topOf('.preview-bar')).toBe(0);
    expect([isSeen('.preview-top')]).toStrictEqual([false]);

    await userEvent.click(next);

    // The next one is a window that is not drawn: the ways stand there again, and the whole screen stays.
    await expect.poll(() => [isSeen('.preview-top')]).toStrictEqual([true]);

    expect(document.querySelector<HTMLElement>('.preview')?.dataset['place']).toBe('whole');

    history.back();
    await userEvent.click(leave);

    await expect.element(take).toBeVisible();

    expect(topOf('.preview-top')).toBe(0);
  });
});
