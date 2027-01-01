// The mark of a state and its word, the same wherever a screen is met. Where there is no room the mark stands alone, and a
// Screen reader still says the word.
import './state.css';
import type { JSX } from 'preact';
import type { StateOfScreen } from './state-of-screen.ts';

interface StateMarkProperties {
  readonly isShort?: boolean;
  readonly state: StateOfScreen;
}

const StateMark = ({ isShort = false, state }: StateMarkProperties): JSX.Element => (
  <span class="preview-state" data-short={isShort || undefined} data-state={state} title={isShort ? state : undefined}>
    {state}
  </span>
);

export { StateMark };
