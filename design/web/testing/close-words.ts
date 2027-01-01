// Words that stand closer to an edge of their button than the design's least inner space.
import { inkOf } from './boxes.ts';

/** Less than this is how the browser rounds. */
const ROUNDED = 0.5;

/** Whether its edge is drawn by a line: words without one have only other words around them. */
const hasEdge = (button: Element): boolean => {
  const { borderTopColor, borderTopWidth } = getComputedStyle(button);
  return borderTopWidth !== '0px' && borderTopColor !== 'rgba(0, 0, 0, 0)' && borderTopColor !== 'transparent';
};

const wordsIn = (button: Element): readonly Element[] =>
  [...button.querySelectorAll('*')].filter(
    (one) =>
      one.checkVisibility({ visibilityProperty: true }) &&
      [...one.childNodes].some(
        ({ nodeType, textContent }) => nodeType === Node.TEXT_NODE && textContent?.trim() !== '',
      ),
  );

/** How near the words of this button come to each of its edges, inside its line. */
const spacesOf = (button: HTMLElement): readonly (readonly [string, number])[] => {
  const { bottom, left, right, top } = button.getBoundingClientRect();
  const inks = wordsIn(button).map((words) => inkOf(words));
  return [
    ['above', Math.min(...inks.map((ink) => ink.top)) - top - button.clientTop],
    ['below', bottom - Math.max(...inks.map((ink) => ink.bottom)) - button.clientTop],
    ['before', Math.min(...inks.map((ink) => ink.left)) - left - button.clientLeft],
    ['after', right - Math.max(...inks.map((ink) => ink.right)) - button.clientLeft],
  ];
};

/** Every button of this place whose words have less than the least inner space to an edge, and how much they have. */
const closeIn = (place: Element): readonly string[] =>
  [...place.querySelectorAll('button')]
    .filter((button) => hasEdge(button))
    .flatMap((button) => {
      const least = Number(getComputedStyle(button).getPropertyValue('--space-tight').replace('px', ''));
      return spacesOf(button)
        .filter(([, space]) => space < least - ROUNDED)
        .map(([side, space]) => `"${button.textContent}" has ${space.toFixed(1)} of ${String(least)} ${side}`);
    });

export { closeIn };
