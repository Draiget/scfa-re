// The line of a place: of another player, of one's own, of an AI, open and closed.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import type { Sample } from '#catalogue/sample.ts';

const sample: Sample = {
  given: {
    avatar: undefined,
    clan: undefined,
    colour: 'blue',
    deviation: 84,
    faction: 'uef',
    games: 214,
    ping: 38,
    place: 3,
    rating: 1310,
    speed: 'good',
    team: 0,
  },
  layout: 'column',
  scenes: {
    'A closed place, for a guest': { given: { kind: 'closed', still: true } },
    'A friend, with a clan, a country and a picture': {
      given: { avatar: texts['samples/avatar-picture'], clan: texts['samples/clan'], friend: true, land: 'se' },
    },
    'An AI, for a guest': { given: { holder: 'computer', still: true } },
    'An open place, for a guest': { given: { kind: 'open', still: true } },
    "The player's own, measuring": { given: { holder: 'own', speed: 'testing' } },
    "The player's own, ready": { given: { holder: 'own', host: true, ready: true } },
    'Through a relay': { given: { link: 'slow', ping: 212, relay: true } },
  },
};

export { sample };
