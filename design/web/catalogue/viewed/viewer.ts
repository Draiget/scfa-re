// Before which screen the viewer of a test sits: what his browser tells of it, and the inches that he has typed.
import { vi } from 'vitest';

interface Sat {
  readonly inches?: number;
  readonly ratio?: number;
  /** In page pixels. */
  readonly size: readonly number[];
}

const sitBefore = ({ inches, ratio = 1, size: [width = 0, height = 0] }: Sat): void => {
  vi.unstubAllGlobals();
  localStorage.clear();
  vi.stubGlobal('screen', { height, width });
  vi.stubGlobal('devicePixelRatio', ratio);
  if (inches !== undefined) {
    const pixels = [width, height].map((side) => String(Math.round(side * ratio))).join('x');
    localStorage.setItem(`design-preview/inches/${pixels}@${ratio.toFixed(2)}`, String(inches));
  }
};

export { sitBefore };
