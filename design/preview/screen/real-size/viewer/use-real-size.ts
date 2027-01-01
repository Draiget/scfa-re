// The real size as the address and the viewer's browser say it, and how it is changed.
import { useCallback, useMemo } from 'preact/hooks';
import type { Address } from '#preview/address/address.ts';
import type { Pick } from '#preview/toolbar/pick.ts';
import type { Wish } from '#preview/screen/real-size/reckoned/showing.ts';
import type { RealSize } from './real-size-of-viewer.ts';
import { DIAGONAL, SCALE, typedDiagonalIn, wishIn, wordOf } from './real-size-options.ts';
import { useOwnScreen } from './use-own-screen.ts';
import { usePlace } from './use-place.ts';

const useRealSize = ({ options }: Address, pick: Pick): RealSize => {
  const { onInches, own } = useOwnScreen();
  const { onPlace, place } = usePlace();
  const onWish = useCallback(
    (wish: Wish): void => {
      pick(SCALE, wordOf(wish));
    },
    [pick],
  );
  const onDiagonal = useCallback(
    (inches: number | undefined): void => {
      pick(DIAGONAL, inches === undefined ? '' : String(inches));
    },
    [pick],
  );
  const diagonal = typedDiagonalIn(options);
  const wish = wishIn(options);
  return useMemo(
    () => ({ diagonal, onDiagonal, onInches, onPlace, onWish, own, place, wish }),
    [diagonal, onDiagonal, onInches, onPlace, onWish, own, place, wish],
  );
};

export { useRealSize };
