// One custom game: chosen, full, locked, and outside the player's rating.
import { Icon } from '#parts/primitives/graphics/icon/icon.tsx';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { h } from 'preact';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const given = {
  age: texts['samples/game-age'],
  host: texts['samples/player'],
  map: texts['samples/game-map'],
  maximum: 8,
  mean: '1 310',
  onChoose: nothing,
  picture: h(Icon, { sign: 'map', size: 'large' }),
  rating: 'Any',
  room: 'wide',
  seated: 4,
  title: texts['samples/game-title'],
} as const;

const sample: Sample = {
  given,
  layout: 'column',
  scenes: {
    Chosen: { given: { chosen: true } },
    Friend: { given: { friend: true } },
    Full: { given: { full: true, seated: 8 } },
    Locked: { given: { locked: true } },
    Narrow: { given: { room: 'narrow' } },
    'Outside the rating': { given: { outside: true, rating: '1 000+' } },
  },
};

export { sample };
