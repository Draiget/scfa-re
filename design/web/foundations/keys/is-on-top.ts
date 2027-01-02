// Whether a window or a page is the one on top: the last that is not closing yet. Each of them bears the mark data-closes.

const OPEN = '[data-closes]:not([data-leaving])';

const isOnTop = (frame: Element | null): boolean =>
  frame !== null && [...document.querySelectorAll(OPEN)].at(-1) === frame;

export { isOnTop };
