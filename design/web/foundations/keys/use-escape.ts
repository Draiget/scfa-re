// Escape closes what lies on top, a window or a page over the room, and only that: the last one that is not closing yet. Each of
// Them bears the mark data-closes.
import { useLayoutEffect, useRef } from 'preact/hooks';
import type { RefObject } from 'preact';

const OPEN = '[data-closes]:not([data-leaving])';

const useEscape = (onClose: () => void): RefObject<HTMLElement | null> => {
  const frame = useRef<HTMLElement>(null);
  // From the moment when the keys belong to it, and not only once it was drawn.
  useLayoutEffect(() => {
    const ended = new AbortController();
    document.addEventListener(
      'keydown',
      (event) => {
        const isMeant = event.key === 'Escape' && !event.defaultPrevented && !event.isComposing;
        if (isMeant && [...document.querySelectorAll(OPEN)].at(-1) === frame.current) {
          event.preventDefault();
          onClose();
        }
      },
      { signal: ended.signal },
    );
    return (): void => {
      ended.abort();
    };
  }, [onClose]);
  return frame;
};

export { useEscape };
