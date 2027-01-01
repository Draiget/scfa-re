// In which size a screen is shown: the real one when that fits, and when it does not, what would have to go for it.
import type { Screen } from '#preview/screen/screens.ts';
import { acrossCorners, fits, largest, scaled } from './sizes.ts';
import type { Size } from './sizes.ts';

/** What was asked for: all of it as large as it fits, the real size, or how many pixels of the viewer's screen one has. */
type Wish = number | 'fit' | 'real';

interface Viewer {
  /** The zoom of the browser is known, by which a page pixel is measured. */
  readonly isSure: boolean;
  /** The diagonal of the screen before which the viewer sits; nothing until it is told. */
  readonly inches: number | undefined;
  /** How many pixels of the screen one page pixel has. */
  readonly ratio: number;
  /** The whole screen in page pixels. */
  readonly size: Size;
}

/** The room for a screen, in page pixels: now, and with the whole screen of the viewer. */
interface Rooms {
  readonly here: Size;
  readonly whole: Size;
}

interface Asked {
  readonly diagonal: number;
  readonly rooms: Rooms;
  readonly screen: Screen;
  readonly viewer: Viewer;
  readonly wish: Wish;
}

interface Showing {
  /** `fit` without a wish, `untold` when the viewer's inches are missing for the real one. */
  readonly kind: 'fit' | 'real' | 'scaled' | 'untold';
  /** In page pixels; nothing across and down until the room is measured. */
  readonly size: Size;
  /** The real size has no room here, and a part of it is seen. */
  readonly isCut?: boolean;
  /** The whole screen of the viewer gives enough room. */
  readonly fitsWhole?: boolean;
  /** Pixels for an inch of the viewer's screen and of the shown one, when the shown one has more. */
  readonly tooFine?: { readonly has: number; readonly needs: number };
}

const finenessOf = ({ diagonal, screen: { pixels } }: Asked, has: number): Pick<Showing, 'tooFine'> => {
  const [across, down] = pixels;
  const needs = acrossCorners({ across, down }) / diagonal;
  return needs > has ? { tooFine: { has, needs } } : {};
};

const showingOf = (asked: Asked): Showing => {
  const { diagonal, rooms, screen, viewer, wish } = asked;
  if (typeof wish === 'number') {
    const [pixels] = screen.pixels;
    return { kind: 'scaled', size: scaled(screen, (wish * pixels) / viewer.ratio / screen.across) };
  }
  const { inches, ratio, size: own } = viewer;
  if (wish === 'fit' || inches === undefined) {
    return { kind: wish === 'fit' ? 'fit' : 'untold', size: scaled(screen, largest(screen, rooms.here)) };
  }
  const forAnInch = acrossCorners(own) / inches;
  const size = scaled(screen, (diagonal * forAnInch) / acrossCorners(screen));
  return {
    ...finenessOf(asked, forAnInch * ratio),
    fitsWhole: fits(size, rooms.whole),
    isCut: !fits(size, rooms.here),
    kind: 'real',
    size,
  };
};

export { showingOf };
export type { Asked, Rooms, Showing, Viewer, Wish };
