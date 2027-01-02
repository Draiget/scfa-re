// Where things stand on a page, what is seen of them, and which words lie over others.

/** What rounding may move an edge by. */
const PIXEL = 1;

interface Box {
  readonly bottom: number;
  readonly left: number;
  readonly right: number;
  readonly top: number;
}

const boxOf = (element: Element): Box => {
  const { bottom, left, right, top } = element.getBoundingClientRect();
  return { bottom, left, right, top };
};

const bothOf = (one: Box, other: Box): Box => ({
  bottom: Math.min(one.bottom, other.bottom),
  left: Math.max(one.left, other.left),
  right: Math.min(one.right, other.right),
  top: Math.max(one.top, other.top),
});

const isSeen = ({ bottom, left, right, top }: Box): boolean => right - left > PIXEL && bottom - top > PIXEL;

/** What is seen of it: a list that scrolls cuts its lines. */
const seenOf = (element: Element): Box => {
  let seen = boxOf(element);
  for (let around = element.parentElement; around !== null; around = around.parentElement) {
    if (getComputedStyle(around).overflow !== 'visible') {
      seen = bothOf(seen, boxOf(around));
    }
  }
  return seen;
};

const isWithin = (inner: Box, outer: Box): boolean =>
  inner.left >= outer.left - PIXEL &&
  inner.top >= outer.top - PIXEL &&
  inner.right <= outer.right + PIXEL &&
  inner.bottom <= outer.bottom + PIXEL;

/** The words themselves, without the empty rest of their place. */
const inkOf = (words: Element): Box => {
  const range = document.createRange();
  range.selectNodeContents(words);
  const { bottom, left, right, top } = range.getBoundingClientRect();
  return bothOf({ bottom, left, right, top }, seenOf(words));
};

/** All words that are seen, but those of the marks on a map, which lie on it together. */
const wordsIn = (page: Element): readonly Element[] =>
  [...page.querySelectorAll('button, span, h1, h2, p, output, input, li, div')].filter(
    (words) =>
      [...words.childNodes].some((node) => node.nodeType === Node.TEXT_NODE && node.textContent?.trim() !== '') &&
      words.closest('svg') === null &&
      words.checkVisibility({ visibilityProperty: true }) &&
      isSeen(inkOf(words)),
  );

/** A button that calls draws its words a second time, lit, over the first ones. */
const isLitCopy = (one: Element, other: Element): boolean =>
  one.textContent === other.textContent && one.closest('button') === other.closest('button');

const writtenOverIn = (words: readonly Element[]): readonly string[] =>
  words.flatMap((one, index) =>
    words
      .slice(index + 1)
      .filter((other) => !one.contains(other) && !isLitCopy(one, other) && isSeen(bothOf(inkOf(one), inkOf(other))))
      .map((other) => `${one.textContent} and ${other.textContent}`),
  );

export { PIXEL, bothOf, boxOf, inkOf, isSeen, isWithin, seenOf, wordsIn, writtenOverIn };
export type { Box };
