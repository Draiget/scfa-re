// The teams as a whole: two teams and how even they are, one team only, and in another player's room.
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const given = {
  auto: 'off',
  closed: 0,
  even: 82,
  filled: 1,
  onAuto: nothing,
  onBalance: nothing,
  onClose: nothing,
  onFillTeams: nothing,
  onPlaces: nothing,
  onUnfill: nothing,
  open: 1,
  teams: [
    { players: 4, rating: 1164, team: 1 },
    { players: 4, rating: 1300, team: 2 },
  ],
  teamsToFill: 2,
} as const;

const sample: Sample = {
  given,
  layout: 'column',
  scenes: {
    'All places closed': { given: { closed: 2, open: 0 } },
    'In a room of another player': { given: { still: true } },
    'No place to open or close': { given: { closed: 0, filled: 0, open: 0 } },
    'Not two teams': { given: { even: undefined, teams: [{ players: 8, rating: 1232, team: 1 }] } },
  },
};

export { sample };
