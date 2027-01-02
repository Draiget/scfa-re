// A game as a tile: open, full, chosen, and one that only shows.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { h } from 'preact';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const given = {
  host: texts['samples/player'],
  mapName: texts['samples/player'],
  onChoose: nothing,
  picture: h('span', {}),
  places: 8,
  seated: 4,
  title: texts['samples/room-line'],
} as const;

const sample: Sample = {
  given,
  layout: 'column',
  scenes: {
    Chosen: { given: { lit: true } },
    Full: { given: { full: true, seated: 8 } },
    'Only showing': { given: { still: true } },
    'With a friend': { given: { friend: true, modCount: 2 } },
  },
};

export { sample };
