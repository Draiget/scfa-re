// A picked size lies on a canvas that never scrolls: all of it is seen, or its pixels are as large as somebody picks.
import { describe, expect, it } from 'vitest';
import { page, userEvent } from 'vitest/browser';
import told from './canvas.json' with { type: 'json' };
import { addressNow } from './open-preview.ts';
import { boxOf, middleOf, openWith, pictureNow, scaleNow, scrolledBy, slider } from './picture.ts';

const { far, ratios, sizes, windows } = told;
const FINE = 'screens/room?screen=uhd';
const button = (name: string): ReturnType<typeof page.getByRole> => page.getByRole('button', { name });

/** From this middle to that one, across and down. */
const apart = (one: readonly number[], other: readonly number[]): number =>
  Math.max(...one.map((place, at) => Math.abs(place - (other[at] ?? 0))));

const cases = sizes.flatMap((size) =>
  ratios.flatMap((ratio) => Object.values(windows).map((window) => ({ ...size, ratio, window }))),
);

describe('a picked size on its canvas', () => {
  it.each(cases)(
    'is $id whole, and then pixel for pixel, at $ratio in $window',
    async ({ id, pixels, ratio, window }) => {
      expect.hasAssertions();

      await openWith(`screens/room?screen=${id}`, window, ratio);
      const room = boxOf('.preview-room');
      const whole = boxOf('.preview-device');

      expect([
        whole.left >= room.left,
        whole.right <= room.right,
        whole.top >= room.top,
        whole.bottom <= room.bottom,
      ]).toStrictEqual([true, true, true, true]);
      expect(scrolledBy(far)).toStrictEqual([]);

      await userEvent.click(button('100%'));

      await expect.element(scaleNow).toHaveTextContent('100%');

      const picture = pictureNow();
      const drawn = [picture.width * ratio, picture.height * ratio];

      // The units of a device are whole numbers, and its pixels are not always in the same proportion.
      expect(apart(drawn, pixels)).toBeLessThan(1);
      expect([scrolledBy(far), apart(middleOf(picture), middleOf(room)) < 1]).toStrictEqual([[], true]);
    },
  );

  it('follows the window and the panel when all of it is seen, and keeps a picked scale', async () => {
    expect.hasAssertions();

    await openWith(FINE, windows.usual);
    const { width } = pictureNow();
    await userEvent.click(button('About'));

    await expect.poll(() => pictureNow().width).toBeLessThan(width);

    await page.viewport(windows.large.across, windows.large.down);

    await expect.poll(() => pictureNow().width).toBeGreaterThan(width);

    await userEvent.click(button('100%'));
    await page.viewport(windows.usual.across, windows.usual.down);

    await expect.element(scaleNow).toHaveTextContent('100%');
  });
});

const placesNow = (): readonly number[] =>
  [...document.querySelectorAll('.preview-tool, .preview-scale > *, .preview-quiet')].flatMap((element) => {
    const { left, width } = element.getBoundingClientRect();
    return [left, width];
  });

describe('the slider of the scale', () => {
  it('has the scale that is in force, changes it at once, and writes it into the address', async () => {
    expect.hasAssertions();

    await openWith(FINE, windows.usual);

    await expect.element(slider).toHaveAttribute('aria-valuetext', scaleNow.element().textContent);

    await userEvent.fill(slider, '0');

    await expect.element(scaleNow).toHaveTextContent('100%');
    await expect.element(button('100%')).toHaveAttribute('aria-pressed', 'true');
    await expect.poll(addressNow).toBe(`${FINE}&scale=100`);

    await userEvent.click(slider);
    await userEvent.keyboard('{ArrowRight}');

    await expect.poll(addressNow).toMatch(/&scale=\d+(?:\.\d{1,2})?$/u);

    await userEvent.click(button('Fit'));

    await expect.poll(addressNow).toBe(FINE);
    await expect.element(button('Fit')).toHaveAttribute('aria-pressed', 'true');
  });

  it('has the last word when it is moved and all of it is asked for at once', async () => {
    expect.hasAssertions();

    await openWith(FINE, windows.usual);
    const { width } = pictureNow();
    await userEvent.fill(slider, '0');
    await userEvent.click(button('Fit'));

    await expect.poll(() => pictureNow().width).toBe(width);
    await expect.poll(addressNow).toBe(FINE);
  });

  it.each(['-200', '0', '200'])('moves nothing beside it at the place %s', async (place) => {
    expect.hasAssertions();

    await openWith(FINE, windows.usual);
    const before = placesNow();
    await userEvent.fill(slider, place);

    await expect.poll(addressNow).toContain('&scale=');

    expect(placesNow()).toStrictEqual(before);
  });
});
