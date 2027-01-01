// The keys belong to the window that lies over a screen: to its field, to what is chosen in it, or to its first answer. They
// Go back to where they were when it closes.
import type { RefObject } from 'preact';
import { useLayoutEffect, useRef } from 'preact/hooks';
import { markPressed } from './pressed.ts';

/** What takes the keys, the first of them that the window has. */
const TAKERS = ['input', '[aria-selected="true"]', '[role="option"]', '[role="checkbox"]', 'footer button', 'button'];

const giveKeys = (window: Element | null): void => {
  const taker = TAKERS.map((one) => window?.querySelector<HTMLElement>(one)).find(Boolean);
  taker?.focus();
};

interface KeysInside {
  /** The layer over the screen. */
  readonly layer: RefObject<HTMLDialogElement | null>;
  /** What holds the window. */
  readonly place: RefObject<HTMLDivElement | null>;
}

const useKeysInside = (): KeysInside => {
  const layer = useRef<HTMLDialogElement>(null);
  const place = useRef<HTMLDivElement>(null);
  useLayoutEffect(() => {
    const { current: shown } = layer;
    const { current: holder } = place;
    const unmark = markPressed();
    shown?.showModal();
    giveKeys(holder);
    // One window takes the place of another where a step follows a step.
    const steps = new MutationObserver(() => {
      giveKeys(holder);
    });
    if (holder !== null) {
      steps.observe(holder, { childList: true });
    }
    return (): void => {
      steps.disconnect();
      unmark();
      shown?.close();
    };
  }, []);
  return { layer, place };
};

export { useKeysInside };
