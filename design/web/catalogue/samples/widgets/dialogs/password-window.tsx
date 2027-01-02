// A game with a password: the field empty of its place for a wrong one, and the wrong one itself.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const given = {
  game: texts['samples/game-title'],
  onChange: nothing,
  onClose: nothing,
  onJoin: nothing,
  value: texts['samples/chat-line'],
} as const;

const sample: Sample = {
  given,
  layout: 'column',
  scenes: {
    'A wrong password': { given: { wrong: true } },
  },
};

export { sample };
