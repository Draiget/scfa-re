// One thing that can be different on the open screen, in its bar: who looks at it, or how many places it has.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import type { Mode } from '#preview/design.ts';
import type { ListChange, Pick } from '#preview/toolbar/pick.ts';
import { nameInWords } from './name-in-words.ts';

interface ModePickProperties {
  readonly mode: Mode;
  readonly onPick: Pick;
  readonly picked: string | undefined;
}

const ModePick = ({ mode: { answers, id, says }, onPick, picked }: ModePickProperties): JSX.Element => {
  const change = useCallback(
    ({ currentTarget }: ListChange): void => {
      onPick(id, currentTarget.value);
    },
    [id, onPick],
  );
  // A screen may be at an answer that it gave itself, such as a page that was opened in it: it stands in the list while it holds.
  const names = answers.map((answer) => answer.id);
  const listed = picked === undefined || names.includes(picked) ? names : [...names, picked];
  return (
    <label class="preview-choice" title={says}>
      <span class="preview-choice-name">{nameInWords(id)}</span>
      <select aria-label={nameInWords(id)} onChange={change} value={picked}>
        {listed.map((answer) => (
          <option key={answer} value={answer}>
            {nameInWords(answer)}
          </option>
        ))}
      </select>
    </label>
  );
};

export { ModePick };
