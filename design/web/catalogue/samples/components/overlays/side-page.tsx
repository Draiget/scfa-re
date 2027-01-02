// A page over one side of the screen, with a note.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { h } from 'preact';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const sample: Sample = {
  given: {
    children: h('p', {}, texts['samples/chat-line']),
    note: texts['rules/host-sets'],
    onClose: nothing,
    onLeft: nothing,
    title: texts['maps/title'],
  },
  layout: 'whole',
};

export { sample };
