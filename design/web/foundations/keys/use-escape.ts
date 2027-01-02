// Escape closes what lies on top, a window or a page over the room, and only that.
import { useLayoutEffect, useRef } from 'preact/hooks';
import type { RefObject } from 'preact';
import { isOnTop } from './is-on-top.ts';

const useEscape = (onClose: () => void): RefObject<HTMLElement | null> => {
  const frame = useRef<HTMLElement>(null);
  // From the moment when the keys belong to it, and not only once it was drawn.
  useLayoutEffect(() => {
    const ended = new AbortController();
    document.addEventListener(
      'keydown',
      (event) => {
        const isMeant = event.key === 'Escape' && !event.defaultPrevented && !event.isComposing;
        if (isMeant && isOnTop(frame.current)) {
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
