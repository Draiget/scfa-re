// How far a screen has come: it can be used, or it is still in development.
import type { ShownScreen } from '#preview/design.ts';

/** The words are the same wherever a screen is met. */
const STATES = ['Done', 'Not done'] as const;

type StateOfScreen = (typeof STATES)[number];

/** A section only gathers screens, and is in no state itself. */
const stateOf = ({ designed, isDrawn }: Pick<ShownScreen, 'designed' | 'isDrawn'>): StateOfScreen | undefined => {
  if (isDrawn) {
    return 'Done';
  }
  return designed === undefined ? undefined : 'Not done';
};

export { STATES, stateOf };
export type { StateOfScreen };
