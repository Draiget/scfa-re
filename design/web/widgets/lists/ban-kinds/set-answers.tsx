// SetAnswers: what answers the question for the name of a new set.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import styles from './ban-kinds.module.css';

interface Given {
  readonly onEnd: () => void;
  readonly onSave: () => void;
  /** There is no name yet that could be kept. */
  readonly unwritten: boolean;
}

const SetAnswers = ({ onEnd, onSave, unwritten }: Given): JSX.Element => (
  <span class={styles['answers']}>
    <Button kind="quiet" label={texts['menu-games/cancel']} onActivate={onEnd} size="small" />
    <Button disabled={unwritten} kind="main" label={texts['actions/save']} onActivate={onSave} size="small" />
  </span>
);

export { SetAnswers };
