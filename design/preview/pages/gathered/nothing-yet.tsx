// What a page says whose content is still being made.
import type { JSX } from 'preact';
import { StateMark } from '#preview/screen/state/state-mark.tsx';

const SAYS = 'Nothing stands here yet.';

const NothingYet = (): JSX.Element => (
  <p class="preview-nothing">
    <StateMark state="Not done" />
    {SAYS}
  </p>
);

export { NothingYet };
