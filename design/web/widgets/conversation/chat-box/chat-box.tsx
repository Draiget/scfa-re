// ChatBox: the talk of the room in one box: the lines, newest last, and the field under them.
import type { ComponentChild, JSX } from 'preact';
import { useCallback, useRef, useState } from 'preact/hooks';
import type { ChatBoxProperties } from '#generated/widgets/conversation/chat-box.ts';
import { scrollByKey } from '#parts/foundations/scrolling/scroll-keys.ts';
import { Panel } from '#parts/primitives/surfaces/panel/panel.tsx';
import { Title } from '#parts/components/data-display/title/title.tsx';
import { ChatForm } from './chat-form.tsx';
import { ChatLog } from './chat-log.tsx';
import styles from './chat-box.module.css';

type Piece = ComponentChild;

interface Around extends Omit<ChatBoxProperties, 'onSay'> {
  readonly children?: Piece | readonly Piece[];
  /** The line that is written, trimmed and never empty. Whoever placed the box sends it, or leaves it unsent. */
  readonly onSay: (text: string) => void;
}

const ChatBox = ({ children, label, onNewest, onSay }: Around): JSX.Element => {
  const [atEnd, setAtEnd] = useState(true);
  const around = useRef<HTMLDivElement>(null);
  const turn = useCallback((key: string): boolean => {
    const log = around.current?.querySelector<HTMLElement>(`[role="log"]`);
    return log instanceof HTMLElement && scrollByKey(log, key);
  }, []);
  const say = useCallback(
    (text: string): void => {
      onSay(text);
      setAtEnd(true);
    },
    [onSay],
  );
  const scrolled = useCallback((next: boolean): void => {
    setAtEnd(next);
  }, []);
  const talk = (
    <div class={styles['talk']} ref={around}>
      <ChatLog atEnd={atEnd} label={label} onNewest={onNewest} onScrolled={scrolled}>
        {children}
      </ChatLog>
      <ChatForm onSay={say} onTurn={turn} />
    </div>
  );
  return (
    <Panel kind="bare" label={label}>
      <div class={styles['frame']}>
        <Title lamp text={label} />
        {talk}
      </div>
    </Panel>
  );
};

export { ChatBox };
