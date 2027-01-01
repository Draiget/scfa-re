// Every screen that the source has and the stage can show fills the window, is seen whole in a picked resolution, and can be
// Seen pixel for pixel; and the bar says how large its pixels are.
import { describe, expect, it } from 'vitest';
import { page, userEvent } from 'vitest/browser';
import { design } from '#catalogue/design.ts';
import { addressNow, openPreview } from './open-preview.ts';
import told from './stage.json' with { type: 'json' };

const { wide } = told;
const HUNDRED = 100;
const FINE = { id: 'uhd', pixels: 3840 };
const USUAL = { id: 'fhd', pixels: 1920 };
const ratio = devicePixelRatio;
const shown = design.screens.filter(({ isDrawn }) => isDrawn).map(({ id }) => `screens/${id}`);
const scale = page.getByRole('status', { name: 'Scale now' });
const button = (name: string): ReturnType<typeof page.getByRole> => page.getByRole('button', { name });

const boxOf = (selector: string): DOMRect => document.querySelector(selector)?.getBoundingClientRect() ?? new DOMRect();
const widthOf = (selector: string): number => boxOf(selector).width;
const percentOf = (pixels: number): string =>
  `${String(Math.round(((widthOf('.preview-page') * ratio) / pixels) * HUNDRED))}%`;
/** The picture lies in its room, and neither over the bar nor beyond the window. */
const isInside = (): boolean => {
  const [inner, outer] = [boxOf('.preview-device'), boxOf('.preview-room')];
  return (
    inner.top >= Math.max(outer.top, boxOf('.preview-bar').bottom) &&
    inner.bottom <= outer.bottom &&
    inner.left >= outer.left &&
    inner.right <= outer.right
  );
};
const fills = (): boolean => Math.round(widthOf('.preview-page')) === wide.across;

const placesIn = async (path: string): Promise<readonly number[]> => {
  await openPreview(path, wide);
  return [...document.querySelectorAll('.preview-tool, .preview-scale, .preview-quiet')].flatMap((element) => {
    const { left, top, width } = element.getBoundingClientRect();
    return [left, top, width];
  });
};

describe('the scale of every screen', () => {
  it('is asked of at least one', () => {
    expect(shown.length).toBeGreaterThan(0);
  });

  it.each(shown)('can be picked on %s', async (path) => {
    expect.hasAssertions();

    await openPreview(path, wide);

    await expect.element(button('Fit')).toHaveAttribute('aria-pressed', 'true');

    await expect.poll(fills).toBeTruthy();

    expect([boxOf('.preview-page').top >= boxOf('.preview-bar').bottom]).toStrictEqual([true]);

    await userEvent.selectOptions(page.getByRole('combobox', { name: 'size' }), FINE.id);

    await expect.poll(fills).toBeFalsy();
    await expect.poll(() => scale.element().textContent).toBe(percentOf(FINE.pixels));

    await expect.poll(isInside).toBeTruthy();

    await userEvent.click(button('100%'));

    await expect.element(scale).toHaveTextContent('100%');

    expect(widthOf('.preview-page') * ratio).toBeCloseTo(FINE.pixels);

    await userEvent.click(button('Fit'));

    await expect.poll(addressNow).toBe(`${path}?screen=${FINE.id}`);
  });
});

describe('the scale in the bar', () => {
  it('picks the resolution of the device when nobody has picked one', async () => {
    expect.hasAssertions();

    await openPreview('screens/room', wide);
    await userEvent.click(button('100%'));

    await expect.poll(addressNow).toBe(`screens/room?screen=${USUAL.id}&scale=100`);

    expect(widthOf('.preview-page') * ratio).toBeCloseTo(USUAL.pixels);

    await userEvent.selectOptions(page.getByRole('combobox', { name: 'size' }), 'fit');

    await expect.poll(addressNow).toBe('screens/room');

    expect([fills()]).toStrictEqual([true]);
  });

  it('moves nothing in the bar', async () => {
    expect.hasAssertions();

    const before = await placesIn('screens/room');

    expect(before.length).toBeGreaterThan(1);
    await expect(placesIn(`screens/room?screen=${FINE.id}&scale=100`)).resolves.toStrictEqual(before);
    await expect(placesIn('screens/room?screen=pixel10')).resolves.toStrictEqual(before);
  });
});
