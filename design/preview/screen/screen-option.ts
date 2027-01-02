// The picked size of screen as an option of the address, and what it means for the values of a design.
import type { Option, Options } from '#preview/address/address.ts';
import { DIAGONAL, SCALE } from './real-size/viewer/real-size-options.ts';
import { screenOf } from './screens.ts';
import type { Screen } from './screens.ts';

const SCREEN = 'screen';
/** The screen takes all the room that the window has, as the game does on a PC. */
const FILL = 'fit';

const screenOption = (screens: readonly Screen[]): Option => ({
  answers: [FILL, ...screens.map(({ id }) => id)],
  drops: [DIAGONAL, SCALE],
  id: SCREEN,
});

/** What an element bears so that the design's values are those of the picked device. What is chosen goes before what it has. */
const shownWith = (options: Options, screens: readonly Screen[]): Options => {
  const { [SCREEN]: screen, ...choices } = options;
  const all = { ...screenOf(screens, screen).choices, ...choices };
  return Object.fromEntries(Object.entries(all).map(([id, answer]) => [`data-${id}`, answer]));
};

export { FILL, SCREEN, screenOption, shownWith };
