// The keys belong to the page while it is open, and go back to what opened it when it is gone. What opened it also says from
// Which side of the screen the page grows.
import type { RefObject } from 'preact';
import { useLayoutEffect, useState } from 'preact/hooks';

type Side = 'end' | 'start';

const sideOf = (opener: Element | null): Side => {
  if (opener === null || opener === document.body) {
    return 'end';
  }
  const { left, right } = opener.getBoundingClientRect();
  return left + right < document.documentElement.clientWidth ? 'start' : 'end';
};

const usePageKeys = (frame: Readonly<RefObject<HTMLElement | null>>): Side => {
  const [side, setSide] = useState<Side>('end');
  useLayoutEffect(() => {
    const opener = document.activeElement;
    setSide(sideOf(opener));
    frame.current?.focus({ preventScroll: true });
    return (): void => {
      // What opened it takes no keys before the page has let go of the room.
      requestAnimationFrame(() => {
        const isFree = document.activeElement === document.body;
        if (isFree && opener instanceof HTMLElement) {
          opener.focus({ preventScroll: true });
        }
      });
    };
  }, [frame]);
  return side;
};

export { usePageKeys };
