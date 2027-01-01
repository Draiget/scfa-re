// One choice in the toolbar whose answers are buttons, each with its sign and its colour.
import { h } from 'preact';
import type { JSX } from 'preact';
import type { Buttons, Choice } from '#preview/design.ts';
import type { Pick } from './pick.ts';
import { SignButton } from './sign-button.tsx';

interface ButtonPickerProperties {
  readonly buttons: Buttons;
  readonly choice: Choice;
  readonly onPick: Pick;
  readonly picked: string;
}

const NO_SIGN = { areas: [], box: 1, lines: [] };

const ButtonPicker = ({
  buttons: { class: light, signs },
  choice: { answers, id },
  onPick,
  picked,
}: ButtonPickerProperties): JSX.Element => (
  <fieldset aria-label={id} class="preview-segments preview-answers">
    {answers.map((answer) =>
      // The name of the attribute comes with the choice, so that the design's values for this answer hold here.
      h(
        'span',
        { class: light, [`data-${id}`]: answer, key: answer },
        <SignButton
          answer={answer}
          choice={id}
          isPicked={answer === picked}
          name={signs[answer]?.name ?? answer}
          onPick={onPick}
          sign={signs[answer] ?? NO_SIGN}
        />,
      ),
    )}
  </fieldset>
);

export { ButtonPicker };
