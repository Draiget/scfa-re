// The foot of the page: at the left what takes every ban away, at the right what keeps the choices and goes back.
import type { JSX } from 'preact';
import type { RestrictionsPageProperties } from '#generated/screens/scenes/restrictions-page.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import styles from './restrictions-page.module.css';

interface Given {
  /** How many units are banned, and by how many choices. */
  readonly banned: number;
  readonly choices: number;
  readonly form: NonNullable<RestrictionsPageProperties['form']>;
  /** What is banned has no column of its own, and a button shows it. */
  readonly hasList: boolean;
  readonly listed: boolean;
  readonly onAllow: () => void;
  readonly onApply: () => void;
  readonly onList: () => void;
}

const saysOf = (choices: number, banned: number): string => {
  if (choices === 0) {
    return texts['restrictions/all-is-allowed'];
  }
  const words = texts[choices === 1 ? 'restrictions/choice-bans-one' : 'restrictions/choice-bans-many'];
  return filled(words, { count: choices, units: banned });
};

const Answers = ({ banned, choices, form, hasList, listed, onAllow, onApply, onList }: Given): JSX.Element => (
  <div class={styles['answers']} data-form={form}>
    <Button
      disabled={choices === 0}
      kind="clear"
      label={texts['restrictions/allow-everything']}
      onActivate={onAllow}
      size="small"
    />
    <span class={styles['says']}>{saysOf(choices, banned)}</span>
    {hasList && (
      <Button
        label={texts[listed ? 'restrictions/all-units' : 'restrictions/what-is-banned']}
        lit={listed}
        onActivate={onList}
        size="small"
      />
    )}
    <Button
      kind="main"
      label={texts['actions/apply']}
      onActivate={onApply}
      size={form === 'tall' ? 'small' : 'small-wide'}
    />
  </div>
);

export { Answers };
