// A question over the page, and a large window with a form in it.
import { Button } from '#parts/components/actions/button/button.tsx';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { h } from 'preact';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const given = {
  onClose: nothing,
  sentence: texts['samples/chat-line'],
  title: texts['players/title'],
} as const;

/** What the button in the foot writes down when pressed: it is the sample's own, not the window's. */
const launchHeard: string[] = [];

const foot = (
  <Button
    kind="main"
    label={texts['actions/launch']}
    onActivate={(): void => {
      launchHeard.push(texts['actions/launch']);
    }}
  />
);

const body = h('p', {}, texts['samples/chat-line']);

const sample: Sample = {
  given: { ...given, children: body, foot },
  layout: 'column',
  scenes: {
    'A large window': { given: { children: body, foot, kind: 'window' } },
    Closing: { given: { children: body, foot, leaving: true } },
    'With nothing to answer': { given: { cancel: undefined, children: body, note: undefined } },
    'Without a sentence': { given: { children: body, foot, sentence: undefined } },
  },
  supplied: [{ heard: launchHeard, name: texts['actions/launch'], role: 'button' }],
};

export { sample };
