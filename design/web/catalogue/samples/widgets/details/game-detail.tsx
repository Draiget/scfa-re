// The chosen game: its facts, a private game, a full one, and one whose facts have not come yet.
import { filled, texts } from '#parts/foundations/tokens/tokens.ts';
import { h } from 'preact';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const given = {
  age: filled(texts['games/open-for-minutes'], { minutes: 4 }),
  even: 96,
  host: texts['samples/player'],
  join: texts['games/join'],
  mapInfo: filled(texts['games/map-info'], { places: 8, side: 10 }),
  mapName: texts['samples/player'],
  mod: texts['games/fa-forever'],
  mods: texts['games/none'],
  observers: 3,
  onJoin: nothing,
  onObserve: nothing,
  picture: h('span', {}),
  rating: texts['games/any-rating'],
  title: texts['samples/room-line'],
} as const;

const sample: Sample = {
  given,
  layout: 'column',
  scenes: {
    'Facts have not come yet': {
      given: { even: undefined, mod: undefined, mods: undefined, observers: undefined, rating: undefined },
    },
    Full: { given: { full: true, join: texts['games/full'] } },
    Private: { given: { join: texts['games/enter-password'], note: texts['games/private-note'] } },
  },
};

export { sample };
