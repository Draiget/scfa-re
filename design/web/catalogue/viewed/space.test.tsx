// The space bar takes hold of a picture for who has clicked before, and presses a button for who came to it by the Tab key.
import { describe, expect, it } from 'vitest';
import { page, userEvent } from 'vitest/browser';
import cases from './canvas.json' with { type: 'json' };
import { addressNow } from './open-preview.ts';
import { boxOf, openWith } from './picture.ts';

const AT_100 = 'screens/room?screen=uhd&scale=100';
const HELD = '.preview-room[data-held]';

const isHeld = (): boolean => boxOf(HELD).width > 0;

describe('the space bar over a picture', () => {
  it.each(['{Control}', '{Shift}'])('takes hold of it after a click at a button and %s', async (key) => {
    expect.hasAssertions();

    await openWith(AT_100, cases.windows.usual);
    await userEvent.click(page.getByRole('button', { name: '100%' }));
    await userEvent.keyboard(`${key}[Space>]`);

    await expect.poll(isHeld).toBeTruthy();

    await userEvent.keyboard('[/Space]');

    await expect.poll(isHeld).toBeFalsy();
  });

  it('presses the button that the Tab key has reached', async () => {
    expect.hasAssertions();

    await openWith(AT_100, cases.windows.usual);
    await userEvent.click(page.getByRole('button', { name: '100%' }));
    await userEvent.keyboard('{Tab}[Space>]');

    expect([isHeld()]).toStrictEqual([false]);

    await userEvent.keyboard('[/Space]');

    await expect.poll(addressNow).toContain('&scale=real');
  });
});
