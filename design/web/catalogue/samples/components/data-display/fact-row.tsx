// One fact of a game, and one whose value is cut.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import type { Sample } from '#catalogue/sample.ts';

const sample: Sample = {
  given: { caption: texts['players/rating'], value: texts['games/any-rating'] },
  layout: 'column',
  scenes: {
    'A long value, cut': { given: { caption: texts['games/mod'], value: texts['samples/long-player'] } },
  },
};

export { sample };
