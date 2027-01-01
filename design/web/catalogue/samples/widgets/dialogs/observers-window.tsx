// Who only looks on: in the player's own room, in another player's, myself among them, and nobody at all.
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const given = {
  observers: [
    { cpu: 131, name: 'Saltwind', ping: 62, rating: 1480 },
    { cpu: 188, name: 'oldtimer_44', ping: 118, rating: 720 },
  ],
  onClose: nothing,
  onMessage: nothing,
  onRemove: nothing,
  own: true,
} as const;

const sample: Sample = {
  given,
  layout: 'column',
  scenes: {
    'I observe too': {
      given: {
        observers: [
          { me: true, name: 'Draiget', rating: 1310 },
          { cpu: 131, name: 'Saltwind', ping: 62, rating: 1480 },
        ],
      },
    },
    'In a room of another player': { given: { own: false } },
    'Nobody observes': { given: { observers: [] } },
  },
};

export { sample };
