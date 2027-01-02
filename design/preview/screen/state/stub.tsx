// What stands in the place of a screen that cannot be shown yet: its empty frame, and in it how far it is.
import type { JSX } from 'preact';
import { StateMark } from './state-mark.tsx';
import type { StateOfScreen } from './state-of-screen.ts';

const Stub = ({ state }: { readonly state: StateOfScreen }): JSX.Element => (
  <div class="preview-stub" data-state={state}>
    <StateMark state={state} />
  </div>
);

export { Stub };
