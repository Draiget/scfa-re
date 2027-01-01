// The controls and words of a page, each with a place that is its own, and which of them lie over others.
import { bothOf, isSeen, seenOf } from './boxes.ts';

/** The buttons, headings and words of why. The marks lie on the map together. */
const piecesIn = (page: Element): readonly Element[] =>
  [...page.querySelectorAll('button, h1, h2, output > span')].filter(
    (piece) =>
      piece.closest('svg') === null && piece.checkVisibility({ visibilityProperty: true }) && isSeen(seenOf(piece)),
  );

const nameOf = (piece: Element): string => piece.getAttribute('aria-label') ?? piece.textContent;

const coveringIn = (pieces: readonly Element[]): readonly string[] =>
  pieces.flatMap((one, index) =>
    pieces
      .slice(index + 1)
      .filter((other) => !one.contains(other) && isSeen(bothOf(seenOf(one), seenOf(other))))
      .map((other) => `${nameOf(one)} and ${nameOf(other)}`),
  );

export { coveringIn, nameOf, piecesIn };
