// ChatForm: the field at the foot of ChatBox, and the button that sends what is written.
import type { JSX } from 'preact';
import { useCallback, useState } from 'preact/hooks';
import { texts } from '#generated/foundations/values.ts';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import styles from './chat-box.module.css';

/** What of a writing is asked for. */
interface Written {
  readonly currentTarget: { readonly value: string };
}

/** What of a sending is asked for. */
interface Sent {
  readonly preventDefault: () => void;
}

/** What of a key is asked for. */
interface Pressed extends Sent {
  readonly key: string;
}

interface Around {
  /** The line that is written, trimmed and never empty. Whoever placed the box sends it, or leaves it unsent. */
  readonly onSay: (text: string) => void;
  /** A key that the field has no use for: whether the talk was turned by it. */
  readonly onTurn: (key: string) => boolean;
}

const ChatForm = ({ onSay, onTurn }: Around): JSX.Element => {
  const [draft, setDraft] = useState('');
  const send = useCallback((): void => {
    const line = draft.trim();
    if (line === '') {
      return;
    }
    onSay(line);
    setDraft('');
  }, [draft, onSay]);
  const submit = useCallback(
    (event: Sent): void => {
      event.preventDefault();
      send();
    },
    [send],
  );
  const write = useCallback(({ currentTarget }: Written): void => {
    setDraft(currentTarget.value);
  }, []);
  const turn = useCallback(
    (event: Pressed): void => {
      if (onTurn(event.key)) {
        event.preventDefault();
      }
    },
    [onTurn],
  );
  return (
    <form class={styles['form']} onSubmit={submit}>
      <input
        aria-label={texts['players/write-to-room']}
        autoComplete="off"
        class={styles['field']}
        onInput={write}
        onKeyDown={turn}
        placeholder={texts['players/write-to-room']}
        value={draft}
      />
      <Pressable class={styles['send']} label={texts['players/send']} onActivate={send}>
        {texts['players/send']}
      </Pressable>
    </form>
  );
};

export { ChatForm };
