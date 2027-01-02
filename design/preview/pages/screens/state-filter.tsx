// The states as buttons, of which one is picked: all screens, or those in that state.
import type { JSX } from 'preact';
import { StateMark } from '#preview/screen/state/state-mark.tsx';
import { STATES } from '#preview/screen/state/state-of-screen.ts';
import type { Pick } from '#preview/toolbar/pick.ts';
import { PickButton } from '#preview/toolbar/pick-button.tsx';
import { ALL, STATE, idOf } from './filter.ts';

interface StateFilterProperties {
  readonly onPick: Pick;
  readonly picked: string | undefined;
}

const EVERY = 'All';

const StateFilter = ({ onPick, picked = ALL }: StateFilterProperties): JSX.Element => (
  <fieldset aria-label="State" class="preview-segments">
    <PickButton answer={ALL} choice={STATE} isPicked={picked === ALL} onPick={onPick}>
      {EVERY}
    </PickButton>
    {STATES.map((state) => (
      <PickButton answer={idOf(state)} choice={STATE} isPicked={picked === idOf(state)} key={state} onPick={onPick}>
        <StateMark state={state} />
      </PickButton>
    ))}
  </fieldset>
);

export { StateFilter };
