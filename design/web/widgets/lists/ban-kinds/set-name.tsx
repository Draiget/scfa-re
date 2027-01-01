// SetName: asks for the name of a new set, in the place of the sets, so that nothing of the page moves.
import type { JSX } from 'preact';
import { useCallback, useEffect, useState } from 'preact/hooks';
import { texts } from '#generated/foundations/values.ts';
import { Field } from '#parts/components/input/field/field.tsx';
import type { ChoiceSet } from '#parts/foundations/bans/bans.ts';
import { useEscape } from '#parts/foundations/keys/use-escape.ts';
import { filled } from '#parts/foundations/words/words.ts';
import { SetAnswers } from './set-answers.tsx';
import styles from './ban-kinds.module.css';

interface Given {
  readonly onEnd: () => void;
  /** Called with the name: whoever placed it then asks no longer. */
  readonly onKeep: (name: string) => void;
  readonly sets: readonly ChoiceSet[];
}

const SetName = ({ onEnd, onKeep, sets }: Given): JSX.Element => {
  const [name, setName] = useState(filled(texts['ban-sets/set-own-name'], { number: sets.length + 1 }));
  const frame = useEscape(onEnd);
  useEffect(() => {
    frame.current?.querySelector('input')?.focus();
  }, [frame]);
  const clean = name.trim();
  const isTaken = sets.some((set) => set.name === clean);
  const keep = useCallback((): void => {
    if (clean !== '') {
      onKeep(clean);
    }
  }, [clean, onKeep]);
  const send = useCallback(
    (event: Pick<Event, 'preventDefault'>): void => {
      event.preventDefault();
      keep();
    },
    [keep],
  );
  return (
    <section ref={frame} aria-label={texts['ban-sets/save-as-set']} class={styles['naming']} data-closes>
      <form class={styles['asked']} onSubmit={send}>
        <h3 class={styles['cap']}>{texts['ban-sets/save-as-set']}</h3>
        <p class={styles['note']}>{texts['ban-sets/save-as-set-note']}</p>
        <Field
          hint={texts['ban-sets/set-name-hint']}
          label={texts['ban-sets/set-name-hint']}
          onChange={setName}
          value={name}
        />
        <span class={styles['taken']}>{isTaken && texts['save-preset/name-taken-save']}</span>
        <SetAnswers onEnd={onEnd} onSave={keep} unwritten={clean === ''} />
      </form>
    </section>
  );
};

export { SetName };
