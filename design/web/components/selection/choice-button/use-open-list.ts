// Whether the list of a button is open, and on which side of it there is more room. The keys go to the value in force, and back to
// The button.
import type { RefObject } from 'preact';
import { useCallback, useEffect, useLayoutEffect, useRef, useState } from 'preact/hooks';

interface OpenList {
  readonly close: () => void;
  readonly frame: RefObject<HTMLSpanElement | null>;
  readonly isAbove: boolean;
  readonly isOpen: boolean;
  readonly toggle: () => void;
}

/** What cuts off the list: the nearest part around the button that scrolls, or the screen. */
const roomAround = (frame: Element): { readonly bottom: number; readonly top: number } => {
  for (let around = frame.parentElement; around !== null; around = around.parentElement) {
    if (getComputedStyle(around).overflowY !== 'visible') {
      return around.getBoundingClientRect();
    }
  }
  return { bottom: innerHeight, top: 0 };
};

/** Under the button where the list fits, else on the side with more room. */
const isAboveOf = (frame: Element, height: number): boolean => {
  const { bottom, top } = frame.getBoundingClientRect();
  const around = roomAround(frame);
  const below = around.bottom - bottom;
  return below < height && top - around.top > below;
};

/** The keys go to the value in force, in the middle of the list: nothing around the list scrolls for it. */
const giveKeysToChosen = (list: HTMLElement): void => {
  const chosen = list.querySelector<HTMLElement>('[aria-selected="true"]');
  if (chosen !== null) {
    list.scrollTop = chosen.offsetTop - (list.clientHeight - chosen.offsetHeight) / 2;
    chosen.focus({ preventScroll: true });
  }
};

const useOpenList = (): OpenList => {
  const frame = useRef<HTMLSpanElement>(null);
  const [isOpen, setOpen] = useState(false);
  const [isAbove, setAbove] = useState(false);
  useLayoutEffect(() => {
    const list = frame.current?.querySelector('[role="listbox"]');
    if (isOpen && frame.current !== null && list instanceof HTMLElement) {
      setAbove(isAboveOf(frame.current, list.offsetHeight));
      giveKeysToChosen(list);
    }
  }, [isOpen]);
  const close = useCallback((): void => {
    setOpen(false);
    frame.current?.querySelector('button')?.focus({ preventScroll: true });
  }, []);
  const toggle = useCallback((): void => {
    setOpen((before) => !before);
  }, []);
  useEffect(() => {
    const ended = new AbortController();
    const { signal } = ended;
    const around = frame.current;
    around?.addEventListener(
      'keydown',
      (event) => {
        if (isOpen && event.key === 'Escape') {
          event.preventDefault();
          close();
        }
      },
      { signal },
    );
    around?.addEventListener(
      'focusout',
      ({ relatedTarget }) => {
        if (!(relatedTarget instanceof Node && around.contains(relatedTarget))) {
          setOpen(false);
        }
      },
      { signal },
    );
    return (): void => {
      ended.abort();
    };
  }, [close, isOpen]);
  return { close, frame, isAbove, isOpen, toggle };
};

export { useOpenList };
