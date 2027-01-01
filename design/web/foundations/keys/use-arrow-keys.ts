// The arrow keys, and the cross of a gamepad that stands for them, go to the nearest control on their side, inside the page that
// Lies on top. A list that is open in the page keeps them until it closes.
import type { RefObject } from 'preact';
import { useLayoutEffect } from 'preact/hooks';
import { isOnTop } from './is-on-top.ts';
import { nearestOnSide } from './nearest-on-side.ts';
import type { Side } from './nearest-on-side.ts';

const SIDES: Readonly<Partial<Record<string, Side>>> = {
  ArrowDown: 'down',
  ArrowLeft: 'left',
  ArrowRight: 'right',
  ArrowUp: 'up',
};

const CONTROLS = 'button:not(:disabled), input:not(:disabled)';

const controlsIn = (page: Element): readonly HTMLElement[] => {
  const list = page.querySelector('[role="listbox"]');
  return [...(list ?? page).querySelectorAll<HTMLElement>(CONTROLS)].filter((control) => control.checkVisibility());
};

/** In a line that is written in, left and right go between its letters. */
const isOfTheLine = (holder: Element | null, side: Side): boolean =>
  holder instanceof HTMLInputElement && (side === 'left' || side === 'right');

const goTo = (page: Element, side: Side): void => {
  const controls = controlsIn(page);
  const holder = document.activeElement;
  const others = controls.filter((control) => control !== holder);
  const isFromNowhere = holder === null || others.length === controls.length;
  const place = isFromNowhere
    ? 0
    : nearestOnSide(
        holder.getBoundingClientRect(),
        others.map((control) => control.getBoundingClientRect()),
        side,
      );
  const next = place === undefined ? undefined : others[place];
  next?.focus({ preventScroll: true });
  // With the whole row that it stands in, so the light around it is not cut at the edge of the list.
  (next?.closest('li') ?? next)?.scrollIntoView({ block: 'nearest' });
};

const useArrowKeys = (frame: Readonly<RefObject<HTMLElement | null>>): void => {
  // From the moment when the keys belong to the page, and not only once it was drawn.
  useLayoutEffect(() => {
    const ended = new AbortController();
    document.addEventListener(
      'keydown',
      (event) => {
        const side = SIDES[event.key];
        const { current: page } = frame;
        const isPlain =
          !event.defaultPrevented && !event.isComposing && !event.altKey && !event.ctrlKey && !event.metaKey;
        if (side === undefined || page === null || !isPlain || !isOnTop(page)) {
          return;
        }
        if (!isOfTheLine(document.activeElement, side)) {
          event.preventDefault();
          goTo(page, side);
        }
      },
      { signal: ended.signal },
    );
    return (): void => {
      ended.abort();
    };
  }, [frame]);
};

export { useArrowKeys };
