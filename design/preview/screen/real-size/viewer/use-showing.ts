// How the picked size of a screen is shown now: its device, the measured room, and what is said about it.
import type { RefObject } from 'preact';
import { useContext } from 'preact/hooks';
import type { Options } from '#preview/address/address.ts';
import { useLiveScale } from '#preview/screen/canvas/use-live-scale.ts';
import type { OnWish } from '#preview/screen/canvas/use-live-scale.ts';
import { filledScaleOf, filledUnitsOf, scaleOf } from '#preview/screen/real-size/reckoned/scale.ts';
import { showingOf } from '#preview/screen/real-size/reckoned/showing.ts';
import type { Showing, Wish } from '#preview/screen/real-size/reckoned/showing.ts';
import type { Size } from '#preview/screen/real-size/reckoned/sizes.ts';
import { wordsOf } from '#preview/screen/real-size/reckoned/words.ts';
import { FILL, SCREEN } from '#preview/screen/screen-option.ts';
import type { Screen } from '#preview/screen/screens.ts';
import { usePickedScreen, useThisScreen } from '#preview/screen/this-screen/use-this-screen.ts';
import type { ThisScreen } from '#preview/screen/this-screen/use-this-screen.ts';
import { RealSizeOfViewer } from './real-size-of-viewer.ts';
import { useRooms } from './use-rooms.ts';

interface Shown {
  /** It fills the window; then the screen is the one from which the size of its writing is taken. */
  readonly isFilled: boolean;
  /** How many pixels of the viewer's screen one pixel of the resolution has, and in a filled window one unit. */
  readonly scale: number;
  /** Another scale is shown at once, and written into the address a little later. */
  readonly onWish: OnWish;
  /** What the canvas has for the picture, in page pixels. */
  readonly room: Size;
  readonly says: string;
  readonly screen: Screen;
  readonly showing: Showing;
  /** The one before the viewer, for which a filled window is drawn. */
  readonly thisScreen: ThisScreen;
  /** What a page that fills the window counts in. */
  readonly units: Size;
  /** What is asked for, as it stands at this moment. */
  readonly wish: Wish;
}

interface Showed {
  /** On the box that has all the room. */
  readonly room: RefObject<HTMLDivElement | null>;
  readonly shown: Shown;
}

const useShowing = (sizes: readonly Screen[], options: Options): Showed => {
  const { diagonal, onWish: onSaid, own, wish: said } = useContext(RealSizeOfViewer);
  const { onWish, wish } = useLiveScale(said, onSaid);
  const isFilled = options[SCREEN] === FILL;
  const { room, rooms } = useRooms(own.size);
  const thisScreen = useThisScreen(sizes);
  const screen = usePickedScreen(sizes, options);
  // Until the inches are typed, those that follow from the page pixels of the screen are taken.
  const viewer = { ...own, inches: own.inches ?? own.reckoned };
  const asked = { diagonal: diagonal ?? screen.diagonal, rooms, screen, viewer, wish };
  const showing = showingOf(asked);
  const scale = isFilled ? filledScaleOf(asked) * own.ratio : scaleOf(asked, showing);
  return {
    room,
    shown: {
      isFilled,
      onWish,
      room: rooms.here,
      says: wordsOf(asked, showing),
      scale,
      screen,
      showing,
      thisScreen,
      units: filledUnitsOf(asked),
      wish,
    },
  };
};

export { useShowing };
export type { Shown };
