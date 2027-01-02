// The AIs that can fill the open places: a few, and the whole list that scrolls.
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const given = {
  ais: ['AI: Easy', 'AI: Normal', 'AIx: Rush', 'AIx: M28 Adaptive'],
  onClose: nothing,
  onFill: nothing,
} as const;

const sample: Sample = {
  given,
  layout: 'column',
  scenes: {
    'Every AI': {
      given: {
        ais: [
          'AI: Easy',
          'AI: Normal',
          'AI: Adaptive',
          'AI: Rush',
          'AI: Turtle',
          'AI: Tech',
          'AI: Random',
          'AIx: Adaptive',
          'AIx: Rush',
          'AIx: Turtle',
          'AIx: Tech',
          'AIx: Random',
          'AI: M28 Adaptive',
          'AI: M28 Land',
          'AI: M28 Air',
          'AIx: M28 Adaptive',
        ],
      },
    },
  },
};

export { sample };
