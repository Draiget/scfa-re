// A button of the toolbar with a sign and a word, lit while its answer is picked.
import type { JSX } from 'preact';
import { PickButton } from './pick-button.tsx';
import type { Pick } from './pick.ts';
import { SignOf } from './sign.tsx';
import type { Sign } from './sign.tsx';

interface SignButtonProperties {
  readonly answer: string;
  readonly choice: string;
  readonly isPicked: boolean;
  readonly name: string;
  readonly onPick: Pick;
  readonly sign: Sign;
}

const SignButton = ({ answer, choice, isPicked, name, onPick, sign }: SignButtonProperties): JSX.Element => (
  <PickButton answer={answer} choice={choice} isPicked={isPicked} name={name} onPick={onPick}>
    <span class="preview-face">
      <SignOf sign={sign} />
      <span class="preview-name">{name}</span>
    </span>
  </PickButton>
);

export { SignButton };
