// The words that a player sees on a page, each with the place that it takes, for the tests that read a whole page.
import { cutIn } from './cut-words.ts';

interface Said {
  readonly box: Readonly<DOMRect>;
  readonly node: Node;
  readonly words: string;
}

/** Letters of two lines may touch each other by less than this part of their height. */
const TOUCH = 0.3;
const PIXEL = 1;

/** What is left of a box inside every element that cuts its content off. */
const seenOf = (box: Readonly<DOMRect>, element: Element | null): DOMRect => {
  let { bottom, left, right, top } = box;
  for (let around = element; around !== null; around = around.parentElement) {
    if (getComputedStyle(around).overflow !== 'visible') {
      const edge = around.getBoundingClientRect();
      bottom = Math.min(bottom, edge.bottom);
      left = Math.max(left, edge.left);
      right = Math.min(right, edge.right);
      top = Math.max(top, edge.top);
    }
  }
  return new DOMRect(left, top, Math.max(right - left, 0), Math.max(bottom - top, 0));
};

const wordsOf = (page: Element): readonly Said[] => {
  const said: Said[] = [];
  const walk = document.createTreeWalker(page, NodeFilter.SHOW_TEXT);
  while (walk.nextNode()) {
    const { currentNode: node } = walk;
    const words = (node.textContent ?? '').trim();
    if (words !== '' && node.parentElement?.checkVisibility({ visibilityProperty: true }) === true) {
      const range = document.createRange();
      range.selectNodeContents(node);
      for (const line of range.getClientRects()) {
        const box = seenOf(line, node.parentElement);
        if (box.width > PIXEL && box.height > PIXEL) {
          said.push({ box, node, words });
        }
      }
    }
  }
  return said;
};

const areOver = (one: Readonly<DOMRect>, other: Readonly<DOMRect>): boolean =>
  Math.min(one.right, other.right) - Math.max(one.left, other.left) > PIXEL &&
  Math.min(one.bottom, other.bottom) - Math.max(one.top, other.top) > Math.min(one.height, other.height) * TOUCH;

/** Each two words of which one is drawn over the other, which nobody can read. */
const unreadOn = (page: Element): readonly string[] => {
  const all = wordsOf(page);
  return all.flatMap(({ box, node, words }, place) =>
    all
      .slice(place + 1)
      .flatMap((other) => (node !== other.node && areOver(box, other.box) ? [`${words} / ${other.words}`] : [])),
  );
};

/** Every piece of text in this button, seen or not. */
const piecesIn = (button: Element): number =>
  [button, ...button.querySelectorAll('*')]
    .flatMap(({ childNodes }) => [...childNodes])
    .filter(({ nodeType }) => nodeType === Node.TEXT_NODE).length;

/** The buttons whose words are cut off. A line of a list, which has more than its name in it, ends with three dots as it likes. */
const cutOn = (page: Element): readonly string[] =>
  [...page.querySelectorAll('button')].filter((button) => piecesIn(button) === 1).flatMap((button) => cutIn(button));

/** The words that are broken in the middle, one part in a line and the rest in the next. */
const brokenOn = (page: Element): readonly string[] =>
  [...new Set(wordsOf(page).map(({ node }) => node))].flatMap((node) =>
    [...(node.textContent ?? '').matchAll(/[\p{L}\p{N}]+/gu)].flatMap(({ 0: word, index }) => {
      const range = document.createRange();
      range.setStart(node, index);
      range.setEnd(node, index + word.length);
      return new Set([...range.getClientRects()].map(({ top }) => top)).size > 1 ? [word] : [];
    }),
  );

export { brokenOn, cutOn, unreadOn };
