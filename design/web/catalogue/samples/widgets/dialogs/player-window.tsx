// One player: another player in the player's own room, myself, myself while measuring, another player's guest view, and a bonus.
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const given = {
  cpu: 214,
  deviation: 160,
  games: 48,
  name: 'M3RT1N99',
  onBonus: nothing,
  onClose: nothing,
  onFriend: nothing,
  onKick: nothing,
  onMeasure: nothing,
  onMessage: nothing,
  onMoveObservers: nothing,
  onReconnect: nothing,
  onSwap: nothing,
  ping: 212,
  rating: 1125,
  slowest: -1,
  speed: 'slow',
  usual: 3,
} as const;

const sample: Sample = {
  given,
  layout: 'column',
  scenes: {
    'In a room of another player': { given: { still: true } },
    'Linked through a relay': { given: { relay: true } },
    Myself: { given: { mine: true, ping: undefined } },
    'Myself, being measured again': { given: { measuring: true, mine: true, ping: undefined } },
    'With income bonus': { given: { bonus: 25 } },
  },
};

export { sample };
