// One thing that can be different on a screen: each of its answers with what it means, and the picked one is shown.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import type { Mode } from '#preview/design.ts';
import type { ListChange, Pick } from '#preview/toolbar/pick.ts';
import { nameInWords } from './name-in-words.ts';

interface ModeChoiceProperties {
  readonly mode: Mode;
  readonly onPick: Pick;
  readonly picked: string | undefined;
}

const ModeChoice = ({ mode: { answers, id, says }, onPick, picked }: ModeChoiceProperties): JSX.Element => {
  const change = useCallback(
    ({ currentTarget }: ListChange): void => {
      onPick(id, currentTarget.value);
    },
    [id, onPick],
  );
  return (
    <fieldset class="preview-mode">
      <legend>{says}</legend>
      {answers.map(({ id: answer, says: means }) => (
        <label key={answer}>
          <input checked={answer === picked} name={id} onChange={change} type="radio" value={answer} />
          <b>{nameInWords(answer)}</b>
          <span>{means}</span>
        </label>
      ))}
    </fieldset>
  );
};

export { ModeChoice };
