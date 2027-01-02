// BellNotice: one notice behind the bell. Its words keep their place with or without its button.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import { Button } from '#parts/components/actions/button/button.tsx';
import styles from './bell-list.module.css';

/** One notice, as it came. */
interface Notice {
  /** What the notice offers, in the words of its button. Without it the notice only says something. */
  readonly action?: string;
  /** What the notice is about. */
  readonly name: string;
  /** What the notice says. */
  readonly text: string;
  /** What whoever placed the list hears when its button is pressed. */
  readonly value: string;
}

interface Around {
  readonly note: Notice;
  /** Called with the value of the notice, so whoever placed the list does what it offers. */
  readonly onAction: (value: string) => void;
}

const BellNotice = ({ note, onAction }: Around): JSX.Element => {
  const act = useCallback((): void => {
    onAction(note.value);
  }, [note.value, onAction]);
  return (
    <div class={styles['item']}>
      <span class={styles['words']}>
        <span class={styles['name']} title={note.name}>
          {note.name}
        </span>
        <span class={styles['text']} title={note.text}>
          {note.text}
        </span>
      </span>
      {note.action !== undefined && <Button label={note.action} onActivate={act} size="small" />}
    </div>
  );
};

export { BellNotice };
export type { Notice };
