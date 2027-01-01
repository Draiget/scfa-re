// A line of the bell list, with its button and without one.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const given = {
  onActivate: nothing,
  text: texts['samples/chat-line'],
  title: texts['samples/room-line'],
} as const;

const sample: Sample = {
  given: { ...given, action: texts['games/join'] },
  layout: 'column',
  scenes: {
    'Without a button': { given: { action: undefined } },
  },
};

export { sample };
