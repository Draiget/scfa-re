// One choice in the toolbar, with its answers.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import type { Choice } from '#preview/design.ts';
import type { ListChange, Pick } from './pick.ts';

interface PickerProperties {
  readonly choice: Choice;
  readonly onPick: Pick;
  readonly picked: string;
}

const Picker = ({ choice: { answers, id }, onPick, picked }: PickerProperties): JSX.Element => {
  const change = useCallback(
    ({ currentTarget }: ListChange): void => {
      onPick(id, currentTarget.value);
    },
    [id, onPick],
  );
  return (
    <label class="preview-choice" title={id}>
      <span class="preview-choice-name">{id}</span>
      <select aria-label={id} onChange={change} value={picked}>
        {answers.map((answer) => (
          <option key={answer} value={answer}>
            {answer}
          </option>
        ))}
      </select>
    </label>
  );
};

export { Picker };
