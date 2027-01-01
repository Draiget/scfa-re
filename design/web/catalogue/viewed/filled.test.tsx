// A screen over all the room reaches the lower right corner of it, before a television as before a laptop.
import { describe, expect, it, vi } from 'vitest';
import told from './filled.json' with { type: 'json' };
import { openPreview } from './open-preview.ts';
import { boxOf, drawnAgain } from './picture.ts';

/** Inside of the last pixel. */
const INSIDE = 2;

const shownAtTheEnd = (): string | undefined => {
  const { bottom, right } = boxOf('.preview-room');
  return document.elementFromPoint(right - INSIDE, bottom - INSIDE)?.className;
};

describe('a screen over all the room', () => {
  it.each(told.viewers)('is not cut before $who', async ({ height, isLarger, width, window: size }) => {
    expect.hasAssertions();

    localStorage.clear();
    vi.stubGlobal('screen', { height, width });
    vi.stubGlobal('devicePixelRatio', 1);
    vi.stubGlobal('outerWidth', size.across);
    vi.stubGlobal('innerWidth', size.across);
    await openPreview('screens/room', size);
    await drawnAgain();

    await expect.poll(shownAtTheEnd).toBe('preview-page');

    // The units are the smaller ones before a television, which is what cut it.
    expect(boxOf('.preview-page').width > boxOf('.preview-filled-units').width).toBe(isLarger);
  });

  it.each(told.viewers)(
    'has no ring of a device drawn over it before $who',
    async ({ height, width, window: size }) => {
      expect.hasAssertions();

      localStorage.clear();
      vi.stubGlobal('screen', { height, width });
      await openPreview('screens/room', size);

      await expect.poll(() => document.querySelector('.preview-filled-units > .preview-glass')).not.toBeNull();

      const [glass = document.body] = document.querySelectorAll('.preview-filled-units > .preview-glass');

      expect(getComputedStyle(glass, '::after').content).toBe('none');
    },
  );
});
