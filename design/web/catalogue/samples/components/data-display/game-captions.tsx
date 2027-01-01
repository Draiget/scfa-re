// The columns of the custom games, sorted by how many are in.
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const sample: Sample = {
  given: { by: 'Players', down: true, onSort: nothing, room: 'wide' },
  layout: 'column',
  scenes: {
    'By the game, sorted up': { given: { by: 'Title', down: false, onSort: nothing, room: 'wide' } },
    Narrow: { given: { by: 'Players', down: true, onSort: nothing, room: 'narrow' } },
  },
};

export { sample };
