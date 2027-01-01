// The notices behind the bell, with and without something to do in them.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const notes = [
  {
    action: texts['samples/notice-action'],
    name: texts['samples/notice-name'],
    text: texts['samples/notice-text'],
    value: 'invited',
  },
  {
    action: texts['samples/notice-action-2'],
    name: texts['samples/notice-name-2'],
    text: texts['samples/notice-text-2'],
    value: 'version',
  },
  { name: texts['samples/long-player'], text: texts['samples/chat-line'], value: 'online' },
] as const;

const sample: Sample = {
  given: { notes, onAction: nothing, onClose: nothing },
  layout: 'column',
};

export { sample };
