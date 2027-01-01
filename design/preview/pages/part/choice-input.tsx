// The answers to a choice of a part: few of them stand beside each other, more of them are a list.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import { AnswerButton } from './answer-button.tsx';

interface ChoiceInputProperties {
  /** An empty one leaves the property out. */
  readonly answers: readonly string[];
  readonly name: string;
  readonly onWrite: (written: string) => void;
  readonly written: string;
}

const FEW = 4;

const ChoiceInput = ({ answers, name, onWrite, written }: ChoiceInputProperties): JSX.Element => {
  const pick = useCallback(
    ({ currentTarget }: { readonly currentTarget: { readonly value: string } }): void => {
      onWrite(currentTarget.value);
    },
    [onWrite],
  );
  return answers.length <= FEW ? (
    <fieldset aria-label={name} class="preview-few">
      {answers.map((answer) => (
        <AnswerButton answer={answer} isSet={written === answer} key={answer} onSet={onWrite} />
      ))}
    </fieldset>
  ) : (
    <select aria-label={name} class="preview-field" onChange={pick} value={written}>
      {answers.map((answer) => (
        <option key={answer} value={answer}>
          {answer === '' ? 'none' : answer}
        </option>
      ))}
    </select>
  );
};

export { ChoiceInput };
