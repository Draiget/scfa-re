// What a player says stands in the colour of the player.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import type { Sample } from '#catalogue/sample.ts';

const sample: Sample = {
  given: { colour: 'blue' },
  layout: 'column',
  scenes: {
    'The room itself': { given: { colour: undefined, name: undefined, text: texts['samples/room-line'] } },
  },
};

export { sample };
