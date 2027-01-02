// The buttons that a player sees without any word: what each does must then be known from its sign alone.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { filled } from '#parts/foundations/words/words.ts';
import { bothOf, boxOf, isSeen } from './boxes.ts';
import type { Box } from './boxes.ts';

/** Signs that every player knows from other programs: back, the cross that closes or takes away, and more. */
const KNOWN_SIGNS: ReadonlySet<string> = new Set([
  texts['actions/back'],
  texts['actions/close'],
  texts['actions/more'],
  texts['players/close'],
  texts['players/remove'],
]);

/** What shows the value that is chosen: its sign says how things are, and not what a press does. */
const VALUES: ReadonlySet<string> = new Set([
  texts['factions/aeon'],
  texts['factions/cybran'],
  texts['factions/random'],
  texts['factions/seraphim'],
  texts['factions/uef'],
  texts['players/no-team'],
  texts['players/ready'],
]);

/** A field of a colour is the colour itself. */
const COLOUR = filled(texts['players/colour-to-choose'], { colour: '' });

const isKnown = (name: string): boolean => KNOWN_SIGNS.has(name) || VALUES.has(name) || name.startsWith(COLOUR);

const LETTER = /\p{Letter}/u;

const nameOf = (button: Element): string => button.ariaLabel ?? button.textContent;

/** The mark of a place shows its number and its colour, in a line and on the map. */
const isMark = (button: Element): boolean => button.closest('svg') !== null || /\d/u.test(button.textContent);

/** What of this element a place shows, wherever the place itself is scrolled to. */
const shownOf = (element: Element, place: Element): Box => {
  let shown = boxOf(place);
  for (let around: Element | null = element; around !== null && around !== place; around = around.parentElement) {
    if (getComputedStyle(around).overflow !== 'visible') {
      shown = bothOf(shown, boxOf(around));
    }
  }
  return shown;
};

/** Whether words that are meant stand right in this element, and the place shows them. */
const says = (element: Element, place: Element, isMeant: (words: string) => boolean): boolean => {
  const shown = shownOf(element, place);
  return [...element.childNodes].some((text) => {
    const range = document.createRange();
    range.selectNodeContents(text);
    return (
      text.nodeType === Node.TEXT_NODE &&
      isMeant(text.textContent ?? '') &&
      isSeen(bothOf(range.getBoundingClientRect(), shown))
    );
  });
};

const isSaidIn = (place: Element, isMeant: (words: string) => boolean): boolean =>
  [place, ...place.querySelectorAll('*')].some(
    (one) => one.checkVisibility({ visibilityProperty: true }) && says(one, place, isMeant),
  );

/** A box for yes or no has its name beside it; every other button has its words on itself. */
const isAlone = (button: Element): boolean =>
  button.role === 'checkbox' && button.parentElement !== null
    ? !isSaidIn(button.parentElement, (words) => words === nameOf(button))
    : !isSaidIn(button, (words) => LETTER.test(words));

/** The names of all buttons in this place that only a sign stands on, apart from signs that all know and those known here. */
const signsAloneIn = (place: Element, known: readonly string[] = []): readonly string[] =>
  [...place.querySelectorAll('button')]
    .filter((button) => button.checkVisibility({ visibilityProperty: true }) && isAlone(button) && !isMark(button))
    .map((button) => nameOf(button))
    .filter((name) => !isKnown(name) && !known.includes(name));

export { signsAloneIn };
