// Which screens the page of all screens shows: those whose name holds the words, in the picked state, in their sections.
import { pagesIn } from '#preview/areas/areas.ts';
import type { Option } from '#preview/address/address.ts';
import type { Entry } from '#preview/list/entries.ts';
import { STATES } from '#preview/screen/state/state-of-screen.ts';
import type { StateOfScreen } from '#preview/screen/state/state-of-screen.ts';

const FIND = 'find';
const STATE = 'state';
const ALL = 'all';

/** `Not done` is `not-done` in the address. */
const idOf = (state: StateOfScreen): string => state.toLowerCase().replaceAll(' ', '-');

const STATE_OPTION: Option = { answers: [ALL, ...STATES.map((state) => idOf(state))], id: STATE };
/** Any words may be sought; they stand in the address, so that the way back from a screen leads to the same list. */
const FIND_OPTION: Option = { allows: () => true, answers: [''], id: FIND };
const FILTER_OPTIONS: readonly Option[] = [STATE_OPTION, FIND_OPTION];

interface Group {
  readonly entry: Entry;
  readonly screens: readonly Entry[];
}

interface Wanted {
  /** The id of a state, or all. */
  readonly state: string | undefined;
  readonly words: string;
}

const groupsOf = (entries: readonly Entry[], { state = ALL, words }: Wanted): readonly Group[] => {
  const sought = words.trim().toLowerCase();
  return entries
    .map((entry) => ({
      entry,
      screens: pagesIn([entry]).filter(
        (screen) =>
          screen.state !== undefined &&
          (state === ALL || idOf(screen.state) === state) &&
          screen.name.toLowerCase().includes(sought),
      ),
    }))
    .filter(({ screens }) => screens.length > 0);
};

export { ALL, FILTER_OPTIONS, FIND, STATE, groupsOf, idOf };
