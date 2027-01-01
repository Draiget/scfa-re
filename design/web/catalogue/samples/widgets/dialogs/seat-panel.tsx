// The panel of a place: of one's own, of another player, of an AI, open and closed, and for a guest who can change
// Nothing of a taken place.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import type { Sample } from '#catalogue/sample.ts';

/** What a place without a player has none of. */
const NOBODY = { colour: undefined, faction: undefined, name: undefined, team: undefined } as const;

const AN_AI = { holder: 'computer', name: texts['samples/computer'] } as const;

/** The fifth place stands free beside the taken ones. */
const FIFTH_PLACE = 5;
/** The seventh place stands free beside the taken ones. */
const SEVENTH_PLACE = 7;

const sample: Sample = {
  // A place that nobody has takes the values of a player away by itself.
  follows: ({ kind }) => (kind === 'taken' ? {} : NOBODY),
  given: {
    colour: 'blue',
    faction: 'uef',
    free: [FIFTH_PLACE, SEVENTH_PLACE],
    holder: 'own',
    others: [
      { name: texts['samples/player'], place: 1 },
      { name: texts['samples/computer'], place: 2 },
    ],
    place: 3,
    team: 1,
    used: ['red', 'yellow'],
  },
  layout: 'column',
  scenes: {
    'A closed place, spawn mex': { given: { kind: 'closed', name: texts['places/closed-mex'] } },
    'An AI': { given: AN_AI },
    'An AI, its list open': { given: { ...AN_AI, ais: ['AI: Easy', 'AI: Normal', 'AIx: Rush', 'AIx: M28 Adaptive'] } },
    'An open place, for a guest': { given: { kind: 'open', still: true } },
    'Another player, for a guest': { given: { holder: 'other', still: true } },
    'From the map, opened downwards': { given: { kind: 'open', order: 'near-first' } },
    'From the map, opened upwards': { given: { holder: 'other', order: 'near-last' } },
    'The longest name': { given: { holder: 'other', name: texts['samples/long-player'] } },
  },
};

export { sample };
