// The chat with a few lines.
import { ChatLine } from '#parts/components/data-display/chat-line/chat-line.tsx';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { h } from 'preact';
import type { Sample } from '#catalogue/sample.ts';

const lines = [
  h(ChatLine, { text: texts['samples/room-line'] }),
  h(ChatLine, { colour: 'blue', name: texts['samples/player'], text: texts['samples/chat-line'] }),
  h(ChatLine, { colour: 'red', name: texts['samples/player'], text: texts['samples/chat-line'] }),
];

const sample: Sample = { given: { children: lines }, layout: 'column' };

export { sample };
