// ChoiceList: the choices that open from a button, one under the other. Whoever places it puts it under its button.
import type { JSX } from 'preact';
import { first } from '#generated/components/selection/choice-list.ts';
import type { ChoiceListProperties } from '#generated/components/selection/choice-list.ts';
import { ChoiceItem } from './choice-item.tsx';
import type { Choice } from './choice-item.tsx';
import styles from './choice-list.module.css';

interface Around extends Omit<ChoiceListProperties, 'onChoose'> {
  /** The choices, in the order in which they stand. One of them may be in force. */
  readonly choices: readonly Choice[];
  /** Called with the value of the choice, so whoever placed the list puts it in force. */
  readonly onChoose: (value: string) => void;
}

const ChoiceList = ({ choices, label, onChoose, width = first.width }: Around): JSX.Element => (
  <div aria-label={label} class={styles['frame']} data-width={width} role="listbox">
    {choices.map((choice) => (
      <ChoiceItem choice={choice} key={choice.value} onChoose={onChoose} />
    ))}
  </div>
);

export { ChoiceList };
