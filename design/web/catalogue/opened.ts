// What is open on a screen of the preview: a page over it, a window or a panel. It is no state of the screen but stands in the
// Address of the viewer around it, so that a reload shows the same, and Back and Forward lead through it.
import { NOTHING } from '@scfa-design/preview/hear-shown';
import { useState } from 'preact/hooks';

interface Opening {
  /** The name of what is open, and after a dot of what is open on that: `maps.filters`. */
  readonly opened: string;
  /** Says what is to be open instead. */
  readonly onOpened: (opened: string) => void;
}

const partsOf = (opened: string): readonly string[] => (opened === NOTHING ? [] : opened.split('.'));

/** Of names one on the other; a page that is not open has none. */
const nameOfAll = (names: readonly (string | undefined)[]): string => {
  const open = names.filter((name) => name !== undefined);
  return open.length === 0 ? NOTHING : open.join('.');
};

/** For a screen with no viewer around it: it holds what is open by itself. */
const useHeldOpening = (first: string = NOTHING): Opening => {
  const [opened, onOpened] = useState(first);
  return { onOpened, opened };
};

export { nameOfAll, partsOf, useHeldOpening };
export type { Opening };
