// A page over the room, with a tool, its content and an answer at its foot.
import { Button } from '#parts/components/actions/button/button.tsx';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { h } from 'preact';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

/** What the button in the foot writes down when pressed: it is the sample's own, not the page's. */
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

const sample: Sample = {
  given: {
    children: h('p', {}, texts['samples/chat-line']),
    foot,
    note: texts['rules/host-sets'],
    onClose: nothing,
    onLeft: nothing,
    title: texts['rules/game-options'],
  },
  layout: 'whole',
  supplied: [{ heard: launchHeard, name: texts['actions/launch'], role: 'button' }],
};

export { sample };
