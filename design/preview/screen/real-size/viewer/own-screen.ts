// The screen before which somebody sits, from what the browser tells of it: how large it is in page pixels, and a name by
// Which its inches are kept.
import type { Size } from '#preview/screen/real-size/reckoned/sizes.ts';
import { inchesOf } from '#preview/screen/this-screen/kind-of-screen.ts';
import { zoomOf } from '#preview/screen/real-size/reckoned/zoom.ts';
import type { Widths } from '#preview/screen/real-size/reckoned/zoom.ts';

interface Told extends Widths {
  readonly screen: Size;
  /** Firefox tells the screen in page pixels of the present zoom, the others as if nothing was zoomed. */
  readonly tellsZoomed: boolean;
}

interface OwnScreen {
  /** The zoom of the browser is known. */
  readonly isSure: boolean;
  /** The same at every zoom, and when the screen is turned. */
  readonly key: string;
  /** Pixels of the screen for one page pixel. */
  readonly ratio: number;
  /** The inches from corner to corner that follow from its page pixels; where the browser is zoomed and does not tell it, others. */
  readonly reckoned: number;
  readonly size: Size;
}

const ownScreenOf = ({ inner, outer, ratio, screen, tellsZoomed }: Told): OwnScreen => {
  const { factor, isSure } = tellsZoomed ? { factor: 1, isSure: true } : zoomOf({ inner, outer, ratio });
  const size = { across: screen.across / factor, down: screen.down / factor };
  const long = Math.round(Math.max(size.across, size.down) * ratio);
  const short = Math.round(Math.min(size.across, size.down) * ratio);
  const pixels = `${String(long)}x${String(short)}`;
  return {
    isSure,
    key: tellsZoomed ? pixels : `${pixels}@${(ratio / factor).toFixed(2)}`,
    ratio,
    reckoned: inchesOf(screen),
    size,
  };
};

const toldNow = (): Told => ({
  inner: innerWidth,
  outer: outerWidth,
  ratio: devicePixelRatio,
  screen: { across: screen.width, down: screen.height },
  tellsZoomed: 'mozInnerScreenX' in globalThis,
});

export { ownScreenOf, toldNow };
export type { OwnScreen, Told };
