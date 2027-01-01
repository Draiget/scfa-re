// What the toolbar and the page share about the real size: what was asked for, the viewer's screen, and where the shown one
// Stands.
import { createContext } from 'preact';
import type { Wish } from '#preview/screen/real-size/reckoned/showing.ts';
import type { OwnScreenOfViewer } from './use-own-screen.ts';
import type { PlaceOfScreen } from './use-place.ts';

interface RealSize extends OwnScreenOfViewer, PlaceOfScreen {
  /** The inches that somebody typed for the shown device. */
  readonly diagonal: number | undefined;
  readonly onDiagonal: (inches: number | undefined) => void;
  readonly onWish: (wish: Wish) => void;
  readonly wish: Wish;
}

const nobody = (): void => {
  // Outside the viewer nobody asks for a size.
};

const RealSizeOfViewer = createContext<RealSize>({
  diagonal: undefined,
  onDiagonal: nobody,
  onInches: nobody,
  onPlace: nobody,
  onWish: nobody,
  own: { inches: undefined, isSure: false, key: '', ratio: 1, reckoned: 0, size: { across: 0, down: 0 } },
  place: 'page',
  wish: 'fit',
});

export { RealSizeOfViewer };
export type { RealSize };
