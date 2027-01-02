// One of few answers to a choice of a part, as a button.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';

interface AnswerButtonProperties {
  readonly answer: string;
  readonly isSet: boolean;
  readonly onSet: (answer: string) => void;
}

const AnswerButton = ({ answer, isSet, onSet }: AnswerButtonProperties): JSX.Element => {
  const press = useCallback((): void => {
    onSet(answer);
  }, [answer, onSet]);
  return (
    <button aria-pressed={isSet} class="preview-answer" onClick={press} type="button">
      {answer === '' ? 'none' : answer}
    </button>
  );
};

export { AnswerButton };
