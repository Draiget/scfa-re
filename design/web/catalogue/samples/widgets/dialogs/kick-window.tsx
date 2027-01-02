// Removing a player: without a reason written, with one, and the longest name.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const given = {
  name: 'M3RT1N99',
  onChange: nothing,
  onClose: nothing,
  onKick: nothing,
  value: '',
} as const;

const sample: Sample = {
  given,
  layout: 'column',
  scenes: {
    'The longest name': { given: { name: texts['samples/long-player'] } },
    'With a reason written': { given: { value: texts['samples/chat-line'] } },
  },
};

export { sample };
