// Where a screen stands: in its page, or over the whole screen of the viewer. The browser alone knows, and ends it by Escape.
import { useCallback, useEffect, useState } from 'preact/hooks';
import { inTurn } from './in-turn.ts';

type Place = 'page' | 'whole';

interface PlaceOfScreen {
  readonly onPlace: (place: Place) => void;
  readonly place: Place;
}

const placeNow = (): Place => (document.fullscreenElement === null ? 'page' : 'whole');

/** A browser may refuse the whole screen; then the screen stays in its page. */
const takeWholeScreen = async (): Promise<void> => {
  try {
    await document.documentElement.requestFullscreen();
  } catch {
    // It stands where it stood, and the button still offers the whole screen.
  }
};

const usePlace = (): PlaceOfScreen => {
  const [place, setPlace] = useState(placeNow);
  const [take] = useState(inTurn);
  const onPlace = useCallback(
    (next: Place): void => {
      take(async () => {
        if (next === 'whole') {
          await takeWholeScreen();
        } else if (placeNow() === 'whole') {
          await document.exitFullscreen();
        }
      });
    },
    [take],
  );
  useEffect(() => {
    const change = (): void => {
      setPlace(placeNow());
    };
    document.addEventListener('fullscreenchange', change);
    return (): void => {
      document.removeEventListener('fullscreenchange', change);
    };
  }, []);
  return { onPlace, place };
};

export { usePlace };
export type { Place, PlaceOfScreen };
