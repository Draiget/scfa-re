// The scale while somebody changes it: shown at once, and written into the address when the hand has come to rest, as a browser
// Refuses an address that changes with every move.
import { useCallback, useEffect, useState } from 'preact/hooks';
import type { Wish } from '#preview/screen/real-size/reckoned/showing.ts';
import { allowedScale } from './slide.ts';

type OnWish = (wish: Wish) => void;

interface LiveWish {
  readonly onWish: OnWish;
  readonly wish: Wish;
}

interface Live {
  /** What the address said then; once it says something else, that stands. */
  readonly from: Wish;
  readonly scale: number;
}

/** In milliseconds. */
const REST = 200;

/** Until the returned function is called. */
const atRest = (write: () => void): (() => void) => {
  const rest = setTimeout(write, REST);
  return (): void => {
    clearTimeout(rest);
  };
};

const useLiveScale = (said: Wish, onSaid: OnWish): LiveWish => {
  const [live, setLive] = useState<Live | 'none'>('none');
  const scale = live !== 'none' && live.from === said ? live.scale : undefined;
  const settle = useCallback(
    (wish: Wish): void => {
      setLive('none');
      onSaid(wish);
    },
    [onSaid],
  );
  useEffect(
    () =>
      scale === undefined
        ? undefined
        : atRest(() => {
            settle(scale);
          }),
    [scale, settle],
  );
  const onWish = useCallback(
    (next: Wish): void => {
      if (typeof next === 'number') {
        setLive({ from: said, scale: allowedScale(next) });
      } else {
        settle(next);
      }
    },
    [said, settle],
  );
  return { onWish, wish: scale ?? said };
};

export { useLiveScale };
export type { OnWish };
