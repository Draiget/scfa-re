// The viewer's screen with its inches, looked at anew whenever the window, its zoom or its screen may have changed.
import { useCallback, useEffect, useState } from 'preact/hooks';
import { keepInches, keptInches } from './kept-inches.ts';
import { ownScreenOf, toldNow } from './own-screen.ts';
import type { OwnScreen } from './own-screen.ts';

interface OwnScreenWithInches extends OwnScreen {
  /** Nothing until somebody told them. */
  readonly inches: number | undefined;
}

interface OwnScreenOfViewer {
  readonly onInches: (inches: number | undefined) => void;
  readonly own: OwnScreenWithInches;
}

const lookAt = (): OwnScreenWithInches => {
  const own = ownScreenOf(toldNow());
  return { ...own, inches: keptInches(own.key) };
};

const isSame = (one: OwnScreenWithInches, other: OwnScreenWithInches): boolean =>
  JSON.stringify(one) === JSON.stringify(other);

/** No browser tells that a window went to another screen with the same pixels; the pointer comes to it there. */
const MOMENTS = ['focus', 'pointerenter', 'resize', 'storage'] as const;

const useOwnScreen = (): OwnScreenOfViewer => {
  const [own, setOwn] = useState(lookAt);
  const lookAgain = useCallback((): void => {
    setOwn((before) => {
      const now = lookAt();
      return isSame(before, now) ? before : now;
    });
  }, []);
  useEffect(() => {
    const ratio = matchMedia(`(resolution: ${String(own.ratio)}dppx)`);
    ratio.addEventListener('change', lookAgain);
    return (): void => {
      ratio.removeEventListener('change', lookAgain);
    };
  }, [lookAgain, own.ratio]);
  useEffect(() => {
    for (const moment of MOMENTS) {
      addEventListener(moment, lookAgain, { capture: true });
    }
    return (): void => {
      for (const moment of MOMENTS) {
        removeEventListener(moment, lookAgain, { capture: true });
      }
    };
  }, [lookAgain]);
  const onInches = useCallback(
    (inches: number | undefined): void => {
      keepInches(own.key, inches);
      lookAgain();
    },
    [lookAgain, own.key],
  );
  return { onInches, own };
};

export { useOwnScreen };
export type { OwnScreenOfViewer, OwnScreenWithInches };
