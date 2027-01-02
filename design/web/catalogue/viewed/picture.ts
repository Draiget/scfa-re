// Where the picture of a screen stands in the window, and what can be scrolled around it, for the tests of its canvas.
import { expect, vi } from 'vitest';
import { page } from 'vitest/browser';
import type { Window } from './open-preview.ts';
import { openPreview } from './open-preview.ts';

const boxOf = (selector: string): DOMRect => document.querySelector(selector)?.getBoundingClientRect() ?? new DOMRect();

/** The frame that the page of a screen stands in. */
const frame = (): HTMLIFrameElement => {
  const found = document.querySelector('iframe');
  if (found === null) {
    throw new TypeError('the screen has no frame');
  }
  return found;
};

const pictureNow = (): DOMRect => boxOf('.preview-page');

const middleOf = ({ height, left, top, width }: Readonly<DOMRect>): readonly number[] => [
  left + width / 2,
  top + height / 2,
];

/** The point of the picture that lies at this point of the window, in parts of the picture. */
const pointAt = ({ across, down }: Window): readonly number[] => {
  const { height, left, top, width } = pictureNow();
  return [(across - left) / width, (down - top) / height];
};

/** Everything around a screen that gives way when it is scrolled, by any means. The list and the panel are meant to. */
const scrolledBy = (far: number): readonly string[] => {
  const around = document.querySelectorAll('html, body, body > *, .preview, .preview > main, .preview > main *');
  return [...around].flatMap((element) => {
    element.scrollTo({ behavior: 'instant', left: far, top: far });
    const isScrolled = element.scrollLeft > 0 || element.scrollTop > 0;
    return isScrolled ? [element.className || element.tagName] : [];
  });
};

/** The browser has measured and drawn what was changed. */
const drawnAgain = async (): Promise<void> => {
  const { promise, resolve } = Promise.withResolvers<boolean>();
  requestAnimationFrame(() => {
    setTimeout(resolve, 0, true);
  });
  await promise;
};

/** Opens a screen in a window whose pixels are `ratio` pixels of the viewer's screen each. */
const openWith = async (path: string, size: Window, ratio = 1): Promise<void> => {
  vi.stubGlobal('devicePixelRatio', ratio);
  vi.stubGlobal('outerWidth', size.across);
  vi.stubGlobal('innerWidth', size.across);
  await openPreview(path, size);

  await expect.poll(() => pictureNow().width).toBeGreaterThan(0);

  await drawnAgain();
};

const scaleNow = page.getByRole('status', { name: 'Scale now' });
const slider = page.getByRole('slider', { name: 'scale' });

export { boxOf, drawnAgain, frame, middleOf, openWith, pictureNow, pointAt, scaleNow, scrolledBy, slider };
